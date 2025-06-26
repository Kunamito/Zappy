#pragma once
#include <iostream>
#include <string>
#include <vector>
class CircularBuffer {
   public:
    struct Iterator {
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = std::string;
        using pointer = std::string *;
        using reference = std::string &;

        Iterator(pointer ptr) : m_ptr(ptr) {
        }

        reference operator*() const {
            return *m_ptr;
        }
        pointer operator->() {
            return m_ptr;
        }
        Iterator &operator++() {
            m_ptr++;
            return *this;
        }
        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        friend bool operator==(const Iterator &a, const Iterator &b) {
            return a.m_ptr == b.m_ptr;
        };
        friend bool operator!=(const Iterator &a, const Iterator &b) {
            return a.m_ptr != b.m_ptr;
        };

       private:
        pointer m_ptr;
    };
    Iterator begin() {
        return Iterator(&_data[0]);
    }
    Iterator end() {
        return Iterator(&_data[lastpop]);
    }

    CircularBuffer(int size = 10) {
        max = size;
        _data.resize(size + 1);
    }
    void push(std::string s) {
        if (lastpop >= max) {
            lastpop = 0;
        }
        _data[lastpop] = s;
        lastpop += 1;
        if (filled < max) {
            filled += 1;
        }
    }
    std::string pop() {
        if (lastpop - 1 == -1) {
            return _data[lastpop];
        }
        return _data[lastpop - 1];
    }

   private:
    int max;
    int filled = 0;
    int lastpop = 0;
    std::vector<std::string> _data;
};
