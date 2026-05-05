#include <iostream>
#include <thread>
#include <random>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <string>

std::mutex print_mutex;
std::mutex cv_mutex;
std::condition_variable cv;
int finished_count = 0;

void print_with_delay(const std::string& name, int value) {
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    {
        std::lock_guard<std::mutex> lock(print_mutex);
        std::cout << name << " " << value << std::endl;
    }
}

void thread_func(const std::string& name, int n, int type) {
    if (type == 1) { // Fibonacci
        long long a = 0, b = 1;
        for (int i = 0; i < n; ++i) {
            print_with_delay(name, a);
            long long next = a + b;
            a = b;
            b = next;
        }
    } else if (type == 2) { // Natural numbers
        for (int i = 1; i <= n; ++i) {
            print_with_delay(name, i);
        }
    } else if (type == 3) { // Random
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(1, 100);
        for (int i = 0; i < n; ++i) {
            print_with_delay(name, dist(gen));
        }
    }

    {
        std::lock_guard<std::mutex> lock(cv_mutex);
        finished_count++;
    }
    cv.notify_one();
}

int main() {
    int n1 = 20, n2 = 20, n3 = 20;

    std::thread t1(thread_func, "FibThread", n1, 1);
    std::thread t2(thread_func, "NatThread", n2, 2);
    std::thread t3(thread_func, "RandThread", n3, 3);

    std::unique_lock<std::mutex> lock(cv_mutex);
    cv.wait(lock, [] { return finished_count == 3; });

    std::cout << "\nMain thread: All child threads have completed their work.\n";

    t1.join();
    t2.join();
    t3.join();

    return 0;
}
