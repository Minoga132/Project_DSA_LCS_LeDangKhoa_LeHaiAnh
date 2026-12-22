#include "fileio.h"
#include <fstream>

uint32_t hash_djb2(const std::string &s) {
    uint32_t h = 5381;
    for (unsigned char c : s) h = h * 33 + c;
    return h;
}

bool read_lines(const std::string &path, FileLines &out) {
    out.lines.clear();
    out.hashes.clear();

    std::ifstream in(path, std::ios::binary);
    if (!in) return false;

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        out.hashes.push_back(hash_djb2(line));
        out.lines.push_back(line);
    }
    return true;
}