#include "./lib.hpp"

using namespace money_and_time_helpers;
using namespace utf8_helpers;
using namespace cash_terminal_lib;

namespace storage_and_catalog {
    string appRoot(const char *argv0)
    {
        const char *envHome = getenv("CASH_TERMINAL_HOME");
        if (envHome && *envHome) {
            return string(envHome);
        }

        error_code ec;
        fs::path exe = fs::canonical("/proc/self/exe", ec);

        if (!ec && !exe.empty()) {
            fs::path dir = exe.parent_path();
            if (dir.filename() == "bin") {
                return dir.parent_path().string();
            }
            return dir.string();
        }

        fs::path argPath(argv0 ? argv0 : ".");
        fs::path absolute = fs::absolute(argPath, ec);

        if (!ec) {
            fs::path dir = absolute.parent_path();
            if (dir.filename() == "bin") {
                return dir.parent_path().string();
            }
            return dir.string();
        }

        return fs::current_path(ec).string();
    }

    void initColors()
    {
        if (!has_colors()) {
            return;
        }

        start_color();
        use_default_colors();

        init_pair(CP_BAR, COLOR_WHITE, COLOR_BLUE);
        init_pair(CP_ACCENT, COLOR_CYAN, -1);
        init_pair(CP_MUTED, COLOR_WHITE, -1);
        init_pair(CP_WARN, COLOR_YELLOW, -1);
        init_pair(CP_DANGER, COLOR_RED, -1);
        init_pair(CP_SELECT, COLOR_BLACK, COLOR_CYAN);
        init_pair(CP_SELECT_ALT, COLOR_BLACK, COLOR_GREEN);
        init_pair(CP_TOTAL, COLOR_GREEN, -1);
        init_pair(CP_BOX, COLOR_BLUE, -1);
        init_pair(CP_BOX_ACTIVE, COLOR_CYAN, -1);
        init_pair(CP_GOOD, COLOR_GREEN, -1);
        init_pair(CP_TITLE, COLOR_YELLOW, -1);
    }

    void ensureDirs(App &a)
    {
        error_code ec;
        fs::create_directories(a.dataDir, ec);
        ec.clear();
        fs::create_directories(a.receiptsDir, ec);
    }

    vector<Product> defaultProducts()
    {
        return {
            { "4600000000011", "Кофе американо",      "Напитки",   15000 },
            { "4600000000028", "Капучино",            "Напитки",   22000 },
            { "4600000000035", "Чай чёрный",          "Напитки",   12000 },
            { "4600000000042", "Кола 0.5",            "Напитки",   18000 },
            { "4600000000059", "Вода питьевая 0.5",   "Напитки",   9000  },
            { "4600000000066", "Круассан с маслом",   "Выпечка",   16000 },
            { "4600000000073", "Синнабон",            "Выпечка",   21000 },
            { "4600000000080", "Пирожок с яблоком",   "Выпечка",   9000  },
            { "4600000000097", "Чипсы картофельные",  "Снеки",     14000 },
            { "4600000000103", "Шоколад молочный",    "Снеки",     13000 },
            { "4600000000110", "Печенье овсяное",     "Снеки",     11000 },
            { "4600000000117", "Пакет-майка",         "Прочее",    1000  },
            { "4600000000124", "Салфетки",            "Прочее",    2000  },
            { "4600000000131", "Спущёнка Фембойская", "Вкусности", 10000 },
        };
    }

    vector<Product> loadProducts(const string &path)
    {
        vector<Product> products;
        ifstream file(path);

        if (!file.is_open()) {
            return products;
        }

        string line;
        while (getline(file, line)) {
            line = trim(line);

            if (line.empty() || line[0] == '#') {
                continue;
            }

            vector<string> parts;
            size_t start = 0;

            while (true) {
                size_t tab = line.find('\t', start);
                if (tab == string::npos) {
                    parts.push_back(line.substr(start));
                    break;
                }

                parts.push_back(line.substr(start, tab - start));
                start = tab + 1;
            }

            if (parts.size() < 4) {
                continue;
            }

            Product p;
            p.barcode = trim(parts[0]);
            p.name = trim(parts[1]);
            p.category = trim(parts[2]);

            if (p.name.empty()) {
                continue;
            }

            try {
                p.price = stoll(trim(parts[3]));
            }
            catch (...) {
                continue;
            }

            if (p.price < 0) {
                continue;
            }

            products.push_back(std::move(p));
        }

        sortProducts(products);
        return products;
    }

    void saveProducts(
        const string &path,
        const vector<Product> &products
    ) {
        error_code ec;
        fs::path parent = fs::path(path).parent_path();

        if (!parent.empty()) {
            fs::create_directories(parent, ec);
        }

        ofstream file(path, ios::trunc);
        if (!file.is_open()) {
            return;
        }

        file << "# barcode\tname\tcategory\tprice_cents\n";

        for (const Product &p : products) {
            file << p.barcode << '\t'
                 << p.name << '\t'
                 << p.category << '\t'
                 << p.price << '\n';
        }
    }

    void sortProducts(vector<Product> &products)
    {
        sort(products.begin(), products.end(), [](const Product &a, const Product &b) {
            string ac = lowerText(a.category);
            string bc = lowerText(b.category);

            if (ac != bc) {
                return ac < bc;
            }

            return lowerText(a.name) < lowerText(b.name);
        });
    }

