#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

// Tạo n dòng, mỗi dòng gồm số thứ tự và 20 chữ cái ngẫu nhiên
static std::vector<std::string> make_lines(int n, std::mt19937 &rng) {
    std::vector<std::string> lines(n);
    for (int i = 0; i < n; ++i) {
        lines[i] = "dong " + std::to_string(i + 1) + " ";
        for (int k = 0; k < 20; ++k) lines[i] += static_cast<char>('a' + rng() % 26);
    }
    return lines;
}

// Sửa ngẫu nhiên đúng k dòng khác nhau
static void edit_lines(std::vector<std::string> &lines, int k, std::mt19937 &rng) {
    int n = static_cast<int>(lines.size());
    std::vector<int> idx(n);
    for (int i = 0; i < n; ++i) idx[i] = i;
    for (int i = 0; i < k; ++i) {
        std::swap(idx[i], idx[i + rng() % (n - i)]);
        lines[idx[i]] += " da sua";
    }
}

// Ghi các dòng ra file, trả về false nếu không ghi được
static bool write_lines(const std::string &path, const std::vector<std::string> &lines) {
    std::ofstream out(path, std::ios::binary);
    for (const std::string &line : lines) out << line << '\n';
    out.close();
    return !out.fail();
}

// Đọc tham số, sinh file A rồi sửa p% dòng để ra file B
int main(int argc, char *argv[]) {
    if (argc != 5 && argc != 6) {
        std::cerr << "Cach dung: " << argv[0] << " n p fileA fileB [seed]\n";
        return 2;
    }
    int n = std::atoi(argv[1]);
    double p = std::atof(argv[2]);
    unsigned seed = argc == 6 ? std::strtoul(argv[5], nullptr, 10) : 1;
    if (n <= 0 || p < 0 || p > 100) {
        std::cerr << "Loi: can n > 0 va 0 <= p <= 100\n";
        return 2;
    }

    std::mt19937 rng(seed);
    std::vector<std::string> a = make_lines(n, rng);
    std::vector<std::string> b = a;
    int k = static_cast<int>(n * p / 100 + 0.5);
    edit_lines(b, k, rng);

    if (!write_lines(argv[3], a) || !write_lines(argv[4], b)) {
        std::cerr << "Loi: khong ghi duoc file\n";
        return 2;
    }
    std::cout << "Da sinh " << n << " dong, sua " << k << " dong (seed " << seed << ")\n";
    return 0;
}