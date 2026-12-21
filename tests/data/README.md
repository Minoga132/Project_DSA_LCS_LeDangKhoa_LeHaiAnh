# Dữ liệu test cho `mydiff`

Mỗi cặp file dùng để kiểm tra một tình huống. Cột "Kỳ vọng" là số dòng giữ / xóa / thêm.

| Cặp file (file1, file2) | Tình huống | Kỳ vọng (giữ / xóa / thêm) |
| --- | --- | --- |
| `a1.txt`, `a2.txt` | Trường hợp thường: xóa 1 dòng, thêm 2 dòng | 4 / 1 / 2 |
| `same1.txt`, `same2.txt` | Hai file giống hệt | 3 / 0 / 0 |
| `empty.txt`, `a1.txt` | File 1 rỗng (0 byte) | 0 / 0 / 5 |
| `a1.txt`, `empty.txt` | File 2 rỗng | 0 / 5 / 0 |
| `nonl_a.txt`, `nonl_b.txt` | Dòng cuối không có ký tự xuống dòng | 2 / 1 / 1 |
| `a1_crlf.txt`, `a1.txt` | Cùng nội dung, một file kết thúc dòng bằng CRLF | 5 / 0 / 0 |
| `diff_a.txt`, `diff_b.txt` | Hoàn toàn khác nhau | 0 / 3 / 3 |
| `dup_a.txt`, `dup_b.txt` | Có dòng lặp lại | 3 / 1 / 1 |
| `blank_a.txt`, `blank_b.txt` | Có dòng trống | 4 / 2 / 0 |
