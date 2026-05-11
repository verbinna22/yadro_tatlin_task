
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "file_tape.h"
#include "merge_sort.h"
#include "sort.h"

int main(int argc, const char** argv) { // TODO: check errors (std::bad_alloc too)
    if (argc < 3 || argc > 4) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file> [config_file]" << std::endl;
        return 1;
    }
    const char *config_path = (argc == 4) ? argv[3] : "../../config.txt";
    FileTape::configure_delays(config_path);
    FileTape in = FileTape::create_from_file(argv[1]);
    FileTape out = FileTape::create_tape_with_length(argv[2], in.get_length());
    std::vector<FileTape> tmp_tapes;
    tmp_tapes.reserve(TMP_TAPE_NUMBER);
    std::array<Tape *, TMP_TAPE_NUMBER> tmp_tape_ptrs;
    for (std::size_t i = 0; i < TMP_TAPE_NUMBER; ++i) {
        tmp_tapes.push_back(FileTape::create_tape_with_length("/tmp/tmp_tape_" + std::to_string(i), in.get_length()));
        tmp_tape_ptrs[i] = &tmp_tapes[i];
    }
    tape_sort(in, out, tmp_tape_ptrs);
    return 0; // TODO: cmake
}
