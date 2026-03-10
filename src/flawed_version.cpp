#include "common.hpp"

constexpr int NUM_THREADS = 8;
constexpr int INCREMENTS = 1000000;
constexpr int TEST_RUNS = 5;

int shared_counter = 0;

void worker()
{
    for (int i = 0; i < INCREMENTS; ++i) {
        shared_counter++; // Data race
    }
}

int main()
{
    for (int run = 1; run <= TEST_RUNS; ++run) {

        shared_counter = 0;
        std::vector<std::thread> threads;

        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < NUM_THREADS; ++i)
            threads.emplace_back(worker);

        for (auto& t : threads)
            t.join();

        auto end = std::chrono::high_resolution_clock::now();
        double duration =
            std::chrono::duration<double>(end - start).count();

        int expected = NUM_THREADS * INCREMENTS;

        std::cout << "\nRun #" << run << "\n";
        std::cout << "Expected: " << expected << "\n";
        std::cout << "Actual:   " << shared_counter << "\n";
        std::cout << "Time:     " << duration << " seconds\n";

        if (shared_counter != expected) {
            std::cout << "⚠ Data corruption detected\n";
        }
    }

    return 0;
}