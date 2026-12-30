#!/bin/bash
# Chạy toàn bộ test: 5 chương trình test và mydiff với các file mẫu trong tests/data

cd "$(dirname "$0")/.." || exit 1
DATA=tests/data
pass=0
fail=0

# Ghi nhận kết quả một mục: tên, kết quả mong đợi, kết quả thực tế
report() {
    if [ "$2" = "$3" ]; then
        pass=$((pass + 1))
        echo "[PASS] $1"
    else
        fail=$((fail + 1))
        echo "[FAIL] $1"
        echo "  mong doi: $2"
        echo "  nhan duoc: $3"
    fi
}

# Chạy một chương trình test, in dòng tổng kết (in toàn bộ nếu có lỗi)
run_unit() {
    local out code
    out=$("./$1" 2>&1)
    code=$?
    [ $code -ne 0 ] && echo "$out"
    report "$1: $(echo "$out" | tail -n 1 | tr -d '\r')" 0 $code
}

# So sánh hai file mẫu: kiểm tra số dòng giữ / xóa / thêm và mã thoát của mydiff
check_diff() {
    local out code
    out=$(./mydiff "$DATA/$1" "$DATA/$2" --stats 2>&1)
    code=$?
    report "mydiff $1 $2" "giu: $3, xoa: $4, them: $5 (ma thoat $6)" \
           "$(echo "$out" | tail -n 1 | tr -d '\r') (ma thoat $code)"
}

# Gọi mydiff với tham số sai: phải trả về mã thoát 2
check_error() {
    local name=$1
    shift
    ./mydiff "$@" > /dev/null 2>&1
    report "mydiff $name" 2 $?
}

echo "== Chuong trinh test =="
for t in test_lcs test_ed test_fileio test_diff test_worst; do
    run_unit $t
done

echo "== mydiff voi file mau =="
check_diff a1.txt      a2.txt      4 1 2 1
check_diff same1.txt   same2.txt   3 0 0 0
check_diff empty.txt   a1.txt      0 0 5 1
check_diff a1.txt      empty.txt   0 5 0 1
check_diff nonl_a.txt  nonl_b.txt  2 1 1 1
check_diff a1_crlf.txt a1.txt      5 0 0 0
check_diff diff_a.txt  diff_b.txt  0 3 3 1
check_diff dup_a.txt   dup_b.txt   3 1 1 1
check_diff blank_a.txt blank_b.txt 4 2 0 1

echo "== mydiff voi tham so sai =="
check_error "thieu file" $DATA/a1.txt
check_error "file khong ton tai" $DATA/a1.txt khong_ton_tai.txt

echo "Ket qua: $pass pass, $fail fail"
[ $fail -eq 0 ]x