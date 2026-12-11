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

#include "./lib/lib.hpp"

using namespace std;
using namespace timer_lib;

int main()
{
    setlocale(LC_ALL, "");

    initscr();

    if (!has_colors()) {
        endwin();
        std::fprintf(stderr, "Терминал не поддерживает цвета\n");
        return 1;
    }

    start_color();
    use_default_colors();

    init_pair(1,  COLOR_WHITE, -1);

    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    int max_x, max_y;
    getmaxyx(stdscr, max_y, max_x);

    WINDOW * win = newwin(max_y, max_x, 0, 0);
    if (win == nullptr) {
        endwin();
        return 1;
    }

    wbkgdset(win, ' ' | COLOR_PAIR(0));
    keypad(win, TRUE);

    int currentPage = 0;
    drawPages(win, currentPage);

    bool running = true;

    while (running) {
        int key = wgetch(win);

        switch (key) {
            case KEY_LEFT:
                if (currentPage > 0) {
                    --currentPage;
                }
            break;

            case KEY_RIGHT:
                if (currentPage < PAGE_COUNT - 1) {
                    ++currentPage;
                }
            break;

            case KEY_RESIZE: {
                int newy = (LINES - HEIGHT) / 2;
                int newx = (COLS - WIDTH) / 2;
                wresize(win, HEIGHT, WIDTH);
                mvwin(win, newy, newx);
            }
            break;

            case 'q':
            case 'Q':
                running = false;
            break;
        }

        if (running) {
            drawPages(win, currentPage);
        }
    }

    delwin(win);
    endwin();
    return 0;
}
