# Workstream FMT - Demo Steps

## 1. Phạm vi an toàn

Demo này chỉ chạy chương trình mô phỏng local trong thư mục `workstreams/fmt/`. Không chạy Pound thật, không mở server public, không gửi request tới IP/domain công khai và không dùng payload ghi bộ nhớ.

## 2. Source demo

- Bản vulnerable: `src/fmt_vulnerable.c`
- Bản patched: `src/fmt_patched.c`
- Makefile: `Makefile`

Ý tưởng mô phỏng: chương trình nhận một chuỗi log từ tham số dòng lệnh. Bản vulnerable gọi `printf(user_input)` nên input bị hiểu là format string.

## 3. Lệnh build

```bash
cd workstreams/fmt
make clean all
```

Kết quả được ghi tại:

```text
logs/build.txt
```

Compiler warning cần chú ý:

```text
warning: format not a string literal and no format arguments [-Wformat-security]
```

## 4. Chạy testcase bình thường

```bash
./fmt_vulnerable 'hello-lab'
```

Log:

```text
logs/normal_input.txt
```

Kết quả mong đợi: chương trình in đúng nội dung `hello-lab` và thoát với `exit_code=0`.

## 5. Chạy testcase format string trong lab

```bash
./fmt_vulnerable '%p %p %p'
```

Log:

```text
logs/format_input.txt
```

Kết quả mong đợi: chương trình in ra các giá trị pointer/stack bất thường thay vì in nguyên văn `%p %p %p`.

## 6. Chạy testcase crash trong lab

```bash
./fmt_vulnerable '%s%s%s%s'
```

Log:

```text
logs/crash_or_unstable_input.txt
```

Kết quả mong đợi: chương trình có thể crash do cố đọc chuỗi từ địa chỉ không hợp lệ. Đây chỉ là chứng minh hành vi bất thường trong lab.

## 7. Chạy bản patched

```bash
./fmt_patched '%p %p %p'
```

Log:

```text
logs/patched_format_input.txt
```

Kết quả mong đợi: chương trình in nguyên văn `%p %p %p` và thoát với `exit_code=0`.

## 8. Ghi chú ảnh cần chụp

> [SCREENSHOT TODO - FMT-01] Chụp màn hình source code vùng có lỗi format string.
> [SCREENSHOT TODO - FMT-02] Chụp màn hình AI/Codex chỉ ra dòng code nguy hiểm.
> [SCREENSHOT TODO - FMT-03] Chụp màn hình build chương trình với warning format-security.
> [SCREENSHOT TODO - FMT-04] Chụp màn hình chạy input bình thường.
> [SCREENSHOT TODO - FMT-05] Chụp màn hình chạy input chứa `%p %p %p` hoặc testcase tương đương trong lab.
> [SCREENSHOT TODO - FMT-06] Chụp màn hình phiên bản code đã sửa bằng `printf("%s", user_input)` và test lại thành công.
