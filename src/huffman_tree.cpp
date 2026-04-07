#include "huffman_tree.h"
#include <queue>
#include <vector>

namespace Huffman {


HuffmanNode::HuffmanNode(int cnt, char symb, HuffmanNode* left, HuffmanNode* right) {
    this->cnt = cnt;
    this->symb = symb;
    this->left = left;
    this->right = right;

    if (left) this->cnt += left->cnt;
    if (right) this->cnt += right->cnt;
}

HuffmanNode::~HuffmanNode() {
    delete left;
    delete right;
}

HuffmanTree::HuffmanTree() {
    root_ = nullptr;
    symb_codes_ = std::map<char, std::string>();
}

HuffmanTree::HuffmanTree(const std::map<char, int>& symb_count) {
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, cmpNode> q;
    for (const auto& symb : symb_count) {
        q.push(new HuffmanNode(symb.second, symb.first));
    }
    while (q.size() > 1) {
        HuffmanNode* first = q.top();
        q.pop();
        HuffmanNode* second = q.top();
        q.pop();
        HuffmanNode* newHNode = new HuffmanNode(0, '?', first, second);
        q.push(newHNode);
    }
    if (q.empty())
        root_ = nullptr;
    else
        root_ = q.top();

    symb_codes_ = std::map<char, std::string>();
    add_symb_code(root_, std::string{});
}

HuffmanTree::~HuffmanTree() {
    delete root_;
}

const std::map<char, std::string>& HuffmanTree::get_symb_codes() const {
    return symb_codes_;
}

void HuffmanTree::add_symb_code(HuffmanNode* node, const std::string& str) {
    if (node == nullptr)
        return;
    if (!(node->left || node->right)) {
        if (str == "")
            symb_codes_[node->symb] = "1";
        else
            symb_codes_[node->symb] = str;
        return;
    }
    add_symb_code(node->left, str + "1");
    add_symb_code(node->right, str + "0");
}


char HuffmanTree::get_next_symb(std::ifstream& s, BinaryIOHelper& bin) const {
    HuffmanNode* cur_node = root_;
    while (cur_node) {
        if ((!cur_node->left) && (!cur_node->right))
            return cur_node->symb;
        bool x;
        bin.read_bit(s, x);
        if (! s) throw HuffmanException("DECODE: Wrong data format");
        if (x) cur_node = cur_node->left;
        else cur_node = cur_node->right;
    }
    throw HuffmanException("DECODE: Wrong data format.");
}


HuffmanException::HuffmanException(const std::string& message) : std::runtime_error{message} {};


}