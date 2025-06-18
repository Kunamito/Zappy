

#pragma once

#include <functional>
#include <iostream>
#include <mutex>
#include <optional>

template <typename T>
class MutexWrapper {
   public:
    std::optional<T> getterTry() {
        if (_varLock.try_lock()) {
            T copy = _var;
            _varLock.unlock();
            return _var;
        }
        return std::nullopt;
    }

    T getter() {
        _varLock.lock();
        T copy = _var;
        _varLock.unlock();
        return _var;
    }

    void setter(T var) {
        _varLock.lock();
        _var = var;
        _varLock.unlock();
    }

    void setter(T &var) {
        _varLock.lock();
        _var = var;
        _varLock.unlock();
    }

    void operator=(T var) {
        setter(var);
    }

    void operator=(T &var) {
        setter(var);
    }

    T operator*() {
        return getter();
    }

    // WARNING: This Will lock the variable until finishModification is called
    [[nodiscard]] std::reference_wrapper<T> modifie() {
        _varLock.lock();
        _isModified = true;
        return _var;
    }

    void finishModification() {
        if (_isModified == true) {
            _varLock.unlock();
            _isModified = false;
        }
    }

    void modifie(std::function<void(T &)> f) {
        _varLock.lock();
        f(_var);
        _varLock.unlock();
    }

    template <typename R>
    R access(std::function<R(const T &)> f) {
        _varLock.lock();
        R copy = f(_var);
        _varLock.unlock();
        return copy;
    }

    template <typename R>
    R accesscpy(std::function<R(T &)> f) {
        _varLock.lock();
        R copy = f(_var);
        _varLock.unlock();
        return copy;
    }

   private:
    bool _isModified = false;
    std::mutex _varLock;
    T _var;
};
