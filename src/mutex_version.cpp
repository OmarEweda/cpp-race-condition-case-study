#include "common.hpp"
#include <mutex>

constexpr int NUM_THREADS = 8;
constexpr int INCREMENTS = 1000000;

int shared_counter = 0;
std::mutex counter_mutex;

void worker()
{
    for (int i = 0; i < INCREMENTS; ++i) {
        std::lock_guard<std::mutex> lock(counter_mutex);
        shared_counter++;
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
              << shared_counter << "\n";

    std::cout << "Time: "
              << duration << " seconds\n";

    return 0;
}