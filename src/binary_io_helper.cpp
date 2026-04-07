#include "binary_io_helper.h"

namespace Huffman {


void BinaryIOHelper::write_int32(std::ofstream& s, int x) {
    unsigned char temp[4];
    temp[0] = x;
    temp[1] = (x >> 8);
    temp[2] = (x >> 16);
    temp[3] = (x >> 24);
    s.write(reinterpret_cast<const char*>(temp), sizeof(temp));
}

void BinaryIOHelper::read_int32(std::ifstream& s, int& x) {
    unsigned char temp[4];
    s.read(reinterpret_cast<char*>(temp), sizeof(temp));
    int sum = 0;
    for (int i = 3; i >= 0; --i)
        sum = 256 * sum + temp[i];
    x = sum;
}

void BinaryIOHelper::write_char(std::ofstream& s, char x) {
    s.put(x);
}

void BinaryIOHelper::read_char(std::ifstream& s, char& x) {
    s.get(x);
}

void BinaryIOHelper::write_bit(std::ofstream& s, bool x) {
    int bit = (x) ? 1 : 0;
    cur_write_byte_ |= bit << bit_in_write_byte_--;
    if (bit_in_write_byte_ < 0) {
        s.put(cur_write_byte_);
        cur_write_byte_ = 0;
        bit_in_write_byte_ = 7;
    }
}

void BinaryIOHelper::read_bit(std::ifstream& s, bool& x) {
    if (bit_in_read_byte_ < 0) {
        s.get(cur_read_byte_);
        bit_in_read_byte_ = 7;
    }
    x = static_cast<unsigned char>(cur_read_byte_) / 128 == 1;
    cur_read_byte_ <<= 1;
    bit_in_read_byte_--;
}

void BinaryIOHelper::write_bits(std::ofstream& s, const std::string& x) {
    for (std::size_t i = 0; i < x.size(); i++) {
        write_bit(s, x[i] == '1');
    }
}

void BinaryIOHelper::write_last_byte(std::ofstream& s) {
    if (bit_in_write_byte_ < 7)
        s.put(cur_write_byte_);
}


}