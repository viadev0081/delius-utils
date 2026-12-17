#include "./lib.hpp"

#if __has_include(<ncursesw/ncurses.h>)
    #include <ncursesw/ncurses.h>
#else
    #include <ncurses.h>
#endif

#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <chrono>
#include <ctime>
#include <clocale>
#include <map>
#include <fstream>
#include <unistd.h>

using namespace std;

namespace timer_lib {
    void printPair(
        WINDOW * win,
        int y,
        int x,
        const char * text,
        int pair
    ) {
        wattron(win, COLOR_PAIR(pair));
        mvwaddstr(win, y, x, text);
        wattroff(win, COLOR_PAIR(pair));
    }

    void drawPages(WINDOW * win, int page)
    {
        int height, width;
        getmaxyx(win, height, width);
        std::string labels[PAGE_COUNT];
        int totalWidth = 0;

        auto centerX = [width](const std::string& text) {
            int x = (width - static_cast<int>(text.size())) / 2;
            return x < 1 ? 1 : x;
        };

        werase(win);

        wattron(win, COLOR_PAIR(0));
        box(win, 0, 0);

        const char * title = " Timer ";
        int titleX = centerX(title);
        mvwaddstr(win, 0, titleX, title);
        wattroff(win, COLOR_PAIR(1));

        const char * pageTitle = "";
        if (page == 0) {
            pageTitle = "Main clocks";
            printPair(win, 1, centerX(pageTitle), pageTitle, 0);
            drawBigClock(win, getSystemTimezone(), 0, 0);
        }
        else if (page == 1) {
            pageTitle = "Timer";
            printPair(win, 1, centerX(pageTitle), pageTitle, 0);
        }
        else if (page == 2) {
            pageTitle = "Secondsmeter";
            printPair(win, 1, centerX(pageTitle), pageTitle, 0);
        }

        mvwaddstr(win, height - 2, 1, "Press 'q' to exit");

        for (int i = 0; i < PAGE_COUNT; ++i) {
            labels[i] = (i == page)
                ? "[" + std::to_string(i + 1) + "]"
                : " " + std::to_string(i + 1) + " ";

            totalWidth += static_cast<int>(labels[i].size());
            if (i > 0) {
                totalWidth += 2;
            }
        }

        int x = (width - totalWidth) / 2;
        if (x < 1) x = 1;
        int y = height - 2;

        for (int i = 0; i < PAGE_COUNT; ++i) {
            if (i > 0) {
                x += 2;
            }

            if (i == page) {
                wattron(win, A_REVERSE);
            }

            mvwprintw(win, y, x, "%s", labels[i].c_str());

            if (i == page) {
                wattroff(win, A_REVERSE);
            }

            x += static_cast<int>(labels[i].size());
        }

        wrefresh(win);
    }

    std::string getSystemTimezone() {
        const char * tz_env = std::getenv("TZ");
        if (tz_env && *tz_env) {
            return std::string(tz_env);
        }

        char link_target[256];
        ssize_t len = readlink("/etc/localtime", link_target, sizeof(link_target) - 1);
        if (len != -1) {
            link_target[len] = '\0';
            std::string path(link_target);
            std::string marker = "zoneinfo/";
            size_t pos = path.find(marker);
            if (pos != std::string::npos) {
                return path.substr(pos + marker.length());
            }
        }

        std::ifstream tz_file("/etc/timezone");
        std::string tz_name;
        if (tz_file.is_open() && std::getline(tz_file, tz_name)) {
            return tz_name;
        }

        return "UTC";
    }

    void drawBigClock(
        WINDOW * win,
        const std::string& timezone,
        int clock_pair,
        int info_pair
    ) {
        clock_pair = 0;
        info_pair = 0;

        int height, width;
        getmaxyx(win, height, width);

        const char * old_tz_ptr = std::getenv("TZ");
        std::string old_tz = old_tz_ptr ? old_tz_ptr : "";

        if (!timezone.empty()) {
            setenv("TZ", timezone.c_str(), 1);
            tzset();
        }

        std::time_t now = std::time(nullptr);
        std::tm * lt = std::localtime(&now);

        char time_buf[16];
        char date_buf[16];
        char offset_buf[16];

        std::strftime(time_buf, sizeof(time_buf), "%H:%M:%S", lt);
        std::strftime(date_buf, sizeof(date_buf), "%d.%m.%Y", lt); // Формат: 12.10.1975
        std::strftime(offset_buf, sizeof(offset_buf), "%z", lt);

        if (!old_tz.empty()) {
            setenv("TZ", old_tz.c_str(), 1);
        }
        else {
            unsetenv("TZ");
        }

        tzset();

        std::string offset_str(offset_buf);
        if (offset_str.length() == 5) {
            offset_str.insert(3, ":");
        }

        int visual_clock_width = 31;
        int start_x = (width - visual_clock_width) / 2;
        int start_y = (height - 8) / 2; // 5 строк часы + отступ + дата + пояс

        if (start_x < 1) start_x = 1;
        if (start_y < 2) start_y = 2;

        auto centerInClock = [&](int textWidth) {
            int x = start_x + (visual_clock_width - textWidth) / 2;
            if (x < 1) x = 1;
            return x;
        };

        std::string time_str(time_buf);
        for (int row = 0; row < 5; ++row) {
            std::string line;
            for (size_t i = 0; i < time_str.size(); ++i) {
                char c = time_str[i];
                int idx = (c == ':') ? 10 : (c - '0');
                line += BIG_DIGITS[idx][row];

                if (i < time_str.size() - 1) {
                    line += " ";
                }
            }

            printPair(win, start_y + row, start_x, line.c_str(), clock_pair);
        }

        std::string date_str(date_buf);
        int date_x = centerInClock(static_cast<int>(date_str.length()));
        printPair(win, start_y + 6, date_x, date_str.c_str(), info_pair);

        std::string tz_display = (timezone.empty() ? getSystemTimezone() : timezone) + " (UTC" + offset_str + ")";
        int tz_x = centerInClock(static_cast<int>(tz_display.length()));
        printPair(win, start_y + 7, tz_x, tz_display.c_str(), info_pair);
    }
}
