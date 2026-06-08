# Báo cáo thực hành AI-assisted Vulnerability Detection

Thư mục này chứa báo cáo Markdown và artifact thực nghiệm cho chủ đề: **Ứng dụng AI trong việc phát hiện lỗ hổng phần mềm**.

## Cách đọc báo cáo

- File chính: `report.md`
- Phân tích riêng BOF: `workstreams/bof/analysis.md`
- Phân tích riêng FMT: `workstreams/fmt/analysis.md`
- Ghi chú AI: `workstreams/*/ai_detection_notes.md`
- Log thực nghiệm: `workstreams/*/logs/*.txt`

## Cảnh báo phạm vi an toàn

Chỉ chạy demo trong lab/local/VM/Docker. Không dùng source hoặc lệnh trong báo cáo để scan, tấn công, khai thác IP/domain công khai hoặc hệ thống thật. PoC trong repo chỉ là chương trình mô phỏng tối thiểu để chứng minh bản chất lỗi.

## Cách chạy lại demo BOF

```bash
cd workstreams/bof
make clean all
./bof_vulnerable shortpass
./bof_vulnerable_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
./bof_patched_asan AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
```

Log đã tạo sẵn:

- `workstreams/bof/logs/build.txt`
- `workstreams/bof/logs/normal_input.txt`
- `workstreams/bof/logs/crash_asan.txt`
- `workstreams/bof/logs/patched_long_input.txt`

## Cách chạy lại demo FMT

```bash
cd workstreams/fmt
make clean all
./fmt_vulnerable 'hello-lab'
./fmt_vulnerable '%p %p %p'
./fmt_vulnerable '%s%s%s%s'
./fmt_patched '%p %p %p'
```

Log đã tạo sẵn:

- `workstreams/fmt/logs/build.txt`
- `workstreams/fmt/logs/normal_input.txt`
- `workstreams/fmt/logs/format_input.txt`
- `workstreams/fmt/logs/crash_or_unstable_input.txt`
- `workstreams/fmt/logs/patched_format_input.txt`

## File quan trọng

| File/thư mục | Vai trò |
| --- | --- |
| `report.md` | Báo cáo chính bằng tiếng Việt |
| `workstreams/bof/src/` | Source demo buffer overflow |
| `workstreams/fmt/src/` | Source demo format string |
| `workstreams/bof/logs/` | Log build/test BOF |
| `workstreams/fmt/logs/` | Log build/test FMT |

## Ghi chú cần tự bổ sung

Thông tin CVE trong báo cáo đã được tóm tắt từ advisory/CVE record công khai. Nếu giảng viên yêu cầu chi tiết hơn như CVSS, danh sách phiên bản theo từng distro hoặc patch diff upstream, cần bổ sung từ nguồn chính thức tương ứng.
