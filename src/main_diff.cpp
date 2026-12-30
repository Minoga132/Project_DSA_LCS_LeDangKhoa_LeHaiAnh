#include <iostream>
#include <new>
#include <string>
#include <vector>
#include "diff.h"
#include "fileio.h"

static void print_usage(const char *prog) {
    std::cerr << "Cach dung: " << prog << " file1 file2 [--stats] [--lowmem]\n" << "  --lowmem  dung Hirschberg, it ton bo nho (cho file lon)\n" << "  --stats   in them so dong giu / xoa / them o cuoi\n";
}
int main(int argc, char *argv[]) {
    std::vector<std::string> files;
    bool show_stats = false;
    bool use_lowmem = false;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--stats") {
            show_stats = true;
        } else if (arg == "--lowmem") {
            use_lowmem = true;
        } else {
            files.push_back(arg);
        }
    }
    if (files.size() != 2) {
        print_usage(argv[0]);
        return 2;
    }

    FileLines fa, fb;
    if (!read_lines(files[0], fa)) {
        std::cerr << "Loi: khong mo duoc file " << files[0] << "\n";
        return 2;
    }
    if (!read_lines(files[1], fb)) {
        std::cerr << "Loi: khong mo duoc file " << files[1] << "\n";
        return 2;
    }

    std::vector<DiffLine> ops;
    try {
        ops = use_lowmem ? diff_hashes_lowmem(fa.hashes, fb.hashes) : diff_hashes(fa.hashes, fb.hashes);
    } catch (const std::bad_alloc &) {
        std::cerr << "Loi: het bo nho de dung bang DP (" << fa.lines.size() << " x " << fb.lines.size() << " dong)\n";
        return 2;
    }
    int keep = 0, del = 0, add = 0, collisions = 0;
    for (const DiffLine &d : ops) {
        if (d.op == DiffOp::KEEP) {
            ++keep;
            if (fa.lines[d.idxA] != fb.lines[d.idxB]) ++collisions;
        } else if (d.op == DiffOp::DEL) {
            ++del;
        } else {
            ++add;
        }
    }
    print_diff(ops, fa.lines, fb.lines);
    if (collisions > 0) {
        std::cerr << "Canh bao: " << collisions << " cap dong trung hash nhung noi dung khac nhau\n";
    }
    if (show_stats) {
        std::cout << "---\n" << "giu: " << keep << ", xoa: " << del << ", them: " << add << "\n";
    }
    return (del == 0 && add == 0) ? 0 : 1;
}