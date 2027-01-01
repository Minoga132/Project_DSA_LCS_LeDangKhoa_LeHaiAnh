# LCS & Edit Distance: Text Diff (C++)

Project: cài đặt Longest Common Subsequence (LCS) và Levenshtein Edit Distance bằng quy hoạch động, áp dụng làm công cụ `mydiff` so sánh hai file văn bản theo từng dòng.

**Nhóm:** Lê Đăng Khoa, Lê Hải Anh

## Build và chạy

Cần `g++` (hỗ trợ C++17), `make` và `bash`. Trên Windows dùng MSYS2 hoặc Git Bash.

```bash
make          # build mydiff và các chương trình demo
make test     # build và chạy toàn bộ test
make bench    # đo thời gian và bộ nhớ, ghi ra bench/result.csv (cần khoảng 1,5 GB RAM)
make clean    # xóa các file đã build
```

## So sánh hai file với mydiff

```bash
./mydiff file1 file2 [--stats] [--lowmem]
```

Ví dụ:

```
$ ./mydiff tests/data/a1.txt tests/data/a2.txt --stats
  apple
- banana
  cherry
  date
+ fig
  elderberry
+ grape
---
giu: 4, xoa: 1, them: 2
```

- Dòng bắt đầu bằng `-` chỉ có trong file 1, bằng `+` chỉ có trong file 2, còn lại là dòng chung.
- `--stats`: in thêm số dòng giữ / xóa / thêm.
- `--lowmem`: dùng thuật toán Hirschberg, ít tốn bộ nhớ hơn, nên dùng cho file lớn.
- Mã thoát: `0` nếu hai file giống nhau, `1` nếu khác nhau, `2` nếu có lỗi (thiếu tham số, không mở được file).

## Chương trình demo

- `./main_demo`: nhập hai chuỗi, in bảng DP và Edit Distance.
- `./demo_lcs`: in bảng DP, LCS và hai chuỗi căn hàng.
- `./demo_traceback`: in các bước KEEP / SUB / INS / DEL để biến chuỗi này thành chuỗi kia.

## Độ phức tạp

Với hai chuỗi (hoặc hai file) có độ dài n và m:

- **Bản đầy đủ** (`lcs_length`, `ed_distance`, `diff_hashes`): thời gian O(n·m), bộ nhớ O(n·m).
- **Bản tiết kiệm bộ nhớ** (`lcs_length_lowmem`, `ed_distance_lowmem`): thời gian O(n·m), bộ nhớ O(min(n, m)), chỉ tính được độ dài / khoảng cách.
- **Hirschberg** (`diff_hashes_lowmem`): thời gian O(n·m), bộ nhớ O(n + m), vẫn dựng lại được kết quả diff.

## Giới hạn

- Mặc định `mydiff` dùng bản đầy đủ nên file càng lớn càng tốn RAM: hai file 10.000 dòng cần khoảng 400 MB. Với file lớn nên thêm `--lowmem`.
- `mydiff` so sánh các dòng qua mã băm djb2. Nếu hai dòng khác nhau trùng mã băm, chương trình coi là giống nhau và in cảnh báo.

## Cấu trúc thư mục

- `src/`: mã nguồn `.cpp`
- `include/`: file header `.h`
- `tests/`: chương trình test, `run_tests.sh` và dữ liệu mẫu trong `tests/data/`
- `bench/`: sinh dữ liệu và đo hiệu năng
- `evidence/`: ảnh kết quả từng tuần

## Quy trình làm việc

1. Tạo nhánh mới từ `main` cho mỗi việc.
2. Commit nhỏ, message rõ ràng.
3. Mở Pull Request, người còn lại review.
4. Merge bằng **Create a merge commit** (không squash).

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
- **Cả hai:** báo cáo tuần 1

### Tuần 2 (12/12 – 18/12)

- **Lê Đăng Khoa:**
  - `lcs_traceback` (dựng lại LCS, in 2 chuỗi căn hàng), `demo_lcs`
  - `lcs_length_lowmem` (chỉ giữ 2 hàng)
  - Test traceback + so sánh full/lowmem trên 1000 cặp ngẫu nhiên
  - Sửa `Makefile`: tách demo và test, `make test` chạy cả hai bộ test
  - Báo cáo tuần 2
- **Lê Hải Anh:**
  - `ed_traceback` (edit script KEEP / SUB / INS / DEL), `demo_traceback`
  - `ed_distance_lowmem` (1 hàng + biến lưu ô chéo) và bản tối ưu
  - Test tuần 2 cho ED: edge case + 1000 cặp ngẫu nhiên đối chiếu full/lowmem

### Tuần 3 (19/12 – 25/12)

- **Lê Đăng Khoa:**
  - `fileio` (đọc file theo dòng, băm djb2), `test_fileio`
  - Sửa `Makefile`: thêm `mydiff`, `test_fileio`, `test_diff`, `make bench`
  - `bench/gen_input`, `bench/bench` (đo thời gian và bộ nhớ, xuất CSV)
  - Đánh giá thực nghiệm (số liệu và biểu đồ), báo cáo tuần 3
- **Lê Hải Anh:**
  - `diff` (LCS trên hash của từng dòng), `test_diff`, dữ liệu mẫu `tests/data/`
  - `main_diff`: chương trình `mydiff`, tùy chọn `--stats`

### Tuần 4 (26/12 – 01/01)

- **Lê Đăng Khoa:**
  - `test_worst` (chuỗi dài không có ký tự chung, chuỗi toàn trùng, file hàng nghìn dòng giống nhau)
  - `tests/run_tests.sh`: `make test` chạy cả 5 bộ test và kiểm tra `mydiff` với các file mẫu
  - Hoàn thiện README, phân tích độ phức tạp bản cuối, báo cáo tuần 4
- **Lê Hải Anh:**
  - `hirschberg` (`diff_hashes_lowmem`): diff tiết kiệm bộ nhớ, tùy chọn `--lowmem` của `mydiff`
  - Test so sánh Hirschberg với bản đầy đủ trên 1000 cặp ngẫu nhiên