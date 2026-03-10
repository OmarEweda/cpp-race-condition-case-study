#include "common.hpp"
#include <atomic>

constexpr int NUM_THREADS = 8;
constexpr int INCREMENTS = 1000000;

std::atomic<int> shared_counter(0);

void worker()
{
    for (int i = 0; i < INCREMENTS; ++i) {
        shared_counter.fetch_add(1, std::memory_order_relaxed);
    }
}

int main()
{
    std::vector<std::thread> threads;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back(worker);
    }

    for (auto& t : threads)
        t.join();

    auto end = std::chrono::high_resolution_clock::now();

    double duration =
        std::chrono::duration<double>(end - start).count();

    std::cout << "Expected: "
              << NUM_THREADS * INCREMENTS << "\n";

    std::cout << "Actual:   "
              << shared_counter.load() << "\n";

    std::cout << "Time: "
              << duration << " seconds\n";

    return 0;
}