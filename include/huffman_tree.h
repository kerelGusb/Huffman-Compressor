#ifndef HW_02_HUFFMAN_HUFFMAN_H
#define HW_02_HUFFMAN_HUFFMAN_H

#include "binary_io_helper.h"
#include <map>
#include <string>


namespace Huffman {


struct HuffmanNode {
    HuffmanNode(int cnt, char symb, HuffmanNode* left = nullptr, HuffmanNode* right = nullptr);
    ~HuffmanNode();

    int cnt;
    char symb;
    HuffmanNode* left;
    HuffmanNode* right;
};

struct cmpNode {
    bool operator()(const HuffmanNode* a, const HuffmanNode* b) const {
        return a->cnt > b->cnt;
    }
};

class HuffmanTree {
public:
    HuffmanTree();
    HuffmanTree(const std::map<char, int>& symb_count);
    ~HuffmanTree();

    const std::map<char, std::string>& get_symb_codes() const;

    char get_next_symb(std::ifstream& s, BinaryIOHelper& bin) const;

private:
    void add_symb_code(HuffmanNode* node, const std::string& code);

    HuffmanNode* root_;
    std::map<char, std::string> symb_codes_;
};


class HuffmanException : std::runtime_error {
public:
    HuffmanException(const std::string& message);
};


}

#endif //HW_02_HUFFMAN_HUFFMAN_H
