#ifndef FILE_TAPE_H
#define FILE_TAPE_H

#include <chrono>
#include <cstdint>
#include <fstream>

#include "tape.h"

class FileTape : public Tape {
public:
    FileTape(const FileTape &) = delete;
    FileTape(FileTape &&) noexcept = default;
    FileTape &operator=(const FileTape &) = delete;
    FileTape &operator=(FileTape &&) noexcept = default;
    ~FileTape() noexcept = default;

    static void configure_delays(const std::string &file_path);
    static FileTape create_tape_with_length(const std::string &file_path, std::uint64_t length);
    static FileTape create_from_file(const std::string &file_path);

    std::uint32_t read() override;
    void write(std::uint32_t value) override;
    bool move_tape(Direction dir) override;
    void reset() override;

    std::uint64_t get_length() const;
private:
    static std::chrono::milliseconds read_delay;
    static std::chrono::milliseconds write_delay;
    static std::chrono::milliseconds move_delay;
    static std::chrono::milliseconds reset_delay;
    static bool was_configured;

    FileTape() noexcept = default;

    mutable std::fstream file;
    std::uint64_t length = 0;
    std::uint64_t pos = 0;
};

#endif // FILE_TAPE_H
