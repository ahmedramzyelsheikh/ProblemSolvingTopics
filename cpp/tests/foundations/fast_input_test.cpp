#include <doctest/doctest.h>

#include <cstdio>
#include <limits>
#include <stdexcept>
#include <string>

#include "foundations/fast_input.hpp"

using namespace ps::foundations;

namespace {

std::FILE* file_with(const std::string& content) {
    std::FILE* file = std::tmpfile();
    std::fwrite(content.data(), 1, content.size(), file);
    std::rewind(file);
    return file;
}

}

TEST_CASE("fast input reads numbers and tokens across whitespace") {
    std::FILE* file = file_with("  3\n-12 abc\r\n\t9223372036854775807 -9223372036854775808\n");
    FastInput in(file);
    CHECK(in.next_int() == 3);
    CHECK(in.next_long() == -12);
    CHECK(in.next_token() == "abc");
    CHECK(in.next_long() == std::numeric_limits<long long>::max());
    CHECK(in.next_long() == std::numeric_limits<long long>::min());
    CHECK_FALSE(in.has_next());
    CHECK_THROWS_AS(in.next_long(), std::runtime_error);
    std::fclose(file);
}

TEST_CASE("fast input handles input larger than its buffer") {
    std::string content;
    long long expected = 0;
    for (int i = 1; i <= 100000; ++i) {
        content += std::to_string(i) + (i % 10 == 0 ? "\n" : " ");
        expected += i;
    }
    std::FILE* file = file_with(content);
    FastInput in(file);
    long long sum = 0;
    while (in.has_next()) sum += in.next_long();
    CHECK(sum == expected);
    std::fclose(file);
}
