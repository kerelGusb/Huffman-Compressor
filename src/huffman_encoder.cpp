#include "huffman_encoder.h"

namespace Huffman {


HuffmanEncoder::HuffmanEncoder(const std::string &src_filename) : HuffmanArchiver(src_filename) {
    std::ifstream istr(src_filename, std::ios::in | std::ios::binary);

    if (!istr.is_open()) throw HuffmanException("LOAD: source file does not exist.");

    symb_codes_ = std::map<char, std::string>();

    BinaryIOHelper bin = BinaryIOHelper();

    char symb;

    while (istr) {
        bin.read_char(istr, symb);
        if (istr)
            symb_count_[symb]++;
    }

    get_symb_codes();
}


ArchiveStats HuffmanEncoder::translate_data(const std::string& dest_filename) {
    std::ifstream istr(src_filename_, std::ios::in | std::ios::binary);
    std::ofstream ostr(dest_filename, std::ios::in | std::ios::binary | std::ios::trunc);

    if (!istr.is_open()) throw HuffmanException("LOAD: source file does not exist.");
    if (!ostr.is_open()) throw HuffmanException("LOAD: destination file does not exist.");

    ArchiveStats stats = encode_binary_data(istr, ostr);
    return stats;
}


ArchiveStats HuffmanEncoder::encode_binary_data(std::ifstream &istr, std::ofstream &ostr) {
    BinaryIOHelper bout = BinaryIOHelper();
    if (symb_count_.size() != 0)
        bout.write_int32(ostr, static_cast<int>(symb_count_.size()));

    size_t bytes_in_cnt = 0;
    size_t bits_out_cnt = 0;

    for (const auto &symb: symb_count_) {
        bout.write_char(ostr, symb.first);
        bout.write_int32(ostr, symb.second);
        bytes_in_cnt += symb.second;
        bits_out_cnt += symb_codes_[symb.first].size() * symb.second;
    }

    size_t bytes_out_cnt = 0;
    if (bits_out_cnt != 0)
        bytes_out_cnt = (bits_out_cnt - 1) / 8 + 1;

    size_t add_data_bytes_cnt = 0;
    if (symb_count_.size() != 0)
        add_data_bytes_cnt = 4 + 5 * symb_count_.size();

    if (bytes_in_cnt != 0) {
        bout.write_int32(ostr, static_cast<int>(bytes_in_cnt));
        add_data_bytes_cnt += 4;
    }

    if (bytes_out_cnt != 0) {
        bout.write_int32(ostr, static_cast<int>(bytes_out_cnt));
        add_data_bytes_cnt += 4;
    }

    while (istr) {
        char cur_char = istr.get();
        if (istr)
            bout.write_bits(ostr, symb_codes_[cur_char]);
    }
    bout.write_last_byte(ostr);

    return ArchiveStats(bytes_in_cnt, bytes_out_cnt, add_data_bytes_cnt);
}


void HuffmanEncoder::get_symb_codes() {
    HuffmanTree tree = HuffmanTree(symb_count_);
    symb_codes_ = tree.get_symb_codes();
}


}