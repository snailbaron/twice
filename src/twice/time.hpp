#pragma once

#include <chrono>
#include <cstddef>

class FrameTimer {
public:
    explicit FrameTimer(int fps);

    double delta() const;
    size_t operator()();
    void reset();

    void relax() const;

private:
    using Clock = std::chrono::steady_clock;

    double _delta = 0.0;
    Clock::duration _frameDuration;
    Clock::time_point _start;
    size_t _prevFrameIndex = 0;
};
