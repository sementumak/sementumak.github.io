#pragma once

#include <algorithm>
#include <iostream>

class String {
public:
    String() : data(nullptr), size(0), capacity(0) {}

    String(const char* str) {
        if (str == nullptr || *str == '\0') {
            data = nullptr;
            size = 0;
            capacity = 0;
            return;
        }
        size_t len = 0;
        while (str[len] != '\0') {
            ++len;
        }
        data = new char[len + 1];
        std::copy(str, str + len + 1, data);
        size = len;
        capacity = len;
    }

    String(size_t n, char c) {
        if (n == 0) {
            data = nullptr;
            size = 0;
            capacity = 0;
            return;
        }
        data = new char[n + 1];
        std::fill(data, data + n, c);
        data[n] = '\0';
        size = n;
        capacity = n;
    }

    String(const String& other) {
        if (other.size == 0) {
            data = nullptr;
            size = 0;
            capacity = 0;
            return;
        }
        data = new char[other.size + 1];
        std::copy(other.data, other.data + other.size + 1, data);
        size = other.size;
        capacity = other.size;
    }

    ~String() {
        delete[] data;
    }

    String& operator=(const String& other) {
        if (this == &other) {
            return *this;
        }
        if (other.size == 0) {
            Clear();
            return *this;
        }
        if (capacity < other.size) {
            capacity = other.size;
            delete[] data;
            data = new char[other.size + 1];
        }
        std::copy(other.data, other.data + other.size + 1, data);
        size = other.size;
        return *this;
    }

    char operator[](size_t i) const {
        return data[i];
    }

    char& operator[](size_t i) {
        return data[i];
    }

    size_t Length() const {
        return size;
    }

    size_t Size() const {
        return size;
    }

    size_t Capacity() const {
        return capacity;
    }

    void PushBack(char a) {
        if (size == capacity) {
            size_t new_cap = (capacity == 0) ? 1 : capacity * 2;
            char* new_data = new char[new_cap + 1];
            if (data != nullptr) {
                std::copy(data, data + size, new_data);
                delete[] data;
            }
            data = new_data;
            capacity = new_cap;
        }
        data[size] = a;
        data[size + 1] = '\0';
        size += 1;
    }

    void PopBack() {
        if (size > 0) {
            size -= 1;
            data[size] = '\0';
        }
    }

    const char& Front() const {
        return data[0];
    }

    char& Front() {
        return data[0];
    }

    const char& Back() const {
        return data[size - 1];
    }

    char& Back() {
        return data[size - 1];
    }

    bool Empty() const {
        return size == 0;
    }

    void Clear() {
        size = 0;
        if (data != nullptr) {
            data[0] = '\0';
        }
    }

    const char* Data() const {
        return data == nullptr ? "" : data;
    }

    char* Data() {
        static char empty = '\0';
        return data == nullptr ? &empty : data;
    }

    String& operator+=(const String& other) {
        if (other.size == 0) {
            return *this;
        }
        if (size + other.size <= capacity) {
            std::copy(other.data, other.data + other.size + 1, data + size);
            size += other.size;
            return *this;
        }
        size_t new_cap = std::max(capacity * 2, size + other.size);
        char* new_data = new char[new_cap + 1];
        if (data != nullptr) {
            std::copy(data, data + size, new_data);
        }
        std::copy(other.data, other.data + other.size + 1, new_data + size);
        delete[] data;
        data = new_data;
        capacity = new_cap;
        size += other.size;
        return *this;
    }

    String& operator+=(const char other) {
        PushBack(other);
        return *this;
    }

    void ShrinkToFit() {
        if (capacity > size) {
            if (size == 0) {
                delete[] data;
                data = nullptr;
                capacity = 0;
                return;
            }
            char* new_data = new char[size + 1];
            std::copy(data, data + size + 1, new_data);
            delete[] data;
            data = new_data;
            capacity = size;
        }
    }

    size_t Find(const String& substring) const {
        if (substring.size == 0) {
            return 0;
        }
        if (substring.size > size) {
            return size;
        }
        for (size_t i = 0; i <= size - substring.size; ++i) {
            size_t j = 0;
            while (j < substring.size && data[i + j] == substring[j]) {
                ++j;
            }
            if (j == substring.size) {
                return i;
            }
        }
        return size;
    }

    size_t Rfind(const String& substring) const {
        if (substring.size == 0 || substring.size > size) {
            return size;
        }
        for (size_t i = size; i >= substring.size; --i) {
            size_t j = substring.size;
            while (j > 0 && data[i - j] == substring[substring.size - j]) {
                --j;
            }
            if (j == 0) {
                return i - substring.size;
            }
        }
        return size;
    }

    String Substr(const size_t start, const size_t count) const {
        if (start >= size || count == 0) {
            return String();
        }
        size_t real_count = std::min(count, size - start);
        String res(real_count, '\0');
        std::copy(data + start, data + start + real_count, res.data);
        return res;
    }

private:
    char* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
};

String operator+(const String& lhs, const char rhs) {
    String res(lhs.Size() + 1, '\0');
    if (lhs.Size() > 0) {
        std::copy(lhs.Data(), lhs.Data() + lhs.Size(), res.Data());
    }
    res[lhs.Size()] = rhs;
    return res;
}

String operator+(const String& lhs, const String& rhs) {
    size_t total = lhs.Size() + rhs.Size();
    if (total == 0) {
        return String();
    }
    String res(total, '\0');
    if (lhs.Size() > 0) {
        std::copy(lhs.Data(), lhs.Data() + lhs.Size(), res.Data());
    }
    if (rhs.Size() > 0) {
        std::copy(rhs.Data(), rhs.Data() + rhs.Size(), res.Data() + lhs.Size());
    }
    return res;
}

String operator+(const char lhs, const String& rhs) {
    String res(1 + rhs.Size(), '\0');
    res[0] = lhs;
    if (rhs.Size() > 0) {
        std::copy(rhs.Data(), rhs.Data() + rhs.Size(), res.Data() + 1);
    }
    return res;
}

std::ostream& operator<<(std::ostream& os, const String& str) {
    for (size_t i = 0; i < str.Size(); ++i) {
        os << str[i];
    }
    return os;
}

std::istream& operator>>(std::istream& is, String& str) {
    str.Clear();
    char c;
    while (is.get(c) && (c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\v' || c == '\f')) {
    }
    if (is) {
        str.PushBack(c);
        while (is.get(c) && !(c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\v' || c == '\f')) {
            str.PushBack(c);
        }
        if (is) {
            is.unget();
        }
    }
    return is;
}

bool operator==(const String& lhs, const String& rhs) {
    if (lhs.Size() != rhs.Size()) {
        return false;
    }
    for (size_t i = 0; i < lhs.Size(); ++i) {
        if (lhs[i] != rhs[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const String& lhs, const String& rhs) {
    return !(lhs == rhs);
}

bool operator>(const String& lhs, const String& rhs) {
    size_t i = 0;
    while (i < lhs.Size() && i < rhs.Size()) {
        if (lhs[i] < rhs[i]) {
            return false;
        }
        if (lhs[i] > rhs[i]) {
            return true;
        }
        ++i;
    }
    return i < lhs.Size();
}

bool operator<(const String& lhs, const String& rhs) {
    return rhs > lhs;
}

bool operator<=(const String& lhs, const String& rhs) {
    return !(rhs < lhs);
}

bool operator>=(const String& lhs, const String& rhs) {
    return !(lhs < rhs);
}
