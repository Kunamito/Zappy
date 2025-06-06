/*
** EPITECH PROJECT, 2025
** jetpack
** File description:
** client handling
*/

#pragma once

#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <exception>
#include <format>
#include <string>

#include "Logger.hpp"

class WriteException : public std::exception {
   public:
    WriteException(std::string msg) : _message(msg) {
    }
    const char *what() const noexcept override {
        return _message.c_str();
    }

   private:
    std::string _message;
};

class DataTypeException : public std::exception {
   public:
    DataTypeException(std::string msg) : _message(msg) {
    }
    const char *what() const noexcept override {
        return _message.c_str();
    }

   private:
    std::string _message;
};

template <typename T>
concept isByteMade = !std::is_base_of<std::string, T>::value;

class ByteArray {
   public:
    ByteArray(int size, void const *data) {
        char *parsable = (char *)data;

        for (int i = 0; i < size; i++) {
            this->_data_.push_back(parsable[i]);
        }
    }

    ByteArray() {
    }

    template <isByteMade T>
    ByteArray(T data) {
        _data_.clear();
        _data_.resize(sizeof(data));
        memcpy(_data_.data(), &data, sizeof(data));
    }

    ByteArray(std::string str) {
        _data_ = str;
    }

    ByteArray &operator=(std::string str) {
        _data_ = str;
        return *this;
    }

    int getSize() {
        return _data_.size();
    }

    int writeToFd(int fd) {
        if (this->_data_.size() == 0) {
            return 0;
        }
        int size = write(fd, this->_data_.c_str(), this->_data_.size());

        if (size == -1) {
            throw WriteException("failed to write byte array: " +
                                 std::string(std::strerror(errno)));
        }
        Logger::log(
            Logger::LogLevel::DEBUG,
            std::format("Written {} bytes to fd:{}, bytes printed:\n {}", size,
                        fd, this->toByteString(size)));
        this->_data_ = this->_data_.substr(size, this->_data_.size());
        return size;
    }

    std::string toByteString(size_t size) {
        std::string tmp;
        for (size_t i = 0; i < size; i++) {
            tmp += " " + std::to_string((uint8_t)(this->_data_[i])) + " ";
        }
        return tmp;
    }

    template <typename structure>
    structure getDatatype(void) {
        if (this->_data_.size() < sizeof(structure)) {
            throw DataTypeException("not enought byte to construct type");
        }
        return *((structure *)this->_data_.c_str());
    }

    template <isByteMade T>
    ByteArray operator+(T data) {
        ByteArray arr(data);
        return ByteArray(this->_data_.size() + arr._data_.size(),
                         (this->_data_ + arr._data_).c_str());
    }

    ByteArray operator+(const ByteArray &arr) {
        return ByteArray(this->_data_.size() + arr._data_.size(),
                         (this->_data_ + arr._data_).c_str());
    }

    ByteArray &operator+=(const ByteArray &arr) {
        *this = ByteArray(this->_data_.size() + arr._data_.size(),
                          (this->_data_ + arr._data_).c_str());
        return *this;
    }

    const std::string &getString() const {
        return this->_data_;
    }

    const char *getcString(size_t offset = 0) const {
        return this->_data_.c_str() + offset;
    }

   private:
    std::string _data_;
};
