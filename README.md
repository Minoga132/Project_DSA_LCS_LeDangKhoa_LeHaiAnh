# Project_DSA_LCS_LeDangKhoa_LeHaiAnh# LCS & Edit Distance – Text Diff (C++)

Project: cài đặt Longest Common Subsequence và Levenshtein Edit Distance bằng quy hoạch động, áp dụng làm công cụ so sánh hai file văn bản theo từng dòng.

## Bảng phân công

### Tuần 1 (7/12 – 11/12)
- **Lê Đăng Khoa:**
  - Repo, Makefile, README
  - `utils` (cấp phát và in bảng DP)
  - `lcs` (dựng bảng + tính độ dài), `test_lcs`
  - Tính tay Edit Distance "kitten" → "sitting"
  - AI Usage Log tuần 1
- **Lê Hải Anh:**
  - `edit_distance` (dựng bảng + tính khoảng cách)
  - `main_demo`, `test_util.h`, `test_ed`
  - Tính tay LCS "ABCBDAB" / "BDCABA"
- **Cả hai:** báo cáo tuần `docs/weekly/week1.md`
## Cấu trúc thư mục
- `src/`: mã nguồn `.cpp`
- `include/`: file header `.h`
- `tests/`: test
- `docs/`: báo cáo, bảng tính tay, AI usage log

## Build và chạy
Cần `g++` (C++17) và `make`.
make          # build
make clean    # xóa file build

## Quy trình làm việc
1. Tạo nhánh mới từ `main` cho mỗi việc.
2. Commit nhỏ, message rõ ràng.
3. Mở Pull Request, người còn lại review.
4. Merge bằng **Create a merge commit** (không squash).

### Tuần 2 (12/12 – 18/12)
- **Lê Đăng Khoa:**
  - `lcs_traceback` (dựng lại LCS, in 2 chuỗi căn hàng), `demo_lcs`
  - `lcs_length_lowmem` (chỉ giữ 2 hàng)
  - Test traceback + so sánh full/lowmem trên 1000 cặp ngẫu nhiên
  - Sửa `Makefile`: tách demo và test, `make test` chạy cả hai bộ test
  - Báo cáo `docs/week2_khoa.md`
- **Lê Hải Anh:**
  - `ed_traceback` (edit script KEEP / SUB / INS / DEL), `demo_traceback`
  - `ed_distance_lowmem` (1 hàng + biến lưu ô chéo) và bản tối ưu
  - Test tuần 2 cho ED: edge case + 1000 cặp ngẫu nhiên đối chiếu full/lowmem