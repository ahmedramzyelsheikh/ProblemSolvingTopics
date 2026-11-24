#pragma once

#include <cstddef>
#include <cstdio>
#include <stdexcept>
#include <string>

namespace ps::foundations {

class FastInput {
public:
    explicit FastInput(std::FILE* file) : file_(file) {}

    bool has_next() {
        skip_spaces();
        return peek() != -1;
    }

    long long next_long() {
        skip_spaces();
        int c = read();
        if (c == -1) throw std::runtime_error("unexpected end of input");
        bool negative = false;
        if (c == '-') {
            negative = true;
            c = read();
        }
        if (c < '0' || c > '9') throw std::runtime_error("expected a digit");
        long long value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 - (c - '0');
            c = read();
        }
        return negative ? value : -value;
    }

    int next_int() { return static_cast<int>(next_long()); }

    std::string next_token() {
        skip_spaces();
        if (peek() == -1) throw std::runtime_error("unexpected end of input");
        std::string token;
        while (peek() > ' ') token.push_back(static_cast<char>(read()));
        return token;
    }

private:
    static constexpr std::size_t kBufferSize = 1 << 16;
    std::FILE* file_;
    char buffer_[kBufferSize]{};
    std::size_t length_ = 0;
    std::size_t position_ = 0;

    int peek() {
        if (position_ == length_) {
            length_ = std::fread(buffer_, 1, kBufferSize, file_);
            position_ = 0;
            if (length_ == 0) return -1;
        }
        return static_cast<unsigned char>(buffer_[position_]);
    }

    int read() {
        const int c = peek();
        if (c != -1) ++position_;
        return c;
    }

    void skip_spaces() {
        while (true) {
            const int c = peek();
            if (c == -1 || c > ' ') return;
            ++position_;
        }
    }
};

}
