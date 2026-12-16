#include <algorithm>
#include <iostream>
#include "lcs.h"

std::string lcs_traceback(const Table &dp, const std::string &a, const std::string &b) {
    std::string res;
    size_t i = a.size(), j = b.size();
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            res.push_back(a[i - 1]);
            --i;
            --j;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }
    std::reverse(res.begin(), res.end());
    return res;
}

void lcs_print_aligned(const Table &dp, const std::string &a, const std::string &b) {
    std::string top, mid, bot;
    size_t i = a.size(), j = b.size();
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && a[i - 1] == b[j - 1]) {
            top += a[i - 1]; mid += '|'; bot += b[j - 1];
            --i; 
            --j;
        } else if (i > 0 && (j == 0 || dp[i - 1][j] >= dp[i][j - 1])) {
            top += a[i - 1];
            mid += ' ';
            bot += '-';
            --i;
        } else {
            top += '-';
            mid += ' '; 
            bot += b[j - 1];
            --j;
        }
    }
    std::reverse(top.begin(), top.end());
    std::reverse(mid.begin(), mid.end());
    std::reverse(bot.begin(), bot.end());
    std::cout << "a: " << top << "\n   " << mid << "\nb: " << bot << "\n";
}