# Báo cáo thực hành: Ứng dụng AI trong phát hiện lỗ hổng phần mềm

## 1. Mục tiêu bài thực hành

Mục tiêu của bài thực hành là tìm hiểu cách ứng dụng AI, cụ thể là Codex, vào quy trình phát hiện và phân tích lỗ hổng phần mềm. Báo cáo tập trung vào hai nhóm lỗi phổ biến trong chương trình C:

- Buffer Overflow: `CVE-2019-18634`
- Format String Vulnerability: `CVE-2004-2026`

Bài thực hành không nhằm hướng dẫn tấn công hệ thống thật. Các bước khai thác thử nghiệm chỉ dùng chương trình mô phỏng tối thiểu chạy local trong lab để chứng minh bản chất lỗi.

## 2. Phạm vi và môi trường thực hiện

Phạm vi thực hiện:

- Chỉ chạy trong môi trường local/lab.
- Không scan, tấn công hoặc khai thác IP/domain công khai.
- Không chạy PoC trên `sudo` thật hoặc Pound thật.
- Không dùng reverse shell, persistence, malware, worm hoặc payload phá hoại.
- PoC chỉ ở mức tối thiểu để chứng minh lỗi trong chương trình mô phỏng.

Môi trường thực hiện:

| Thành phần | Mô tả |
| --- | --- |
| Hệ điều hành lab | Linux/WSL local |
| Compiler | GCC |
| Kiểm chứng BOF | AddressSanitizer với `-fsanitize=address` |
| Kiểm chứng FMT | GCC warning `-Wall -Wextra -Wformat -Wformat-security` |
| Thư mục BOF | `workstreams/bof/` |
| Thư mục FMT | `workstreams/fmt/` |

## 3. Phương pháp thực hiện

Quy trình được chia thành hai workstream như hai nhánh phân tích độc lập:

- Subagent 1 - BOF CVE Analyst: phân tích `CVE-2019-18634`.
- Subagent 2 - FMT CVE Analyst: phân tích `CVE-2004-2026`.

Trong thực tế báo cáo này, Codex đóng vai trò điều phối viên chính, tạo source demo local, chạy kiểm chứng, ghi log và tổng hợp kết quả.

### 3.1. Vai trò của AI trong bài thực hành

AI được dùng ở các bước sau:

1. Đọc hiểu source code C mô phỏng.
2. Nhận diện pattern nguy hiểm như ghi vượt buffer và `printf(user_input)`.
3. Giải thích nguyên nhân kỹ thuật của lỗ hổng.
4. Gợi ý testcase bình thường và testcase bất thường nhưng an toàn trong lab.
5. Hỗ trợ tạo PoC tối thiểu chạy local.
6. Gợi ý cách vá lỗi.
7. So sánh code vulnerable và code patched.
8. Tạo checklist kiểm thử.

Điểm quan trọng là AI chỉ hỗ trợ phân tích. Kết luận cuối cùng vẫn cần được kiểm chứng bằng build, log thực nghiệm và công cụ như ASAN hoặc compiler warning.

### 3.2. Quy trình AI-assisted vulnerability detection

Quy trình thực hiện trong bài:

| Bước | Hoạt động | Vai trò của AI |
| --- | --- | --- |
| 1 | Thu thập thông tin CVE | Tóm tắt loại lỗi, điều kiện kích hoạt, impact |
| 2 | Tạo source mô phỏng | Gợi ý chương trình tối thiểu cùng bản chất lỗi |
| 3 | Đọc source | Chỉ ra dòng code nguy hiểm |
| 4 | Phân tích nguyên nhân | Giải thích vì sao lỗi xảy ra |
| 5 | Gợi ý testcase | Đề xuất input bình thường và input kích hoạt lỗi trong lab |
| 6 | Kiểm chứng | Dùng build log, ASAN report, compiler warning |
| 7 | Vá lỗi | Đề xuất code patched |
| 8 | Đánh giá | So sánh trước/sau vá và rút kinh nghiệm |

## 4. Demo 1: Phát hiện và phân tích Buffer Overflow CVE

### 4.1. Thông tin tổng quan về CVE

| Nội dung | Giá trị |
| --- | --- |
| CVE | `CVE-2019-18634` |
| Loại lỗi | Stack-based buffer overflow |
| Phần mềm ảnh hưởng | `sudo` trước 1.8.26 |
| Thành phần liên quan | `pwfeedback`, `getln()` trong `tgetpass.c` |
| Điều kiện kích hoạt | `pwfeedback` được bật và người dùng đưa chuỗi dài vào luồng nhập mật khẩu |
| Impact | Crash hoặc nguy cơ leo thang đặc quyền tùy điều kiện hệ thống |
| Mitigation | Cập nhật `sudo`, tắt `pwfeedback` nếu không cần, kiểm tra biên khi ghi buffer |

