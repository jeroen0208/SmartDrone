#include <chrono>
#include <thread>
#include <iostream>

#include "smart_drone/ControlLoop.hpp"
#include "smart_drone/SimulatedSensor.hpp"

struct TickTiming
{
    long long executionUs;
    long long slackUs;
    bool missedDeadline;
};

int main()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));

    SimulatedSensor sensor;
    GraphicalUI ui;
    ControlLoop loop(sensor, ui);

    using Clock = std::chrono::steady_clock;
    constexpr auto tickPeriod = std::chrono::milliseconds(25);

    auto nextTick = Clock::now();
    auto previousTick = nextTick;
    long maxExecutionUs = 0;
    long maxSlackUs = 0;
    int missedDeadlines = 0;
    int tickCount = 0;
    constexpr int warmupTicks = 40;

    while (loop.IsRunning())
    {
        nextTick += tickPeriod;
        std::this_thread::sleep_until(nextTick);

        auto start = Clock::now();
        float realDt = std::chrono::duration<float>(start - previousTick).count();
        previousTick = start;

        loop.Tick(realDt);

        auto end = Clock::now();

        long long executionUs =
            std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

        long long slackUs =
            std::chrono::duration_cast<std::chrono::microseconds>(nextTick + tickPeriod - end).count();

        const bool missedDeadline = (end > nextTick + tickPeriod);

        if (tickCount >= warmupTicks)
        {
            if (missedDeadline)
            {
                missedDeadlines++;
            }
            if (executionUs > maxExecutionUs)
                maxExecutionUs = executionUs;
            if (slackUs < maxSlackUs)
                maxSlackUs = slackUs;
        }
        tickCount++;
    }

    int maxTick = maxExecutionUs + std::abs(maxSlackUs);

    std::cout << "Maximum execution time: " << maxExecutionUs << " us\n";
    std::cout << "Maximum slack time: " << maxSlackUs << " us\n";
    std::cout << "Maximum tick time: " << maxTick << " us\n";
    std::cout << "Total ticks: " << tickCount << "\n";
    std::cout << "Warmup ticks ignored: " << warmupTicks << "\n";
    std::cout << "Missed deadlines: " << missedDeadlines << '\n';

    if (!loop.IsRunning())
    {
        std::cout << "UI window closed by user.\n";
    }

    return 0;
}