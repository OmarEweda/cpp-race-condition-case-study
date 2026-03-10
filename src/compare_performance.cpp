#include "common.hpp"
#include <atomic>
#include <mutex>

constexpr int NUM_THREADS = 8;
constexpr int INCREMENTS = 1000000;

void benchmark_atomic()
{
    std::atomic<int> counter(0);

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([&]() {
            for (int j = 0; j < INCREMENTS; ++j)
                counter.fetch_add(1, std::memory_order_relaxed);
        });
    }

    for (auto& t : threads)
        t.join();

    auto end = std::chrono::high_resolution_clock::now();
    double duration =
        std::chrono::duration<double>(end - start).count();

    std::cout << "Atomic Time: " << duration << " seconds\n";
}

void benchmark_mutex()
{
    int counter = 0;
    std::mutex m;

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([&]() {
            for (int j = 0; j < INCREMENTS; ++j) {
                std::lock_guard<std::mutex> lock(m);
                counter++;
            }
        });
    }

    for (auto& t : threads)
        t.join();

    auto end = std::chrono::high_resolution_clock::now();
    double duration =
        std::chrono::duration<double>(end - start).count();

    std::cout << "Mutex Time:  " << duration << " seconds\n";
}

int main()
{
    benchmark_atomic();
    benchmark_mutex();
    return 0;
}