Theo mô tả CVE, lỗi xảy ra khi tùy chọn `pwfeedback` được bật. Đây không phải cấu hình mặc định của upstream `sudo`, nhưng một số bản phân phối từng bật tùy chọn này.

### 4.2. Môi trường demo

Demo không dùng `sudo` thật. Source mô phỏng nằm tại:

- `workstreams/bof/src/bof_vulnerable.c`
- `workstreams/bof/src/bof_patched.c`

Bản vulnerable mô phỏng logic hiển thị dấu `*` theo độ dài input:

```c
for (i = 0; i < strlen(input); i++) {
    feedback[i] = '*';
}
feedback[i] = '\0';
```

Vấn đề là `feedback` chỉ có 32 byte nhưng vòng lặp chạy theo độ dài input do người dùng kiểm soát.

### 4.3. Cách AI hỗ trợ phát hiện lỗ hổng

Codex đọc source và phát hiện đoạn code có rủi ro:

- `feedback` là buffer cố định.
- `strlen(input)` không có giới hạn.
- `feedback[i] = '*'` có thể ghi vượt biên.
- Dòng thêm `'\0'` cũng có thể vượt biên nếu input quá dài.

AI gợi ý rằng testcase nên gồm:

- input ngắn để xác nhận chương trình chạy bình thường;
- input dài 64 ký tự để kích hoạt lỗi trong AddressSanitizer;
- chạy lại bản patched để chứng minh lỗi đã được xử lý.

### 4.4. Phân tích nguyên nhân kỹ thuật

Nguyên nhân chính là thiếu kiểm tra biên khi ghi vào stack buffer. Với `FEEDBACK_BUF_SIZE = 32`, chương trình chỉ được ghi tối đa 31 ký tự feedback và 1 byte `'\0'`. Tuy nhiên bản vulnerable ghi số lượng ký tự bằng đúng độ dài input.

Nếu input có 64 ký tự:

- vòng lặp ghi `feedback[0]` đến `feedback[63]`;
- vùng hợp lệ chỉ là `feedback[0]` đến `feedback[31]`;
- từ `feedback[32]` trở đi là ghi vượt biên;
- ASAN phát hiện `stack-buffer-overflow`.

### 4.5. Kiểm chứng lỗ hổng trong môi trường lab

Lệnh build:

```bash
cd workstreams/bof
make clean all
```

Lệnh chạy input bình thường:

```bash
./bof_vulnerable shortpass
```

Lệnh chạy input dài với ASAN:

```bash
./bof_vulnerable_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
```

Log chính:

- `workstreams/bof/logs/build.txt`
- `workstreams/bof/logs/normal_input.txt`
- `workstreams/bof/logs/crash_asan.txt`

Trích log ASAN:

```text
ERROR: AddressSanitizer: stack-buffer-overflow
WRITE of size 1
src/bof_vulnerable.c:24
'feedback' (line 11) <== Memory access at offset 64 overflows this variable
```

### 4.6. Kết quả khai thác thử nghiệm

Kết quả thử nghiệm chỉ chứng minh chương trình ghi vượt stack buffer trong lab. Báo cáo không thực hiện điều khiển luồng thực thi, không tạo shell, không đọc file nhạy cảm và không áp dụng vào `sudo` thật.

Kết quả:

| Testcase | Kết quả |
| --- | --- |
| `shortpass` | Chạy bình thường |
| 64 ký tự `A` với ASAN | ASAN báo `stack-buffer-overflow` |
| 64 ký tự `A` trên bản patched | Không crash, feedback được cắt ngắn an toàn |

### 4.7. Đề xuất khắc phục

AI đề xuất giới hạn số byte ghi vào buffer:

```c
size_t max_feedback = FEEDBACK_BUF_SIZE - 1;
size_t feedback_len = input_len < max_feedback ? input_len : max_feedback;

for (i = 0; i < feedback_len; i++) {
    feedback[i] = '*';
}
feedback[feedback_len] = '\0';
```

Bản patched nằm tại `workstreams/bof/src/bof_patched.c`. Khi chạy input dài, chương trình không crash và in thông báo:

```text
Input too long for full feedback; output was safely truncated.
exit_code=0
```

## 5. Demo 2: Phát hiện và phân tích Format String CVE

### 5.1. Thông tin tổng quan về CVE

