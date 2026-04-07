#ifndef HW_02_HUFFMAN_HUFFMAN_ENCODER_H
#define HW_02_HUFFMAN_HUFFMAN_ENCODER_H

#include "huffman_archiver.h"


namespace Huffman {


class HuffmanEncoder : public HuffmanArchiver {
public:
    HuffmanEncoder(const std::string &src_filename);

    ArchiveStats translate_data(const std::string &dest_filename);

private:
    ArchiveStats encode_binary_data(std::ifstream &istr, std::ofstream &ostr);

    void get_symb_codes();

    std::map<char, std::string> symb_codes_;
};


}

#endif //HW_02_HUFFMAN_HUFFMAN_ENCODER_H
