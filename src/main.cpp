#include "huffman_encoder.h"
#include "huffman_decoder.h"
#include <cstring>
#include <iostream>
#include <stdexcept>

using namespace Huffman;

int main(int argc, char* argv[]) {
    try {
        bool is_decoding = false;
        bool is_src_specified = false;
        bool is_dest_specified = false;
        bool archiver_type_specified = false;
        std::string src_filename, dest_filename;

        if (argc != 6)
            throw HuffmanException("ARGS: Incorrect count of arguments");
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-c") == 0)
                archiver_type_specified = true;

            if (strcmp(argv[i], "-u") == 0) {
                is_decoding = true;
                archiver_type_specified = true;
            }

            if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--file") == 0) {
                if (i == argc - 1)
                    throw HuffmanException("ARGS: Incorrect arguments");
                i++;
                src_filename = argv[i];
                is_src_specified = true;
            }

            if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
                if (i == argc - 1)
                    throw HuffmanException("ARGS: Incorrect arguments");
                i++;
                dest_filename = argv[i];
                is_dest_specified = true;
            }
        }

        if (!(archiver_type_specified && is_src_specified && is_dest_specified))
            throw HuffmanException("ARGS: Not enough arguments");

        if (is_decoding) {
            HuffmanDecoder decoder{src_filename};
            std::cout << decoder.translate_data(dest_filename);
        }

        else {
            HuffmanEncoder encoder{src_filename};
            std::cout << encoder.translate_data(dest_filename);
        }
    }
    catch (std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}