| Nội dung | Giá trị |
| --- | --- |
| CVE | `CVE-2004-2026` |
| Loại lỗi | Format string vulnerability |
| Phần mềm ảnh hưởng | Pound 1.5 và trước đó |
| Thành phần liên quan | `logmsg` trong `svc.c` |
| Điều kiện kích hoạt | Dữ liệu attacker kiểm soát được đưa vào thông điệp syslog/log format |
| Impact | Có thể rò rỉ dữ liệu, crash hoặc trong điều kiện thật có thể thực thi mã |
| Mitigation | Không dùng input làm format string, cập nhật phần mềm, bật warning format |

### 5.2. Môi trường demo

Demo không dùng Pound thật. Source mô phỏng nằm tại:

- `workstreams/fmt/src/fmt_vulnerable.c`
- `workstreams/fmt/src/fmt_patched.c`

Bản vulnerable:

```c
printf("Log entry: ");
printf(user_input);
printf("\n");
```

Đây là pattern nguy hiểm vì `user_input` bị `printf` diễn giải như format string.

### 5.3. Cách AI hỗ trợ phát hiện lỗ hổng

Codex phát hiện dòng nguy hiểm:

```c
printf(user_input);
```

AI giải thích rằng:

- `%p` có thể in pointer hoặc giá trị vùng argument;
- `%x` có thể làm lộ dữ liệu dạng hex;
- `%s` có thể khiến chương trình đọc chuỗi từ địa chỉ không hợp lệ và crash;
- `%n` có thể ghi bộ nhớ trong một số điều kiện, nên không dùng trong demo.

AI gợi ý testcase an toàn nhất để minh họa là `%p %p %p`, vì nó cho thấy chương trình xử lý input như format string mà không cần payload ghi bộ nhớ.

### 5.4. Phân tích nguyên nhân kỹ thuật

Trong C, tham số đầu tiên của `printf` là format string. Khi lập trình viên viết:

```c
printf(user_input);
```

chương trình không in nguyên văn input. Thay vào đó, mọi ký tự `%` trong input được xử lý như chỉ thị format. Nếu không có tham số tương ứng, `printf` vẫn cố lấy dữ liệu từ vùng argument/stack theo quy ước gọi hàm, gây leak hoặc crash.

Bản vá đúng là:

```c
printf("%s", user_input);
```

Lúc này format string là literal do lập trình viên kiểm soát, còn input chỉ là dữ liệu.

### 5.5. Kiểm chứng lỗ hổng trong môi trường lab

Lệnh build:

```bash
cd workstreams/fmt
make clean all
```

Compiler sinh warning:

```text
warning: format not a string literal and no format arguments [-Wformat-security]
printf(user_input);
```

Lệnh input bình thường:

```bash
./fmt_vulnerable 'hello-lab'
```

Lệnh input format:

```bash
./fmt_vulnerable '%p %p %p'
```

Lệnh kiểm tra bản vá:

```bash
./fmt_patched '%p %p %p'
```

Log chính:

- `workstreams/fmt/logs/build.txt`
- `workstreams/fmt/logs/normal_input.txt`
- `workstreams/fmt/logs/format_input.txt`
- `workstreams/fmt/logs/patched_format_input.txt`

### 5.6. Kết quả khai thác thử nghiệm

Kết quả thử nghiệm:

| Testcase | Bản vulnerable | Bản patched |
| --- | --- | --- |
| `hello-lab` | In bình thường | In bình thường |
| `%p %p %p` | In giá trị như `0x2 (nil) (nil)` | In nguyên văn `%p %p %p` |
| `%s%s%s%s` | Có thể segmentation fault trong lab | Không cần dùng ở bản patched |

Trích log:

```text
Log entry: 0x2 (nil) (nil)
```

Kết quả này chứng minh input đã bị diễn giải như format string. Đây là hành vi bất thường cần sửa, dù demo không dùng `%n` hoặc kỹ thuật ghi bộ nhớ.

### 5.7. Đề xuất khắc phục

AI đề xuất thay:

```c
printf(user_input);
```

bằng:

```c
printf("%s", user_input);
```

Ngoài ra cần bật warning khi build:

```bash
-Wall -Wextra -Wformat -Wformat-security
```

Với hàm log như `syslog`, nguyên tắc tương tự:

```c
syslog(LOG_INFO, "%s", user_message);
```

## 6. So sánh giữa phát hiện thủ công và phát hiện có AI hỗ trợ

| Tiêu chí | Phát hiện thủ công | Có AI hỗ trợ |
| --- | --- | --- |
| Tốc độ đọc source | Phụ thuộc kinh nghiệm người đọc | AI rà nhanh pattern nguy hiểm |
| Giải thích nguyên nhân | Có thể mất thời gian tổng hợp | AI giải thích theo từng dòng code |
| Gợi ý testcase | Người làm phải tự nghĩ | AI gợi ý input bình thường và input bất thường |
| Kiểm chứng | Vẫn phải chạy tool thủ công | AI gợi ý tool như ASAN, compiler warning |
| Bản vá | Người làm tự sửa | AI đề xuất bản vá tối thiểu |
| Rủi ro sai sót | Có thể bỏ sót pattern | AI cũng có thể nhầm, cần kiểm chứng |

