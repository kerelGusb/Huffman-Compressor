#ifndef HW_02_HUFFMAN_HUFFMAN_DECODER_H
#define HW_02_HUFFMAN_HUFFMAN_DECODER_H

#include "huffman_archiver.h"
#include <fstream>


namespace Huffman {


class HuffmanDecoder : public HuffmanArchiver {
public:
    HuffmanDecoder(const std::string& src_filename);
    ~HuffmanDecoder();
    ArchiveStats translate_data(const std::string& dest_filename);

private:
    ArchiveStats decode_binary_data(std::ifstream& istr, std::ofstream& ostr);
    void read_encoded_table(std::ifstream& s);

    size_t data_start_position_;

    HuffmanTree* tree_;

};


}


#endif //HW_02_HUFFMAN_HUFFMAN_DECODER_H
