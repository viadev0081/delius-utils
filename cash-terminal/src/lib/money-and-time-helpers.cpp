#include "./lib.hpp"

using namespace utf8_helpers;

namespace money_and_time_helpers {
    string formatMoney(
        long long cents,
        bool withSymbol
    ) {
        bool negative = cents < 0;
        unsigned long long value = (unsigned long long)(
            negative ? -cents : cents
        );

        unsigned long long rubles = value / 100;
        int kopecks = (int)(value % 100);

        string digits = to_string(rubles);
        string grouped;

        for (size_t i = 0; i < digits.size(); ++i) {
            if (i > 0 && (digits.size() - i) % 3 == 0) {
                grouped.push_back(' ');
            }
            grouped.push_back(digits[i]);
        }

        char tail[16];
        snprintf(tail, sizeof(tail), ",%02d", kopecks);
        grouped += tail;

        if (withSymbol) {
            grouped += " ₽";
        }

        if (negative) {
            grouped = "-" + grouped;
        }

        return grouped;
    }

    bool parseMoneyInput(
        const string &raw,
        long long &cents
    ) {
        string s = trim(raw);
        if (s.empty()) {
            return false;
        }

        string whole;
        string fraction;
        bool hasDot = false;

        for (char c : s) {
            if (isdigit((unsigned char)c)) {
                if (!hasDot) {
                    whole.push_back(c);
                }
                else if (fraction.size() < 2) {
                    fraction.push_back(c);
                }
            }
            else if (c == ',' || c == '.') {
                if (hasDot) {
                    return false;
                }
                hasDot = true;
            }
            else if (c == ' ' || c == '\t') {
                continue;
            }
            else {
                return false;
            }
        }

        if (whole.empty() && fraction.empty()) {
            return false;
        }

        if (whole.size() > 12) {
            return false;
        }

        long long rubles = 0;
        for (char c : whole) {
            rubles = rubles * 10 + (c - '0');
        }

        int kopecks = 0;
        if (!fraction.empty()) {
            kopecks = (fraction[0] - '0') * 10;
        }
        if (fraction.size() > 1) {
            kopecks += fraction[1] - '0';
        }

        cents = rubles * 100 + kopecks;
        return true;
    }

    static string formatTime(const char *format)
    {
        time_t now = time(nullptr);
        struct tm local;
        localtime_r(&now, &local);

        char buf[64];
        strftime(buf, sizeof(buf), format, &local);
        return string(buf);
    }

    string nowClock()
    {
        return formatTime("%H:%M:%S");
    }

    string nowDate()
    {
        return formatTime("%d.%m.%Y");
    }

    string dateTimeText()
    {
        return formatTime("%d.%m.%Y %H:%M:%S");
    }

    string receiptStamp()
    {
        return formatTime("%Y%m%d-%H%M%S");
    }
}