Nhận xét: AI giúp tăng tốc bước đọc hiểu và lập kế hoạch kiểm thử, nhưng không thay thế được kiểm chứng thực nghiệm.

## 7. Đánh giá ưu điểm và hạn chế của AI

Ưu điểm:

- AI đọc source nhanh và chỉ ra pattern quen thuộc như buffer overflow hoặc format string.
- AI giải thích lỗi theo cách dễ hiểu, phù hợp khi viết báo cáo thực hành.
- AI gợi ý testcase có kiểm soát, giúp tránh viết payload vượt phạm vi lab.
- AI hỗ trợ so sánh code vulnerable và patched.
- AI tạo checklist kiểm thử và checklist ảnh minh họa khá nhanh.

Hạn chế:

- AI có thể nhầm lẫn nếu thiếu context source code hoặc thông tin CVE.
- AI có thể suy luận quá mức nếu không có log kiểm chứng.
- AI không thay thế hoàn toàn chuyên gia bảo mật.
- Kết quả phụ thuộc vào prompt, môi trường build và dữ liệu đầu vào.
- Với CVE thật, cần đối chiếu advisory chính thức và bản vá upstream, không chỉ dựa vào câu trả lời của AI.

## 8. Kết luận

Bài thực hành cho thấy AI có thể hỗ trợ hiệu quả trong quy trình phát hiện lỗ hổng phần mềm, đặc biệt ở các bước đọc source, nhận diện pattern nguy hiểm, giải thích nguyên nhân, gợi ý testcase và đề xuất bản vá.

Với `CVE-2019-18634`, demo local chứng minh lỗi cùng bản chất buffer overflow: ghi theo độ dài input vào buffer cố định. AddressSanitizer phát hiện `stack-buffer-overflow` và bản patched xử lý bằng cách giới hạn số byte ghi.

Với `CVE-2004-2026`, demo local chứng minh lỗi cùng bản chất format string: truyền input vào `printf` như format string. Compiler warning chỉ ra vấn đề, testcase `%p %p %p` cho thấy hành vi bất thường, và bản patched dùng `printf("%s", user_input)`.

Từ kết quả trên, có thể kết luận rằng AI là công cụ hỗ trợ tốt trong học tập và kiểm thử bảo mật phần mềm, nhưng luôn cần giới hạn phạm vi lab và kiểm chứng bằng công cụ thực nghiệm.

## 9. Phụ lục

### 9.1. Lệnh đã sử dụng

BOF:

```bash
cd workstreams/bof
make clean all
./bof_vulnerable shortpass
./bof_vulnerable_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
./bof_patched_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
```

FMT:

```bash
cd workstreams/fmt
make clean all
./fmt_vulnerable 'hello-lab'
./fmt_vulnerable '%p %p %p'
./fmt_vulnerable '%s%s%s%s'
./fmt_patched '%p %p %p'
```

### 9.2. Log thực nghiệm

BOF:

| File log | Nội dung |
| --- | --- |
| `workstreams/bof/logs/build.txt` | Build vulnerable/patched và ASAN binary |
| `workstreams/bof/logs/normal_input.txt` | Chạy input bình thường |
| `workstreams/bof/logs/crash_asan.txt` | ASAN report cho stack-buffer-overflow |
| `workstreams/bof/logs/patched_long_input.txt` | Bản patched xử lý input dài không crash |

FMT:

| File log | Nội dung |
| --- | --- |
| `workstreams/fmt/logs/build.txt` | Build và warning `-Wformat-security` |
| `workstreams/fmt/logs/normal_input.txt` | Chạy input bình thường |
| `workstreams/fmt/logs/format_input.txt` | Chạy input `%p %p %p` |
| `workstreams/fmt/logs/crash_or_unstable_input.txt` | Chạy input `%s%s%s%s` trong lab |
| `workstreams/fmt/logs/patched_format_input.txt` | Bản patched in nguyên văn format specifier |

## Tài liệu tham khảo

- Sudo Security Advisory - Buffer overflow when pwfeedback is set in sudoers: <https://www.sudo.ws/security/advisories/pwfeedback/>
- CVE Record `CVE-2019-18634`: <https://cveawg.mitre.org/api/cve/CVE-2019-18634>
- CVE Record `CVE-2004-2026`: <https://cveawg.mitre.org/api/cve/CVE-2004-2026>
