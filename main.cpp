#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

std::string mmss(int s) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "%02d:%02d", s / 60, s % 60);
    return buf;
}

void countdown(const std::string& label, int secs) {
    for (int left = secs; left > 0; --left) {
        std::cout << "\r" << label << " " << mmss(left) << "  " << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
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
    const int rest = cfg.rest * 60;
    for (int i = 1; i <= cfg.cycles; ++i) {
        countdown("work", cfg.work * 60);
        countdown("break", i % 3 == 0 ? rest * 3 / 2 : rest);
    }
    std::cout << "\n";
}