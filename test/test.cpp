#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "huffman_encoder.h"
#include "huffman_decoder.h"
#include <fstream>
#include <iterator>
#include <string>

bool check_are_files_equal(const std::string& input_file, const std::string& output_file) {
    std::ifstream first(input_file, std::ios::binary | std::ios::app);
    std::ifstream second(output_file, std::ios::binary | std::ios::app);
    if (first.fail() || second.fail()) {
        return false;
    }
    if (first.tellg() != second.tellg()) {
        return false;
    }
    first.seekg(0, std::ifstream::beg);
    second.seekg(0, std::ifstream::beg);
    return std::equal(std::istreambuf_iterator<char>(first.rdbuf()),
                      std::istreambuf_iterator<char>(),
                      std::istreambuf_iterator<char>(second.rdbuf()));
}

void encode_and_decode(const std::string& input_file, const std::string& mid_file, const std::string& output_file) {
    Huffman::HuffmanEncoder encoder = Huffman::HuffmanEncoder(input_file);
    encoder.translate_data(mid_file);
    Huffman::HuffmanDecoder decoder = Huffman::HuffmanDecoder(mid_file);
    decoder.translate_data(output_file);
}

TEST_CASE("Encoding empty file") {
    std::string src_filename = "samples/input_test_files/test_empty_in.txt";
    std::string dest_filename = "samples/output_test_files/test_empty_encoded.bin";
    Huffman::HuffmanEncoder encoder = Huffman::HuffmanEncoder(src_filename);
    encoder.translate_data(dest_filename);
    std::ifstream s(dest_filename, std::ios::binary);
    CHECK(s.peek() == EOF);
}

TEST_CASE("Decoding empty file") {
    std::string src_filename = "samples/input_test_files/test_empty_in.txt";
    std::string dest_filename = "samples/output_test_files/test_empty_decoded.bin";
    Huffman::HuffmanDecoder decoder = Huffman::HuffmanDecoder(src_filename);
    decoder.translate_data(dest_filename);
    std::ifstream s(dest_filename, std::ios::binary);
    CHECK(s.peek() == EOF);
}

TEST_CASE("Encoding and decoding alphabet") {
    std::string src_filename = "samples/input_test_files/test_alphabet_in.bin";
    std::string encoded_filename = "samples/output_test_files/test_alphabet_encoded.txt";
    std::string decoded_filename = "samples/output_test_files/test_alphabet_decoded.bin";

    encode_and_decode(src_filename, encoded_filename, decoded_filename);

    CHECK(check_are_files_equal(src_filename, decoded_filename));
}

TEST_CASE("Encoding and decoding simple file") {
    std::string src_filename = "samples/input_test_files/test_alphabet_in.bin";
    std::string encoded_filename = "samples/output_test_files/test_simple_encoded.txt";
    std::string decoded_filename = "samples/output_test_files/test_simple_decoded.bin";

    encode_and_decode(src_filename, encoded_filename, decoded_filename);

    CHECK(check_are_files_equal(src_filename, decoded_filename));
}

TEST_CASE("Encoding and decoding file with War and Peace") {
    std::string src_filename = "samples/input_test_files/test_war_and_peace_in.txt";
    std::string encoded_filename = "samples/output_test_files/test_war_and_peace_encoded.txt";
    std::string decoded_filename = "samples/output_test_files/test_war_and_peace_decoded.txt";

    encode_and_decode(src_filename, encoded_filename, decoded_filename);

    CHECK(check_are_files_equal(src_filename, decoded_filename));
}

TEST_CASE("Test for debug") {
    std::string src_filename = "samples/input_test_files/test_my_test_in.bin";
    std::string encoded_filename = "samples/output_test_files/test_my_test_encoded.bin";
    std::string decoded_filename = "samples/output_test_files/test_my_test_decoded.bin";

    encode_and_decode(src_filename, encoded_filename, decoded_filename);

    CHECK(check_are_files_equal(src_filename, decoded_filename));
}