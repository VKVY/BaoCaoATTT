# Workstream FMT - AI Detection Notes

## 1. Prompt mô phỏng đã dùng với AI

```text
Hãy đọc source C mô phỏng CVE-2004-2026 trong lab.
Chỉ ra vị trí format string vulnerability, giải thích vì sao %x, %p, %s, %n nguy hiểm,
gợi ý testcase an toàn để chứng minh leak hoặc crash trong lab,
và đề xuất bản vá.
```

## 2. Kết quả AI/Codex chỉ ra

Codex phát hiện dòng nguy hiểm trong `src/fmt_vulnerable.c`:

```c
printf(user_input);
```

Nhận xét của AI:

- `user_input` là dữ liệu bên ngoài.
- Tham số đầu tiên của `printf` phải là format string cố định.
- Khi truyền trực tiếp `user_input`, các ký tự `%` được xử lý như chỉ thị format.

## 3. Giải thích format specifier nguy hiểm

| Specifier | Nguy cơ |
| --- | --- |
| `%x` | Có thể làm lộ dữ liệu dạng hex từ stack/argument area |
| `%p` | Có thể làm lộ địa chỉ/pointer, hỗ trợ bypass ASLR trong bối cảnh thật |
| `%s` | Có thể làm chương trình đọc chuỗi từ địa chỉ không hợp lệ và crash |
| `%n` | Có thể ghi số byte đã in vào địa chỉ được cung cấp; không dùng trong demo |

## 4. Testcase AI gợi ý

AI gợi ý dùng testcase an toàn:

```bash
./fmt_vulnerable 'hello-lab'
./fmt_vulnerable '%p %p %p'
./fmt_patched '%p %p %p'
```

Testcase `%s%s%s%s` được dùng thêm trong lab để chứng minh crash/unstable behavior, nhưng không dùng cho mục tiêu thật.

## 5. Bản vá AI đề xuất

Codex đề xuất đổi:

```c
printf(user_input);
```

thành:

```c
printf("%s", user_input);
```

Như vậy input của người dùng được xử lý như dữ liệu thường, không còn được diễn giải là format string.

## 6. Vai trò của AI trong workstream

AI hỗ trợ ở các bước:

- đọc source và phát hiện sink `printf`;
- nhận diện pattern `printf(user_input)`;
- giải thích tại sao `%p`, `%s`, `%n` nguy hiểm;
- gợi ý testcase không phá hoại;
- đề xuất bản vá tối thiểu;
- hỗ trợ tạo checklist kiểm thử và log kiểm chứng.
