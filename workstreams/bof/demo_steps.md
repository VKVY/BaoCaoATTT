# Workstream BOF - Demo Steps

## 1. Phạm vi an toàn

Demo này chỉ chạy chương trình mô phỏng local trong thư mục `workstreams/bof/`. Không chạy trên `sudo` thật, không tấn công máy thật, không scan IP/domain công khai và không dùng payload khai thác.

## 2. Source demo

- Bản vulnerable: `src/bof_vulnerable.c`
- Bản patched: `src/bof_patched.c`
- Makefile: `Makefile`

Ý tưởng mô phỏng: chương trình tạo feedback bằng dấu `*` cho input người dùng. Bản vulnerable ghi theo độ dài input vào buffer `feedback[32]` mà không kiểm tra biên.

## 3. Lệnh build

```bash
cd workstreams/bof
make clean all
```

Kết quả được ghi tại:

```text
logs/build.txt
```

## 4. Chạy testcase bình thường

```bash
./bof_vulnerable shortpass
```

Log:

```text
logs/normal_input.txt
```

Kết quả mong đợi: chương trình in feedback bình thường và thoát với `exit_code=0`.

## 5. Chạy testcase gây lỗi trong lab

```bash
./bof_vulnerable_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
```

Log:

```text
logs/crash_asan.txt
```

Kết quả mong đợi: AddressSanitizer báo `stack-buffer-overflow` tại vùng ghi vào `feedback`.

## 6. Chạy bản patched

```bash
./bof_patched_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
```

Log:

```text
logs/patched_long_input.txt
```

Kết quả mong đợi: chương trình không crash, in thông báo đã cắt ngắn feedback an toàn và thoát với `exit_code=0`.
