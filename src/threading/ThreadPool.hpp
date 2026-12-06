/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Fixed-size worker thread pool (adapted from MiniPool in Lecture 6)
*/

// ThreadPool.hpp
// Fixed-size pool of worker threads. Adapted from MiniPool in
// CourseMaterial/notebooks/Lecture_06_Threads_Part3.ipynb.
// Threads are created ONCE (not every tick) and sleep on a condition
// variable until work arrives.
#pragma once

#include <condition_variable>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <type_traits>
#include <vector>

class ThreadPool
{
public:
    explicit ThreadPool(unsigned numThreads);
    ~ThreadPool();

    // Non-copyable: it owns threads.
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    unsigned size() const { return static_cast<unsigned>(workers_.size()); }

    // submit(f, args...) -> std::future<R>. Wait on the future to know the job is done.
    template <class F, class... Args>
    auto submit(F&& f, Args&&... args) -> std::future<std::invoke_result_t<F, Args...>>
    {
        using R = std::invoke_result_t<F, Args...>;

        auto task = std::make_shared<std::packaged_task<R()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...));
        std::future<R> result = task->get_future();
        {
            std::lock_guard<std::mutex> lock(mutex_);
            jobs_.emplace([task] { (*task)(); });
        }
        cv_.notify_one();
        return result;
    }

private:
    void workerLoop();

    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> jobs_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool stop_ = false;
};