    void initApp(
        App &a,
        const string &rootDir
    ) {
        a.rootDir = rootDir;
        a.dataDir = rootDir + "/data";
        a.receiptsDir = rootDir + "/receipts";
        a.shift.startedAt = nowClock();
        a.shiftLabel = "СМЕНА " + nowDate();

        ensureDirs(a);

        string catalogPath = a.dataDir + "/products.tsv";
        a.products = loadProducts(catalogPath);

        if (a.products.empty()) {
            a.products = defaultProducts();
            sortProducts(a.products);
            saveProducts(catalogPath, a.products);
        }

        rebuildCategories(a);
        rebuildVisible(a);

        setMessage(a, "Добро пожаловать · выберите товар", CP_MUTED);
    }

    void rebuildCategories(App &a)
    {
        a.categories.clear();
        a.categories.push_back("Все товары");

        for (const Product &p : a.products) {
            bool found = false;

            for (const string &category : a.categories) {
                if (category == p.category) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                a.categories.push_back(p.category);
            }
        }

        sort(a.categories.begin() + 1, a.categories.end(), [](const string &a, const string &b) {
            return lowerText(a) < lowerText(b);
        });

        if (a.categoryIndex < 0 || a.categoryIndex >= (int)a.categories.size()) {
            a.categoryIndex = 0;
        }
    }

    void rebuildVisible(App &a)
    {
        a.visible.clear();

        string query = trim(a.search);
        string selectedCategory;

        if (a.categoryIndex > 0 && a.categoryIndex < (int)a.categories.size()) {
            selectedCategory = a.categories[a.categoryIndex];
        }

        for (size_t i = 0; i < a.products.size(); ++i) {
            const Product &p = a.products[i];

            if (!selectedCategory.empty() && p.category != selectedCategory) {
                continue;
            }

            if (!query.empty() &&
                !containsText(p.name, query) &&
                !containsText(p.category, query) &&
                !containsText(p.barcode, query)) {
                continue;
            }

            a.visible.push_back((int)i);
        }

        if (a.selected < 0) {
            a.selected = 0;
        }

        if (a.selected >= (int)a.visible.size()) {
            a.selected = a.visible.empty() ? 0 : (int)a.visible.size() - 1;
        }
    }

    int currentProductIndex(App &a)
    {
        if (a.selected < 0 || a.selected >= (int)a.visible.size()) {
            return -1;
        }

        return a.visible[a.selected];
    }

    void pushCartLine(
        App &a,
        const CartLine &line
    ) {
        for (size_t i = 0; i < a.cart.size(); ++i) {
            CartLine &existing = a.cart[i];

            if (existing.name == line.name &&
                existing.category == line.category &&
                existing.price == line.price) {
                if (existing.qty < 99) {
                    ++existing.qty;
                }
                a.cartSelected = (int)i;
                return;
            }
        }

        a.cart.push_back(line);
        a.cartSelected = (int)a.cart.size() - 1;
    }

    void addProductToCart(
        App &a,
        const Product &p
    ) {
        CartLine line;
        line.name = p.name;
        line.category = p.category;
        line.price = p.price;
        line.qty = 1;
        line.custom = false;
        pushCartLine(a, line);
    }

    void addSelected(App &a)
    {
        int index = currentProductIndex(a);

        if (index < 0) {
            setMessage(a, "Товар не выбран", CP_WARN);
            return;
        }

        const Product &p = a.products[index];
        addProductToCart(a, p);
        setMessage(a, "Добавлено: " + p.name, CP_GOOD);
    }

    void changeCartQty(App &a, int delta)
    {
        if (a.cart.empty()) {
            setMessage(a, "Чек пуст", CP_MUTED);
            return;
        }

        if (a.cartSelected < 0 || a.cartSelected >= (int)a.cart.size()) {
            a.cartSelected = 0;
        }

        CartLine &line = a.cart[a.cartSelected];

        if (delta < 0 && line.qty <= 1) {
            setMessage(a, "Минимум 1 · Del — убрать позицию", CP_WARN);
            return;
        }

        line.qty += delta;

        if (line.qty < 1) {
            line.qty = 1;
        }

        if (line.qty > 99) {
            line.qty = 99;
            setMessage(a, "Максимум 99 шт.", CP_WARN);
            return;
        }

        setMessage(a, line.name + " · " + to_string(line.qty) + " шт.", CP_MUTED);
    }

    void removeCartLine(App &a)
    {
        if (a.cart.empty()) {
            return;
        }

        if (a.cartSelected < 0 || a.cartSelected >= (int)a.cart.size()) {
            a.cartSelected = 0;
        }

        a.cart.erase(a.cart.begin() + a.cartSelected);

        if (a.cartSelected >= (int)a.cart.size()) {
            a.cartSelected = a.cart.empty() ? 0 : (int)a.cart.size() - 1;
        }

        setMessage(a, "Позиция удалена", CP_MUTED);
    }

    void clearCart(App &a)
    {
        a.cart.clear();
        a.cartSelected = 0;
        a.cartScroll = 0;
        a.discountPercent = 0;
        setMessage(a, "Чек очищен", CP_MUTED);
    }

    int cartItems(App &a)
    {
        int items = 0;
        for (const CartLine &line : a.cart) {
            items += line.qty;
        }
        return items;
    }

    long long cartSubtotal(App &a)
    {
        long long subtotal = 0;
        for (const CartLine &line : a.cart) {
            subtotal += line.price * line.qty;
        }
        return subtotal;
    }

    long long cartDiscount(App &a)
    {
        long long subtotal = cartSubtotal(a);

        if (a.discountPercent <= 0) {
            return 0;
        }

        return (subtotal * a.discountPercent + 50) / 100;
    }

    long long cartTotal(App &a)
    {
        long long total = cartSubtotal(a) - cartDiscount(a);
        return total < 0 ? 0 : total;
    }
}
