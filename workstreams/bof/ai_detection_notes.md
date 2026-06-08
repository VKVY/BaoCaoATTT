# Workstream BOF - AI Detection Notes

## 1. Prompt mô phỏng đã dùng với AI

```text
Hãy đọc source C mô phỏng CVE-2019-18634 trong lab.
Chỉ ra vùng code có nguy cơ buffer overflow, giải thích điều kiện gây lỗi,
gợi ý testcase an toàn để kiểm chứng bằng AddressSanitizer,
và đề xuất bản vá không làm thay đổi mục tiêu demo.
```

## 2. Kết quả AI/Codex chỉ ra

Codex phát hiện vùng rủi ro trong `src/bof_vulnerable.c`:

```c
for (i = 0; i < strlen(input); i++) {
    feedback[i] = '*';
}
feedback[i] = '\0';
```

Nhận xét của AI:

- `input` do người dùng kiểm soát nên `strlen(input)` không đáng tin để quyết định số byte ghi.
- `feedback` là buffer cố định 32 byte.
- Nếu input dài hơn 31 ký tự, vòng lặp ghi vượt ra ngoài buffer.
- Ký tự kết thúc chuỗi `'\0'` cũng có thể bị ghi vượt biên.

## 3. Testcase AI gợi ý

AI gợi ý dùng hai nhóm testcase:

| Nhóm testcase | Input | Mục đích |
| --- | --- | --- |
| Bình thường | `shortpass` | Xác nhận chương trình vẫn hoạt động khi input ngắn |
| Bất thường trong lab | 64 ký tự `A` | Kích hoạt ghi vượt biên và để ASAN ghi nhận lỗi |

Lệnh đã chạy:

```bash
./bof_vulnerable shortpass
./bof_vulnerable_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
./bof_patched_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
```

## 4. Bản vá AI đề xuất

Codex đề xuất tính số ký tự feedback tối đa trước khi ghi:

```c
size_t max_feedback = FEEDBACK_BUF_SIZE - 1;
size_t feedback_len = input_len < max_feedback ? input_len : max_feedback;

for (i = 0; i < feedback_len; i++) {
    feedback[i] = '*';
}
feedback[feedback_len] = '\0';
```

## 5. Vai trò của AI trong workstream

AI không thay thế kiểm chứng thực nghiệm. Trong workstream này, AI đóng vai trò:

- đọc nhanh source C;
- nhận diện pattern ghi vào buffer cố định theo độ dài input;
- giải thích điều kiện overflow;
- gợi ý input kiểm thử tối thiểu;
- đề xuất bản vá giới hạn số byte ghi;
- hỗ trợ tạo checklist kiểm chứng bằng ASAN.
