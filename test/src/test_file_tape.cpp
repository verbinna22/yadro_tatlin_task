#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <ios>
#include <stdexcept>
#include <vector>

#include "direction.h"
#include "file_tape.h"

const char *config_path = "/dev/shm/config.txt";
const char *config_path_err = "/dev/shm/config_err1.txt";
const char *in_path = "/dev/shm/in.txt";
const char *in_new_path = "/dev/shm/in_new.txt";

constexpr std::uint32_t swap_endian(std::uint32_t value) { // TODO: utils
    if constexpr (std::endian::native == std::endian::big) {
        return value;
    } else {
        return ((value & 0x000000FF) << 24) |
               ((value & 0x0000FF00) << 8)  |
               ((value & 0x00FF0000) >> 8)  |
               ((value & 0xFF000000) >> 24);
    }
}

constexpr std::uint32_t operator"" _big(unsigned long long val) {
    return swap_endian(static_cast<std::uint32_t>(val));
}

class FileTapeTest : public ::testing::Test {
public:
    std::vector<uint32_t> data = {5_big, 4_big, 19_big, 56_big, 123_big, 239_big, 11_big, 80_big};
protected:
    void create_config(const char *path, const char *text) {
        std::ofstream config;
        config.exceptions(std::ios_base::failbit | std::ios_base::badbit);
        config.open(path);
        config << text;
    }

    void SetUp() override {
        create_config(config_path, "read_delay: 100\nwrite_delay: 200\nmove_delay: 400\nreset_delay: 600\n");
        create_config(config_path_err, "read_delayi: 100\nwrite_delay: 200\nmove_delay: 400\nreset_delay: 600\n");
        std::ofstream in;
        in.exceptions(std::ios_base::failbit | std::ios_base::badbit);
        in.open(in_path, std::ofstream::out | std::ofstream::binary);
        in.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size() * sizeof(uint32_t)));
    }

    void TearDown() override {
        std::filesystem::remove(config_path);
        std::filesystem::remove(config_path_err);
        std::filesystem::remove(in_path);
        std::filesystem::remove(in_new_path);
    }
};

// These tests must be FIRST
TEST_F(FileTapeTest, test_error_without_config) {
    ASSERT_THROW(FileTape::create_from_file(in_path), std::runtime_error);
}

// These tests must be FIRST
TEST_F(FileTapeTest, test_new_file_error_without_config) {
    ASSERT_THROW(FileTape::create_tape_with_length(in_new_path, 10), std::runtime_error);
}

TEST_F(FileTapeTest, test_configure_delays_throws_exception_if_not_exists) {
    ASSERT_THROW(FileTape::configure_delays("/dev/shm/unknown"), std::ios_base::failure);
}

TEST_F(FileTapeTest, test_create_from_file_throws_exception_if_not_exists) {
    FileTape::configure_delays(config_path);
    ASSERT_THROW(FileTape::create_from_file("/dev/shm/unknown"), std::ios_base::failure);
}

TEST_F(FileTapeTest, test_create_tape_with_length_throws_exception_if_not_exists) {
    FileTape::configure_delays(config_path);
    ASSERT_THROW(FileTape::create_tape_with_length("/unknown", 10), std::ios_base::failure);
}

TEST_F(FileTapeTest, test_read) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_from_file(in_path);
    ASSERT_EQ(tape.get_length(), data.size());
    auto start = std::chrono::steady_clock::now();
    ASSERT_EQ(tape.read(), 5);
    auto end = std::chrono::steady_clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    ASSERT_GE(diff, 100);
}

TEST_F(FileTapeTest, test_write) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_from_file(in_path);
    auto start = std::chrono::steady_clock::now();
    tape.write(10);
    auto end = std::chrono::steady_clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    ASSERT_GE(diff, 200);
    ASSERT_EQ(tape.read(), 10);
}

TEST_F(FileTapeTest, test_move_forward_true) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_from_file(in_path);
    auto start = std::chrono::steady_clock::now();
    auto result = tape.move_tape(Direction::RIGHT);
    auto end = std::chrono::steady_clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    ASSERT_GE(diff, 400);
    ASSERT_TRUE(result);
    ASSERT_EQ(tape.read(), 4);
}

TEST_F(FileTapeTest, test_move_backward_false) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_from_file(in_path);
    auto start = std::chrono::steady_clock::now();
    auto result = tape.move_tape(Direction::LEFT);
    auto end = std::chrono::steady_clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    ASSERT_GE(diff, 400);
    ASSERT_FALSE(result);
    ASSERT_EQ(tape.read(), 5);
}

TEST_F(FileTapeTest, test_move_forward_backward_true) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_from_file(in_path);
    auto result = tape.move_tape(Direction::RIGHT);
    result = tape.move_tape(Direction::LEFT) &&  result;
    ASSERT_TRUE(result);
    ASSERT_EQ(tape.read(), 5);
}

TEST_F(FileTapeTest, test_move_forward_reset) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_from_file(in_path);
    tape.move_tape(Direction::RIGHT);
    tape.move_tape(Direction::RIGHT);
    tape.move_tape(Direction::RIGHT);
    tape.move_tape(Direction::RIGHT);
    auto start = std::chrono::steady_clock::now();
    tape.reset();
    auto end = std::chrono::steady_clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    ASSERT_GE(diff, 600);
    ASSERT_EQ(tape.read(), 5);
}

TEST_F(FileTapeTest, test_move_reset) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_from_file(in_path);
    tape.reset();
    ASSERT_EQ(tape.read(), 5);
}

TEST_F(FileTapeTest, test_new_file) {
    FileTape::configure_delays(config_path);
    auto tape = FileTape::create_tape_with_length(in_new_path, 10);
    ASSERT_EQ(tape.get_length(), 10);
    ASSERT_EQ(tape.read(), 0);
}

TEST_F(FileTapeTest, test_read_config_throws_error_if_invalid) {
    ASSERT_THROW(FileTape::configure_delays(config_path_err), std::invalid_argument);
}
