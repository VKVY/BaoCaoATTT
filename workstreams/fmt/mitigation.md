# Workstream FMT - Mitigation

## 1. Khắc phục với CVE thật

Đối với `CVE-2004-2026`, hướng xử lý thực tế là:

- cập nhật Pound lên phiên bản đã vá;
- kiểm tra các hàm logging nhận dữ liệu từ request;
- không truyền dữ liệu người dùng vào format string của `syslog` hoặc wrapper log;
- kiểm thử lại bằng compiler warning và review source.

Bài thực hành không chạy Pound thật và không mô phỏng dịch vụ public.

## 2. Khắc phục trong source demo

Lỗi vulnerable:

```c
printf(user_input);
```

Bản vá:

```c
printf("%s", user_input);
```

Ý nghĩa: `"%s"` là format string cố định do lập trình viên kiểm soát, còn `user_input` chỉ là dữ liệu để in.

## 3. Kiểm soát phòng thủ bổ sung

| Biện pháp | Tác dụng |
| --- | --- |
| `-Wformat -Wformat-security` | Cảnh báo khi format string không phải literal |
| Format string cố định | Ngăn input chứa `%` bị diễn giải |
| Review sink logging | Tìm lỗi trong `printf`, `fprintf`, `syslog`, wrapper nội bộ |
| Testcase `%p` an toàn | Kiểm tra chương trình có in nguyên văn input không |
| AI-assisted code review | Giúp rà nhanh pattern nguy hiểm, sau đó con người xác nhận |

## 4. Checklist sau khi vá

- [x] Bản vulnerable sinh warning `-Wformat-security`.
- [x] Input bình thường chạy được.
- [x] Input `%p %p %p` cho thấy hành vi bất thường ở bản vulnerable.
- [x] Bản patched in nguyên văn `%p %p %p`.
- [ ] Chụp ảnh minh họa `FMT-06` sau khi người dùng chạy lại demo trên máy.
