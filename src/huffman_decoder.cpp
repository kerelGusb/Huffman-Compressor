#include "huffman_decoder.h"

namespace Huffman {


HuffmanDecoder::HuffmanDecoder(const std::string& src_filename) : HuffmanArchiver(src_filename) {
    std::ifstream istr(src_filename, std::ios::in | std::ios::binary);

    if (!istr.is_open()) throw HuffmanException("LOAD: source file does not exist.");

    read_encoded_table(istr);

    if (symb_count_.size() == 0) data_start_position_ = 0;
    else data_start_position_ = 4 + 5 * symb_count_.size();

    tree_ = new HuffmanTree(symb_count_);
}

HuffmanDecoder::~HuffmanDecoder() {
    delete tree_;
}


void HuffmanDecoder::read_encoded_table(std::ifstream& s) {
    BinaryIOHelper bin = BinaryIOHelper();
    int cnt;
    bin.read_int32(s, cnt);
    if (!s) cnt = 0;

    for (int i = 0; i < cnt; i++) {
        char key;
        int value;

        bin.read_char(s, key);
        if (!s) throw HuffmanException("DECODE: Wrong data format");

        bin.read_int32(s, value);
        if (!s) throw HuffmanException("DECODE: Wrong data format");

        symb_count_[key] = value;
    }
}


ArchiveStats HuffmanDecoder::translate_data(const std::string& dest_filename) {
    std::ifstream istr(src_filename_, std::ios::in | std::ios::binary);
    std::ofstream ostr(dest_filename, std::ios::in | std::ios::binary | std::ios::trunc);

    if (!istr.is_open()) throw HuffmanException("LOAD: source file does not exist.");
    if (!ostr.is_open()) throw HuffmanException("LOAD: destination file does not exist.");

    ArchiveStats stats;
    if (istr.peek() != EOF)
        stats = decode_binary_data(istr, ostr);
    return stats;

}


ArchiveStats HuffmanDecoder::decode_binary_data(std::ifstream& istr, std::ofstream& ostr) {
    BinaryIOHelper bin = BinaryIOHelper();

    istr.seekg(data_start_position_, std::ios::beg); // пропускаем таблицу, переходим к закодированным данным
    if (!istr) throw HuffmanException("DECODE: Wrong data format");

    int bytes_src_cnt = 0;
    int bytes_in_cnt = 0;

    bin.read_int32(istr, bytes_src_cnt);
    if (! istr) throw HuffmanException("DECODE: Wrong data format");

    bin.read_int32(istr, bytes_in_cnt);
    if (! istr) throw HuffmanException("DECODE: Wrong data format");

    size_t bytes_out_cnt = 0;

    for (int i = 0; i < bytes_src_cnt; i++) {
        char cur_char = tree_->get_next_symb(istr, bin);
        bin.write_char(ostr, cur_char);
        bytes_out_cnt++;
        if (! istr) throw HuffmanException("DECODE: Wrong data format");
    }

    size_t add_data_bytes_cnt = data_start_position_ + 8;
    return ArchiveStats(bytes_in_cnt, bytes_out_cnt, add_data_bytes_cnt);
}


}