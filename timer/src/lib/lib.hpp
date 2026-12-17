#ifndef TIMER_LIB_HPP
#define TIMER_LIB_HPP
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

const int HEIGHT = 34;
const int WIDTH = 136;
const int PAGE_COUNT = 3;

const std::vector<std::vector<std::string>> BIG_DIGITS = {
    { "███", "█ █", "█ █", "█ █", "███" }, // 0
    { "  █", "  █", "  █", "  █", "  █" }, // 1
    { "███", "  █", "███", "█  ", "███" }, // 2
    { "███", "  █", "███", "  █", "███" }, // 3
    { "█ █", "█ █", "███", "  █", "  █" }, // 4
    { "███", "█  ", "███", "  █", "███" }, // 5
    { "███", "█  ", "███", "█ █", "███" }, // 6
    { "███", "  █", "  █", "  █", "  █" }, // 7
    { "███", "█ █", "███", "█ █", "███" }, // 8
    { "███", "█ █", "███", "  █", "███" }, // 9
    { "   ", " █ ", "   ", " █ ", "   " }  // : (индекс 10)
};

namespace timer_lib {
    void printPair(
        WINDOW * win,
        int y,
        int x,
        const char * text,
        int pair
    );

    void drawPages(WINDOW * win, int page);

    std::string getSystemTimezone();

    void drawBigClock(
        WINDOW * win,
        const std::string& timezone,
        int clock_pair,
        int info_pair
    );
}

#endif
