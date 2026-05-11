#include "file_tape.h"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <thread>

static inline void read_config(std::ifstream &config, std::chrono::milliseconds *value, std::string_view token_name);

void FileTape::configure_delays(const std::string &file_path) {
    std::ifstream config;
    config.exceptions(std::fstream::failbit | std::fstream::badbit);
    config.open(file_path);
    read_config(config, &read_delay, "read_delay:");
    read_config(config, &write_delay, "write_delay:");
    read_config(config, &move_delay, "move_delay:");
    read_config(config, &reset_delay, "reset_delay:");
    was_configured = true;
}

static inline void read_config(std::ifstream &config, std::chrono::milliseconds *value, std::string_view token_name) {
    std::string token;
    std::uint64_t tmp_value;
    config >> token;
    if (token != token_name) {
        std::string err = token + std::string(token_name);
        std::cout << err << std::endl;
        throw std::invalid_argument("Invalid configuration file format");
    }
    config >> tmp_value;
    if (tmp_value > static_cast<std::uint64_t>(std::chrono::milliseconds::max().count())) {
        throw std::invalid_argument("Read delay must be in appropriate borders");
    }
    *value = std::chrono::milliseconds(tmp_value);
}

FileTape FileTape::create_tape_with_length(const std::string &file_path, std::uint64_t length) {
    if (!was_configured) {
        throw std::runtime_error("FileTape is not configured");
    }
    if (length == 0) {
        throw std::invalid_argument("FileTape is empty");
    }
    FileTape result;
    result.file.exceptions(std::fstream::failbit | std::fstream::badbit);
    result.file.open(file_path, std::fstream::in | std::fstream::out | std::fstream::binary | std::ios::trunc);
    result.length = length;
    result.write(0);
    return result;
}

FileTape FileTape::create_from_file(const std::string &file_path) {
    if (!was_configured) {
        throw std::runtime_error("FileTape is not configured");
    }
    FileTape result;
    result.file.exceptions(std::fstream::failbit | std::fstream::badbit);
    result.file.open(file_path, std::fstream::in | std::fstream::out | std::fstream::binary);
    result.file.seekg(0, std::ios::end);
    result.length = static_cast<std::uint64_t>(result.file.tellg()) / sizeof(std::uint32_t);
    result.file.seekg(0, std::ios::beg);
    if (result.length == 0) {
        throw std::invalid_argument("FileTape is empty");
    }
    return result;
}

std::uint32_t FileTape::read() {
    auto original_pos = file.tellg();
    std::array<unsigned char, sizeof(std::uint32_t)> buf;
    file.read(reinterpret_cast<char*>(buf.data()), buf.size());
    file.seekg(original_pos);
    file.seekp(file.tellg());
    std::this_thread::sleep_for(read_delay);
    return (static_cast<std::uint32_t>(buf[0]) << 24) |
           (static_cast<std::uint32_t>(buf[1]) << 16) |
           (static_cast<std::uint32_t>(buf[2]) <<  8) |
           (static_cast<std::uint32_t>(buf[3]));
}

void FileTape::write(std::uint32_t value) {
    const unsigned char bytes[sizeof(std::uint32_t)] = {
        static_cast<unsigned char>((value >> 24) & 0xFF),
        static_cast<unsigned char>((value >> 16) & 0xFF),
        static_cast<unsigned char>((value >> 8) & 0xFF),
        static_cast<unsigned char>(value & 0xFF)
    };
    std::this_thread::sleep_for(write_delay);
    auto original_pos = file.tellp();
    file.write(reinterpret_cast<const char*>(bytes), sizeof(bytes));
    file.seekp(original_pos);
    file.seekg(file.tellp());
}

bool FileTape::move_tape(Direction dir) {
    std::uint64_t pos_change;
    switch (dir) {
        case Direction::LEFT:
            pos_change = std::numeric_limits<std::uint64_t>::max();
            break;
        case Direction::RIGHT:
            pos_change = 1;
            break;
    }
    std::this_thread::sleep_for(move_delay);
    if (pos + pos_change == length || (pos_change != 1 && pos == 0)) {
        return false;
    }
    file.seekp(static_cast<std::fstream::off_type>(sizeof(std::uint32_t) * pos_change), std::ios::cur);
    file.seekg(file.tellp());
    pos += pos_change;
    return true;
}

void FileTape::reset() {
    file.seekg(0);
    file.seekp(0);
    pos = 0;
    std::this_thread::sleep_for(reset_delay);
}

std::uint64_t FileTape::get_length() const {
    return length;
}

bool FileTape::was_configured = false;
std::chrono::milliseconds FileTape::read_delay;
std::chrono::milliseconds FileTape::write_delay;
std::chrono::milliseconds FileTape::move_delay;
std::chrono::milliseconds FileTape::reset_delay;
