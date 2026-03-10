#include "common.hpp"
#include <mutex>

std::mutex m1;
std::mutex m2;

void thread1()
{
    std::scoped_lock lock(m1, m2);

    std::cout << "Thread 1 completed safely\n";
}

void thread2()
{
    std::scoped_lock lock(m1, m2);

    std::cout << "Thread 2 completed safely\n";
}

int main()
{
    std::cout << "Starting fixed deadlock demo...\n";

    std::thread t1(thread1);
    std::thread t2(thread2);

    t1.join();
    t2.join();

    std::cout << "Program finished without deadlock\n";
    return 0;
}