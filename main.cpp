#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include <clocale>
#include <ncurses.h>

std::string mmss(int s) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "%02d:%02d", s / 60, s % 60);
    return buf;
}

void draw(const std::string& label, int secs) {
    const std::string time = mmss(secs);
    erase();
    mvaddstr(1, 2, label.c_str());
    mvaddstr(LINES / 2, (COLS - static_cast<int>(time.size())) / 2, time.c_str());
    refresh();
}

bool countdown(const std::string& label, int secs) {
    for (int left = secs; left > 0; --left) {
        draw(label, left);
        for (int t = 0; t < 10; ++t) {
            if (getch() == 'q') return false;
            napms(100);
        }
    }
    return true;
}

struct Config {
    int work = 25, rest = 5, cycles = 5;
};

bool number(const char* s, int& out) {
    char* end;
    const long v = std::strtol(s, &end, 10);
    if (*s == '\0' || *end != '\0' || v < 1 || v > 999) return false;
    out = static_cast<int>(v);
    return true;
}

bool parse(int argc, char** argv, Config& cfg) {
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        int* target = &cfg.work;
        if (a == "--work" || a == "--break" || a == "--cycles") {
            if (a == "--break") target = &cfg.rest;
            if (a == "--cycles") target = &cfg.cycles;
            if (++i == argc) return false;
        }
        if (!number(argv[i], *target)) return false;
    }
    return true;
}

int main(int argc, char** argv) {
    Config cfg;
    if (!parse(argc, argv, cfg)) {
        std::cout << "usage: pomo [minutes] [--work N] [--break N] [--cycles N]\n";
        return 1;
    }
    std::setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);

    const int rest = cfg.rest * 60;
    for (int i = 1; i <= cfg.cycles; ++i) {
        if (!countdown("work", cfg.work * 60)) break;
        if (!countdown("break", i % 3 == 0 ? rest * 3 / 2 : rest)) break;
    }
    endwin();
}