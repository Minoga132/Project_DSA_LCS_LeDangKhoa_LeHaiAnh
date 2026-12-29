#include <algorithm>
#include "diff.h"
namespace {
using Lines = std::vector<uint32_t>;

std::vector<int> forward_row(const Lines &a, int aLo, int aHi, const Lines &b, int bLo, int bHi) {
    const int m = bHi - bLo;
    std::vector<int> row(m + 1, 0);
    for (int i = aLo; i < aHi; ++i) {
        int diag = 0;
        for (int j = 1; j <= m; ++j) {
            int up = row[j];
            row[j] = (a[i] == b[bLo + j - 1]) ? diag + 1 : std::max(up, row[j - 1]);
            diag = up;
        }
    }
    return row;
}

std::vector<int> backward_row(const Lines &a, int aLo, int aHi, const Lines &b, int bLo, int bHi) {
    const int m = bHi - bLo;
    std::vector<int> row(m + 1, 0);
    for (int i = aHi - 1; i >= aLo; --i) {
        int diag = 0;
        for (int j = 1; j <= m; ++j) {
            int up = row[j];
            row[j] = (a[i] == b[bHi - j]) ? diag + 1 : std::max(up, row[j - 1]);
            diag = up;
        }
    }
    return row;
}

void solve(const Lines &a, int aLo, int aHi,
           const Lines &b, int bLo, int bHi, std::vector<DiffLine> &out) {

    if (aLo == aHi) {
        for (int j = bLo; j < bHi; ++j) out.push_back({DiffOp::ADD, -1, j});
        return;
    }

    if (aHi - aLo == 1) {
        int match = -1;
        for (int j = bLo; j < bHi && match < 0; ++j) {
            if (b[j] == a[aLo]) match = j;
        }
        if (match < 0) out.push_back({DiffOp::DEL, aLo, -1});
        for (int j = bLo; j < bHi; ++j) {
            if (j == match) out.push_back({DiffOp::KEEP, aLo, j});
            else out.push_back({DiffOp::ADD, -1, j});
        }
        return;
    }

    const int mid = aLo + (aHi - aLo) / 2;
    const int m = bHi - bLo;
    int best = 0;
    {
        std::vector<int> left = forward_row(a, aLo, mid, b, bLo, bHi);
        std::vector<int> right = backward_row(a, mid, aHi, b, bLo, bHi);
        for (int k = 1; k <= m; ++k) {
            if (left[k] + right[m - k] > left[best] + right[m - best]) best = k;
        }
    }
    solve(a, aLo, mid, b, bLo, bLo + best, out);
    solve(a, mid, aHi, b, bLo + best, bHi, out);
}
}

std::vector<DiffLine> diff_hashes_lowmem(const std::vector<uint32_t> &a, const std::vector<uint32_t> &b) {
    std::vector<DiffLine> out;
    solve(a, 0, static_cast<int>(a.size()), b, 0, static_cast<int>(b.size()), out);
    return out;
}
