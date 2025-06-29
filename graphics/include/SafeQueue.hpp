#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>

template <typename T>
class SafeQueue {
   public:
    void push(T const &value) {
        std::lock_guard<std::mutex> lock(_queueMutex);
        _queue.push(value);
        _cv.notify_one();
    }

    // @return: True if value was changed
    bool tryPop(T &value) {
        std::lock_guard<std::mutex> lock(_queueMutex);
        if (_queue.empty()) return false;
        value = _queue.front();
        _queue.pop();
        return true;
    }

    T pop(bool &interrupt) {
        T copy;
        {
            std::unique_lock<std::mutex> lock(_queueMutex);
            _cv.wait(lock, [this, &interrupt]() {
                return !_queue.empty() || interrupt;
            });

            if (_queue.empty() && interrupt) return T{};

            copy = _queue.front();
            _queue.pop();
        }
        return copy;
    }

    int size() {
        return _queue.size();
    }

    void wakeCV() {
        _cv.notify_one();
    }

    void wakeAllCv() {
        _cv.notify_all();
    }

    std::queue<T> getQueueCopy() {
        std::queue<T> copy;
        {
            std::lock_guard<std::mutex> lock(_queueMutex);
            copy = _queue;
        }
        return copy;
    }

   private:
    std::queue<T> _queue;
    std::mutex _queueMutex;
    std::condition_variable _cv;
};
