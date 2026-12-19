#include <chrono>
#include <iostream>
#include <thread>
#include <cstdio>
#include <string>

std::string mmss(int s) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "%02d:%02d", s / 60, s % 60);
    return buf;
}

int main() {
    for (int left = 10; left > 0; --left) {
        std::cout << "\r" << left << "  " << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::cout << "\rdone\n";
}

