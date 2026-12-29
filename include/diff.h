#ifndef DIFF_H
#define DIFF_H

#include <cstdint>
#include <vector>
#include <iostream>
#include <string>

enum class DiffOp { KEEP, ADD, DEL };

struct DiffLine {
    DiffOp op;
    int idxA;
    int idxB;
};

std::vector<DiffLine> diff_hashes(const std::vector<uint32_t> &a, const std::vector<uint32_t> &b);

std::vector<DiffLine> diff_hashes_lowmem(const std::vector<uint32_t> &a, const std::vector<uint32_t> &b);

void print_diff(const std::vector<DiffLine> &ops,
                const std::vector<std::string> &linesA,
                const std::vector<std::string> &linesB,
                std::ostream &out = std::cout,
                bool show_keep = true);

#endif