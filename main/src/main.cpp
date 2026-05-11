
#include <cstddef>
#include <exception>
#include <ios>
#include <iostream>
#include <new>
#include <ostream>
#include <string>

#include "file_tape.h"
#include "merge_sort.h"
#include "sort.h"

int main(int argc, const char** argv) {
    try {
        if (argc < 3 || argc > 4) {
            std::cerr << "Usage: " << argv[0] << " <input_file> <output_file> [config_file]" << std::endl;
            return 1;
        }
        const char *config_path = (argc == 4) ? argv[3] : "../config.txt";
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
    } catch (std::bad_alloc &) {
        std::cerr << "Memory allocation error" << std::endl;
        return 1;
    } catch (std::ios_base::failure &) {
        std::cerr << "I/O error" << std::endl;
        return 1;
    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0; // TODO: cmake
}
