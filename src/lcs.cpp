#include "lcs.h"
#include <algorithm>

Table lcs_build_table(const std::string &a, const std::string &b) {
    int n = a.size(), m = b.size();
    Table dp = make_table(n + 1, m + 1);

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp;
}

int lcs_length(const std::string &a, const std::string &b) {
    Table dp = lcs_build_table(a, b);
    return dp[a.size()][b.size()];
}