# Workstream FMT - Analysis

## 1. CVE được phân tích

- CVE: `CVE-2004-2026`
- Nhóm lỗi: format string vulnerability.
- Phần mềm/thành phần ảnh hưởng: Pound 1.5 và các phiên bản trước đó.
- Vị trí kỹ thuật được mô tả trong CVE: hàm `logmsg` trong file `svc.c`.
- Mô tả CVE: lỗi format string trong thông điệp syslog có thể cho phép attacker từ xa thực thi mã tùy ý.
- Nguồn tham khảo chính:
  - CVE Record: <https://cveawg.mitre.org/api/cve/CVE-2004-2026>

## 2. Mô tả ngắn

Format string vulnerability xảy ra khi dữ liệu người dùng được truyền trực tiếp vào tham số format của hàm như `printf`, `fprintf`, `syslog` hoặc hàm logging tương tự. Nếu input chứa `%p`, `%x`, `%s`, `%n`, chương trình có thể đọc stack, crash hoặc trong điều kiện nghiêm trọng hơn có thể ghi bộ nhớ.

Trong bài thực hành này, không dùng Pound thật và không mở dịch vụ mạng. Workstream FMT dùng chương trình C mô phỏng tại `src/fmt_vulnerable.c`:

```c
printf(user_input);
```

## 3. Nguyên nhân kỹ thuật

Trong source vulnerable:

```c
printf("Log entry: ");
printf(user_input);
printf("\n");
```

AI/Codex nhận diện đây là lỗi vì:

- `user_input` do người dùng điều khiển.
- `printf` hiểu chuỗi đầu tiên là format string.
- Nếu input chứa `%p`, chương trình có thể in giá trị pointer từ stack/argument area.
- Nếu input chứa `%s`, chương trình có thể cố đọc địa chỉ không hợp lệ và crash.
- Nếu input chứa `%n`, trong một số tình huống có thể dẫn đến ghi bộ nhớ, nên không dùng testcase này trong demo.

## 4. Điều kiện kích hoạt

Với CVE thật:

- Pound thuộc phiên bản 1.5 hoặc cũ hơn.
- Dữ liệu do attacker kiểm soát đi vào hàm log có lỗi format string.
- Thông điệp log được xử lý bởi hàm format không an toàn.

Với demo lab:

- Build chương trình `fmt_vulnerable`.
- Chạy input bình thường để xác nhận baseline.
- Chạy input chứa `%p %p %p` để thấy hành vi bất thường.
- Chạy input `%s%s%s%s` trong lab để ghi nhận khả năng crash, không dùng payload phá hoại.

## 5. Impact

Trong CVE thật, impact có thể nghiêm trọng vì lỗi nằm ở thành phần xử lý request/log của phần mềm mạng. CVE record mô tả khả năng thực thi mã tùy ý qua format string specifier trong syslog message.

Trong demo lab, impact chỉ được chứng minh ở mức an toàn:

- input `%p %p %p` làm chương trình in giá trị pointer/stack bất thường;
- input `%s%s%s%s` có thể gây segmentation fault;
- không dùng `%n` để ghi bộ nhớ;
- không khai thác dịch vụ thật.

## 6. Mitigation

- Không truyền dữ liệu người dùng làm format string.
- Dùng format cố định:

```c
printf("%s", user_input);
```

- Với logging API như `syslog`, dùng:

```c
syslog(LOG_INFO, "%s", user_message);
```

- Bật compiler warning như `-Wall -Wformat -Wformat-security`.
- Review các sink nhạy cảm: `printf`, `fprintf`, `sprintf`, `snprintf`, `syslog`, wrapper logging nội bộ.

## 7. Kết quả kiểm chứng chính

Log quan trọng:

- Build và compiler warning: `logs/build.txt`
- Test input bình thường: `logs/normal_input.txt`
- Test input format `%p %p %p`: `logs/format_input.txt`
- Test input có thể crash: `logs/crash_or_unstable_input.txt`
- Test bản vá: `logs/patched_format_input.txt`

Trích warning:

```text
warning: format not a string literal and no format arguments [-Wformat-security]
printf(user_input);
```

Trích testcase `%p`:

```text
Log entry: 0x2 (nil) (nil)
```

Kết luận của workstream FMT: AI hỗ trợ nhận diện đúng pattern `printf(user_input)`, giải thích ý nghĩa của format specifier, gợi ý testcase an toàn trong lab và đề xuất bản vá bằng format string cố định.
