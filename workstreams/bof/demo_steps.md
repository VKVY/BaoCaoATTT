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

## 7. Ghi chú ảnh cần chụp

> [SCREENSHOT TODO - BOF-01] Chụp màn hình source code vùng có lỗi buffer overflow.
> [SCREENSHOT TODO - BOF-02] Chụp màn hình AI/Codex chỉ ra dòng code nguy hiểm.
> [SCREENSHOT TODO - BOF-03] Chụp màn hình build chương trình thành công.
> [SCREENSHOT TODO - BOF-04] Chụp màn hình chạy input bình thường.
> [SCREENSHOT TODO - BOF-05] Chụp màn hình chạy input gây crash/ASAN report.
> [SCREENSHOT TODO - BOF-06] Chụp màn hình phiên bản code đã sửa và test lại thành công.
