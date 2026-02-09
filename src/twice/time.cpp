#include "time.hpp"

#include <thread>

FrameTimer::FrameTimer(int fps)
    : _delta(1.0 / fps)
    , _frameDuration(
          std::chrono::duration_cast<Clock::duration>(
              std::chrono::duration<double>{_delta}))
    , _start(Clock::now())
{ }

double FrameTimer::delta() const
{
    return _delta;
}

size_t FrameTimer::operator()()
{
    auto currentFrameIndex =
        static_cast<size_t>((Clock::now() - _start) / _frameDuration);
    auto framesPassed = currentFrameIndex - _prevFrameIndex;
    _prevFrameIndex = currentFrameIndex;
    return framesPassed;
}

void FrameTimer::reset()
{
    _start = Clock::now();
    _prevFrameIndex = 0;
}

void FrameTimer::relax() const
{
    std::this_thread::sleep_until(
        _start + _frameDuration * (_prevFrameIndex + 1));
}
