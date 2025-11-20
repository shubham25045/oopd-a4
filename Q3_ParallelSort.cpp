// Q3_ParallelSort.cpp
#include "Q3_ParallelSort.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>

static bool compareByName(const StudentRow& a, const StudentRow& b)
{
    return a.name < b.name;
}

void handleQuestion3(const std::vector<StudentRow>& rows)
{
    if (rows.empty())
    {
        std::cout << "No records to sort.\n";
        return;
    }

    // Work on a local copy for sorting
    std::vector<StudentRow> work = rows;

    const std::size_t n = work.size();
    const std::size_t mid = n / 2;

    long long t1_ms = 0;
    long long t2_ms = 0;

    auto worker = [&](std::size_t begin, std::size_t end, long long& timingMs)
    {
        auto start = std::chrono::steady_clock::now();
        std::sort(work.begin() + begin, work.begin() + end, compareByName);
        auto finish = std::chrono::steady_clock::now();
        timingMs = std::chrono::duration_cast<std::chrono::milliseconds>(finish - start).count();
    };

    std::thread thread1(worker, 0, mid, std::ref(t1_ms));
    std::thread thread2(worker, mid, n, std::ref(t2_ms));

    thread1.join();
    thread2.join();

    // Merge the two sorted halves
    std::inplace_merge(work.begin(), work.begin() + mid, work.end(), compareByName);

    std::cout << "\n===== Parallel Sort (by name) =====\n";
    std::cout << "Thread 1 (first half) time: " << t1_ms << " ms\n";
    std::cout << "Thread 2 (second half) time: " << t2_ms << " ms\n\n";

    std::cout << "Sorted records (by name):\n";
    for (const auto& r : work)
    {
        std::cout << r.student_id << " | " << r.name
                  << " | " << r.home_university
                  << " | " << r.roll_number << "\n";
    }
}
