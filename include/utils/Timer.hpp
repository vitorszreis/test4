#ifndef TIMER_HPP
#define TIMER_HPP

#include <chrono>
#include <string>

class Timer {
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> start;
    std::string message;

public:
    Timer(const std::string& msg);
    ~Timer();
};

#endif // TIMER_HPP