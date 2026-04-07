#ifndef HW_02_HUFFMAN_BINARY_OUTPUT_HELPER_H
#define HW_02_HUFFMAN_BINARY_OUTPUT_HELPER_H

#include <fstream>
#include <string>

namespace Huffman {

class BinaryIOHelper {
public:
    void write_int32(std::ofstream& s, int x);
    void read_int32(std::ifstream& s, int& x);

    void write_char(std::ofstream& s, char x);
    void read_char(std::ifstream& s, char& x);

    void write_bit(std::ofstream& s, bool x);
    void read_bit(std::ifstream& s, bool& x);

    void write_bits(std::ofstream& s, const std::string& x);

    void write_last_byte(std::ofstream& s);

private:
    char cur_write_byte_ = 0;
    int bit_in_write_byte_ = 7;

    char cur_read_byte_ = 0;
    int bit_in_read_byte_ = -1;
};


}


#endif //HW_02_HUFFMAN_BINARY_OUTPUT_HELPER_H
