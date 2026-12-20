#include <chrono>
#include <iostream>
#include <thread>
#include <cstdio>
#include <string>

void countdown(const std::string& label, int secs) {
    for (int left = secs; left > 0; --left) {
        std::cout << "\r" << label << " " << mmss(left) << "  " << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    const int work = 25 * 60, rest = 5 * 60, cycles = 5;
    for (int i = 1; i <= cycles; ++i) {
        countdown("work", work);
        countdown("break", i % 3 == 0 ? rest * 3 / 2 : rest);
    }
    std::cout << "\n";
}
