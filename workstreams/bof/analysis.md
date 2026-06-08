# Workstream BOF - Analysis

## 1. CVE được phân tích

- CVE: `CVE-2019-18634`
- Nhóm lỗi: stack-based buffer overflow.
- Phần mềm/thành phần ảnh hưởng: `sudo` trước phiên bản 1.8.26, cụ thể khi tùy chọn `pwfeedback` được bật trong `sudoers`.
- Vị trí kỹ thuật được mô tả trong CVE: hàm nhập mật khẩu `getln()` trong `tgetpass.c`.
- Nguồn tham khảo chính:
  - Sudo advisory: <https://www.sudo.ws/security/advisories/pwfeedback/>
  - CVE Record: <https://cveawg.mitre.org/api/cve/CVE-2019-18634>

## 2. Mô tả ngắn

`pwfeedback` là tùy chọn hiển thị ký tự phản hồi, thường là dấu `*`, khi người dùng nhập mật khẩu. Theo mô tả CVE, khi tùy chọn này được bật, người dùng có thể gửi một chuỗi rất dài vào `stdin` của hàm nhập mật khẩu và gây tràn bộ đệm trên stack trong tiến trình `sudo` có đặc quyền.

Trong bài thực hành này, không chạy hoặc khai thác `sudo` thật. Workstream BOF dùng chương trình C mô phỏng tại `src/bof_vulnerable.c` để minh họa đúng bản chất lỗi: ghi từng ký tự phản hồi vào buffer cố định nhưng không kiểm tra giới hạn.

## 3. Nguyên nhân kỹ thuật

Trong source mô phỏng:

```c
char feedback[FEEDBACK_BUF_SIZE];
...
for (i = 0; i < strlen(input); i++) {
    feedback[i] = '*';
}
feedback[i] = '\0';
```

AI/Codex nhận diện rủi ro vì:

- `feedback` chỉ có 32 byte.
- Vòng lặp chạy theo `strlen(input)`, tức độ dài do người dùng điều khiển.
- Không có điều kiện `i < sizeof(feedback) - 1`.
- Dòng `feedback[i] = '\0'` cũng có thể ghi vượt biên nếu `input` dài bằng hoặc dài hơn buffer.

## 4. Điều kiện kích hoạt

Với CVE thật:

- `sudo` thuộc phiên bản bị ảnh hưởng.
- `pwfeedback` được bật trong cấu hình `sudoers`.
- Kẻ tấn công có thể đưa chuỗi dài vào luồng nhập mật khẩu.

Với demo lab:

- Build chương trình `bof_vulnerable_asan`.
- Chạy với input dài hơn 31 ký tự, ví dụ chuỗi 64 ký tự `A`.
- AddressSanitizer ghi nhận lỗi `stack-buffer-overflow`.

## 5. Impact

Theo mô tả CVE, lỗi xảy ra trong tiến trình `sudo` có đặc quyền, nên impact có thể nghiêm trọng. Trong thực tế, tùy điều kiện hệ thống và cơ chế bảo vệ bộ nhớ, lỗi có thể dẫn đến crash hoặc nguy cơ leo thang đặc quyền.

Trong demo lab, impact chỉ được chứng minh ở mức:

- ghi vượt biên vùng nhớ stack;
- chương trình bị AddressSanitizer dừng;
- không có payload phá hoại;
- không khai thác hệ thống thật.

## 6. Mitigation

- Cập nhật `sudo` lên phiên bản đã vá.
- Tắt `pwfeedback` nếu không cần.
- Không ghi theo độ dài input vào buffer cố định nếu không kiểm tra biên.
- Dùng kiểm tra độ dài trước khi ghi, ví dụ giới hạn `feedback_len <= sizeof(feedback) - 1`.
- Build/test bằng AddressSanitizer hoặc công cụ phân tích tĩnh trong giai đoạn phát triển.

## 7. Kết quả kiểm chứng chính

Log quan trọng:

- Build: `logs/build.txt`
- Test input bình thường: `logs/normal_input.txt`
- Test input dài gây ASAN report: `logs/crash_asan.txt`
- Test bản vá: `logs/patched_long_input.txt`

Trích kết quả ASAN:

```text
ERROR: AddressSanitizer: stack-buffer-overflow
WRITE of size 1
src/bof_vulnerable.c:24
'feedback' (line 11) <== Memory access at offset 64 overflows this variable
```

Kết luận của workstream BOF: AI hỗ trợ nhận diện đúng pattern tràn bộ đệm, gợi ý testcase input dài, và đề xuất bản vá bằng cách giới hạn số byte ghi vào buffer.
