#ifndef HW_02_HUFFMAN_HUFFMAN_ARCHIVER_H
#define HW_02_HUFFMAN_HUFFMAN_ARCHIVER_H

#include "huffman_tree.h"
#include "archive_stats.h"
#include "binary_io_helper.h"

namespace Huffman {


class HuffmanArchiver {
public:
    HuffmanArchiver(const std::string& src_filename);

    virtual ArchiveStats translate_data(const std::string& dest_filename) = 0;
protected:
    std::string src_filename_;
    std::map<char, int> symb_count_;
};


}

#endif //HW_02_HUFFMAN_HUFFMAN_ARCHIVER_H
