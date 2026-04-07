#include "huffman_archiver.h"
#include <string>

namespace Huffman {


HuffmanArchiver::HuffmanArchiver(const std::string& src_filename) {
    src_filename_ = src_filename;
    symb_count_ = std::map<char, int>();
}


}