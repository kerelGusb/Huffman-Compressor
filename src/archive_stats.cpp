#include "archive_stats.h"

namespace Huffman {


ArchiveStats::ArchiveStats(std::size_t src_data_size, std::size_t dest_data_size, std::size_t add_data_size) {
    src_data_size_ = src_data_size;
    dest_data_size_ = dest_data_size;
    add_data_size_ = add_data_size;
}

std::ostream &operator<<(std::ostream &s, const ArchiveStats &stats) {
    s << stats.src_data_size_ << std::endl
      << stats.dest_data_size_ << std::endl
      << stats.add_data_size_ << std::endl;
    return s;
}


}