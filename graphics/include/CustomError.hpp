/*
** EPITECH PROJECT, 2025
** zaaapppp
** File description:
** error
*/

#pragma once

#include <string>

#include "exception"

class Exception : public std::exception {
   private:
    std::string _msg;

   public:
    Exception(std::string message) : _msg(message) {};
    const char *what() const noexcept override {
        return this->_msg.c_str();
    }
};

class InitException : public Exception {
   public:
    InitException(std::string m) : Exception(m) {
    }
};

class SocketException : public Exception {
   public:
    SocketException(std::string m) : Exception(m) {
    }
};

class ServException : public Exception {
   public:
    ServException(std::string m) : Exception(m) {
    }
};

class CloseClientException : public Exception {
   public:
    CloseClientException(std::string m) : Exception(m) {
    }
};

class SerializeException : public Exception {
   public:
    SerializeException(std::string m) : Exception("Serialize error: " + m) {
    }
};
