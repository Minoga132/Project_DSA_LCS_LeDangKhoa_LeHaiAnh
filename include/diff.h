#ifndef DIFF_H
#define DIFF_H

#include <cstdint>
#include <vector>

enum class DiffOp { KEEP, ADD, DEL
};

struct DiffLine {
    DiffOp op;
    int idxA;
    int idxB;
};

std::vector<DiffLine> diff_hashes(const std::vector<uint32_t> &a, const std::vector<uint32_t> &b);
#endif