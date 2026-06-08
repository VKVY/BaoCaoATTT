# Workstream BOF - Mitigation

## 1. Khắc phục với CVE thật

Đối với `CVE-2019-18634`, hướng xử lý thực tế là:

- cập nhật `sudo` lên phiên bản không còn bị ảnh hưởng;
- kiểm tra cấu hình `sudoers`;
- tắt `pwfeedback` nếu không cần thiết;
- kiểm thử lại sau cập nhật.

Bài thực hành không thao tác trên `sudo` thật và không cố khai thác hệ thống thật.

## 2. Khắc phục trong source demo

Lỗi nằm ở việc dùng độ dài input để ghi vào buffer cố định:

```c
for (i = 0; i < strlen(input); i++) {
    feedback[i] = '*';
}
```

Bản vá trong `src/bof_patched.c` giới hạn số byte ghi:

```c
feedback_len = input_len < max_feedback ? input_len : max_feedback;

for (i = 0; i < feedback_len; i++) {
    feedback[i] = '*';
}
feedback[feedback_len] = '\0';
```

## 3. Kiểm soát phòng thủ bổ sung

| Biện pháp | Tác dụng |
| --- | --- |
| Kiểm tra biên trước khi ghi | Ngăn ghi vượt kích thước buffer |
| Dùng `sizeof(buffer) - 1` cho chuỗi C | Chừa chỗ cho ký tự kết thúc chuỗi |
| AddressSanitizer trong test | Phát hiện overflow ở giai đoạn phát triển |
| Compiler warning | Hỗ trợ phát hiện pattern nguy hiểm sớm |
| Code review có AI hỗ trợ | Tăng tốc nhận diện vùng code cần con người kiểm chứng |

## 4. Checklist sau khi vá

- [x] Bản patched build thành công.
- [x] Input ngắn vẫn xử lý bình thường.
- [x] Input dài không còn gây ASAN report.
- [x] Chương trình thông báo cắt ngắn feedback an toàn.
- [ ] Chụp ảnh minh họa `BOF-06` sau khi người dùng chạy lại demo trên máy.
