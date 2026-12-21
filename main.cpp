#include <chrono>
#include <iostream>
#include <thread>
#include <cstdio>
#include <string>
#include <cstdlib>

void countdown(const std::string& label, int secs) {
    for (int left = secs; left > 0; --left) {
        std::cout << "\r" << label << " " << mmss(left) << "  " << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
struct Config {
    int work = 25, rest = 5, cycles = 5;
};

int main(int argc, char** argv) {
    Config cfg;
    for (int i = 1; i + 1 < argc; i += 2) {
        const std::string a = argv[i];
        const int v = std::atoi(argv[i + 1]);
        if (a == "--work") cfg.work = v;
        if (a == "--break") cfg.rest = v;
        if (a == "--cycles") cfg.cycles = v;
    }
    const int rest = cfg.rest * 60;
    for (int i = 1; i <= cfg.cycles; ++i) {
        countdown("work", cfg.work * 60);
        countdown("break", i % 3 == 0 ? rest * 3 / 2 : rest);
    }
    std::cout << "\n";
}