#include "edit_distance.h"
#include <algorithm>

Table ed_build_table(const std::string& a, const std::string& b) {
    int n = a.size();
    int m = b.size();
    Table d(n + 1, std::vector<int>(m + 1, 0));

    for (int i = 0; i <= n; i++) {
        d[i][0] = i;
    }
    for (int j = 0; j <= m; j++) {
        d[0][j] = j;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {

            if (a[i - 1] == b[j - 1]) {
                d[i][j] = d[i - 1][j - 1];
            }
            else {
                d[i][j] = 1 + std::min({
                    d[i - 1][j],
                    d[i][j - 1],
                    d[i - 1][j - 1]
                });
            }
        }
    }

    return d;
}
int ed_distance(const std::string& a, const std::string& b) {
    Table d = ed_build_table(a, b);
    return d[a.size()][b.size()];
}
