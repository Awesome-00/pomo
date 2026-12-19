#include <chrono>
#include <iostream>
#include <thread>

int main() {
    for (int left = 10; left > 0; --left) {
        std::cout << "\r" << left << "  " << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::cout << "\rdone\n";
}