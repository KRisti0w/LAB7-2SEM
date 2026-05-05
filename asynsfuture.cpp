#include <iostream>
#include <future>
#include <random>
#include <chrono>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <string>
#include <vector>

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

void fibonacci_task(const std::string& name, int n) {
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        print_with_delay(name, a);
        long long next = a + b;
        a = b;
        b = next;
    }
    {
        std::lock_guard<std::mutex> lock(cv_mutex);
        finished_count++;
    }
    cv.notify_one();
}

void natural_task(const std::string& name, int n) {
    for (int i = 1; i <= n; ++i) {
        print_with_delay(name, i);
    }
    {
        std::lock_guard<std::mutex> lock(cv_mutex);
        finished_count++;
    }
    cv.notify_one();
}

void random_task(const std::string& name, int n) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 100);

    for (int i = 0; i < n; ++i) {
        print_with_delay(name, dist(gen));
    }
    {
        std::lock_guard<std::mutex> lock(cv_mutex);
        finished_count++;
    }
    cv.notify_one();
}

int main() {
    int n1 = 20, n2 = 20, n3 = 20; // можно заменить на ввод с клавиатуры

    auto f1 = std::async(std::launch::async, fibonacci_task, "FibThread", n1);
    auto f2 = std::async(std::launch::async, natural_task, "NatThread", n2);
    auto f3 = std::async(std::launch::async, random_task, "RandThread", n3);

    // Ожидание оповещений от всех трёх потоков
    std::unique_lock<std::mutex> lock(cv_mutex);
    cv.wait(lock, [] { return finished_count == 3; });

    std::cout << "\nMain thread: All child threads have completed their work.\n";
    return 0;
}
