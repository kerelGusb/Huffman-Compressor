#ifndef HW_02_HUFFMAN_ARCHIVE_STATS_H
#define HW_02_HUFFMAN_ARCHIVE_STATS_H

#include <iostream>


namespace Huffman {


class ArchiveStats {
public:
    ArchiveStats(std::size_t src_data_size = 0, std::size_t dest_data_size = 0, std::size_t add_data_size = 0);

    friend std::ostream &operator<<(std::ostream &s, const ArchiveStats &stats);

private:
    std::size_t src_data_size_, dest_data_size_, add_data_size_;
};


}

#endif //HW_02_HUFFMAN_ARCHIVE_STATS_H
