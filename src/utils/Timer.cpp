#include "utils/Timer.hpp"
#include <iostream>

Timer::Timer(const std::string& msg) : message(msg) {
    start = std::chrono::high_resolution_clock::now();
}

Timer::~Timer() {
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << message << " levou " << duration << "ms" << std::endl;
}