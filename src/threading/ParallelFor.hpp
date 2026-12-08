/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Splits [0, n) into one chunk per thread, runs them on the pool, and waits
*/

// ParallelFor.hpp
// Splits the index range [0, n) into one contiguous chunk per pool thread,
// runs body(begin, end) on each chunk, and WAITS for all of them
// (the wait is the barrier between the parallel and serial phases).
//
// pool == nullptr (or a 1-thread pool) runs everything on the calling thread:
// that is our single-threaded baseline, using exactly the same code path.
// Chunking follows CourseMaterial/code/07_std_thread/src/monte_carlo_pi.cpp.
#pragma once

#include "threading/ThreadPool.hpp"

#include <algorithm>
#include <cstddef>
#include <future>
#include <vector>

template <class Body>
void parallelFor(ThreadPool* pool, std::size_t n, Body&& body)
{
    if (n == 0)
        return;

    if (pool == nullptr || pool->size() <= 1 || n == 1)
    {
        body(std::size_t(0), n);
        return;
    }

    std::size_t chunks = std::min<std::size_t>(pool->size(), n);
    std::size_t base = n / chunks;
    std::size_t extra = n % chunks;   // first `extra` chunks get one more item

    std::vector<std::future<void>> futures;
    futures.reserve(chunks);

    std::size_t begin = 0;
    for (std::size_t c = 0; c < chunks; ++c)
    {
        std::size_t end = begin + base + (c < extra ? 1 : 0);
        futures.push_back(pool->submit([&body, begin, end] { body(begin, end); }));
        begin = end;
    }

    for (auto& f : futures)
        f.get();   // rethrows if a chunk threw
}   