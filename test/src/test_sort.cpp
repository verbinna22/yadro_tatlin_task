#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

#include "merge_sort.h"
#include "mock_tape.h"
#include "radix_sort.h"
#include "sort.h"

class test_sort_is_correct : public ::testing::TestWithParam<std::vector<std::uint32_t>> {
};

std::vector<std::uint32_t> random_int_vector(std::size_t size = 0) {
    static std::mt19937 rng(2025);
    std::uniform_int_distribution<std::int32_t> val_dist(-10000, 10000);
    std::uniform_int_distribution<std::size_t> size_dist(1, 100);

    std::size_t sz = (size == 0) ? size_dist(rng) : size;
    std::vector<std::uint32_t> v(sz);
    for (auto& x : v) {
        x = val_dist(rng);
    }
    return v;
}

std::vector<std::vector<std::uint32_t>> manual_cases = {
    {0},
    {10000},
    //std::make_tuple(std::vector<std::uint32_t>{ -1, 2, 3 }),
    {1,2,3,4,5},
    {5,4,3,2,1},
    {150,220,0,56,78,22,11,53,87,91},
    {150000000,220000000,0,560000000,780000000,2200000000,1100000,53,87000,91000},
    {0, 0, 0, 0, 0, 0},
};

auto random_cases = [] {
    std::vector<std::vector<std::uint32_t>> r = manual_cases;
    for (int i = 0; i < 100; ++i) {
        r.push_back(random_int_vector());
    }
    return r;
}();

TEST_P(test_sort_is_correct, test_radix_sort_is_correct) {
    auto data = GetParam();
    auto test_data = data;
    std::vector<std::uint32_t> out_data(data.size());
    std::vector<std::uint32_t> t1_data(data.size());
    std::vector<std::uint32_t> t0_data(data.size());
    std::vector<std::uint32_t> src_data(data.size());
    std::sort(test_data.begin(), test_data.end());
    MockTape in(data);
    MockTape out(out_data);
    MockTape t1(t1_data);
    MockTape t0(t0_data);
    MockTape src(src_data);
    radix_sort(in, out, t1, t0, src, std::numeric_limits<uint32_t>::digits);
    ASSERT_EQ(out_data.size(), test_data.size());
    for (std::size_t i = 0; i < out_data.size(); ++i) {
        ASSERT_EQ(out_data[i], test_data[i]);
    }
}

TEST_P(test_sort_is_correct, test_merge_sort_is_correct) {
    auto data = GetParam();
    auto test_data = data;
    std::vector<std::uint32_t> out_data(data.size());
    std::vector<std::vector<std::uint32_t>> tmp_data(TMP_TAPE_NUMBER, std::vector<std::uint32_t>(data.size()));
    std::sort(test_data.begin(), test_data.end());
    MockTape in(data);
    MockTape out(out_data);
    std::vector<MockTape> tapes;
    tapes.reserve(TMP_TAPE_NUMBER);
    std::array<Tape *, TMP_TAPE_NUMBER> tape_ptrs;
    for (std::uint64_t i = 0; i < TMP_TAPE_NUMBER; ++i) {
        tapes.push_back(MockTape(tmp_data[i]));
        tape_ptrs[i] = &tapes.back();
    }
    merge_sort(in, out, tape_ptrs);
    ASSERT_EQ(out_data.size(), test_data.size());
    for (std::size_t i = 0; i < out_data.size(); ++i) {
        ASSERT_EQ(out_data[i], test_data[i]);
    }
}

TEST_P(test_sort_is_correct, test_tape_sort_is_correct) {
    auto data = GetParam();
    auto test_data = data;
    std::vector<std::uint32_t> out_data(data.size());
    std::vector<std::vector<std::uint32_t>> tmp_data(TMP_TAPE_NUMBER, std::vector<std::uint32_t>(data.size()));
    std::sort(test_data.begin(), test_data.end());
    MockTape in(data);
    MockTape out(out_data);
    std::vector<MockTape> tapes;
    tapes.reserve(TMP_TAPE_NUMBER);
    std::array<Tape *, TMP_TAPE_NUMBER> tape_ptrs;
    for (std::uint64_t i = 0; i < TMP_TAPE_NUMBER; ++i) {
        tapes.push_back(MockTape(tmp_data[i]));
        tape_ptrs[i] = &tapes.back();
    }
    tape_sort(in, out, tape_ptrs);
    ASSERT_EQ(out_data.size(), test_data.size());
    for (std::size_t i = 0; i < out_data.size(); ++i) {
        ASSERT_EQ(out_data[i], test_data[i]);
    }
}

INSTANTIATE_TEST_SUITE_P(
    test_sort_is_correct,
    test_sort_is_correct,
    ::testing::ValuesIn( // TODO: int32
        random_cases
    )
);
