# Thuật ngữ

| Thuật ngữ      | Nghĩa                                       | Nguồn    |
| -------------- | ------------------------------------------- | -------- |
| a0–a7          | Tham số hàm; a0 = giá trị trả về            | DDCA 6.3 |
| and            | Xoá bit (khuôn 0 = xoá, 1 = giữ)            | DDCA 6.3 |
| beq / bne      | Nhảy nếu bằng / khác                        | DDCA 6.3 |
| blt / bge      | Nhảy nếu < / ≥ (có dấu); bản `u` không dấu  | DDCA 6.3 |
| Bù 2           | Biểu diễn số âm, bit đầu = 1 là âm          | DDCA 1.4 |
| Callee-save    | Hàm được gọi phải trả lại s0–s11, ra như cũ | DDCA 6.3 |
| Caller-save    | Người gọi tự cất t, a nếu còn cần sau gọi   | DDCA 6.3 |
| Cắt đoạn bit   | `srli` về cuối → `andi` khuôn               | DDCA 6.3 |
| Con trỏ        | Tên khác của địa chỉ bộ nhớ                 | DDCA 6.3 |
| Control unit   | Bộ giải mã: op/funct → tín hiệu điều khiển  | DDCA 7.3 |
| CPI            | Số chu kỳ trung bình mỗi lệnh               | DDCA 7.2 |
| Datapath       | Đường dữ liệu: regfile, ALU, bộ nhớ, mux    | DDCA 7.1 |
| Đệ quy         | Hàm tự gọi chính nó (Ascon không dùng)      | DDCA 6.3 |
| Địa chỉ byte   | word i ở địa chỉ 4·i                        | DDCA 6.2 |
| Đường găng     | Đường tín hiệu chậm nhất giữa 2 thanh ghi   | DDCA 7.3 |
| Fmax           | 1 / độ trễ đường găng                       | DDCA 7.3 |
| If             | Nhảy QUA thân bằng điều kiện ngược          | DDCA 6.3 |
| jal / ret      | Gọi hàm (ra = PC+4, nhảy) / về theo ra      | DDCA 6.3 |
| Leaf / nonleaf | Không gọi / có gọi hàm khác (phải cất ra)   | DDCA 6.3 |
| LIFO           | Vào sau ra trước (chồng đĩa)                | DDCA 6.3 |
| lui + addi     | Hằng 32 bit; bit 11 = 1 → phần cao +1       | DDCA 6.3 |
| lw             | Bộ nhớ → thanh ghi, kiểu I                  | DDCA 6.2 |
| Mảng a[i]      | Địa chỉ = gốc + i·4 (`slli i, 2`)           | DDCA 6.3 |
| Mở rộng dấu    | Chép bit dấu lên các bit cao                | DDCA 6.3 |
| mul / mulh     | 32 bit thấp / cao của tích 64 bit           | DDCA 6.3 |
| Nhãn (label)   | Tên đánh dấu chỗ để nhảy tới                | DDCA 6.3 |
| NOT            | `xori rd, rs, -1`                           | DDCA 6.3 |
| Offset         | 12 bit có dấu, −2048 … 2047                 | DDCA 6.2 |
| or             | Bật bit / ghép bit                          | DDCA 6.3 |
| PC             | Địa chỉ lệnh đang chạy, +4 mỗi lệnh         | DDCA 6.3 |
| ra             | Địa chỉ quay về sau khi gọi hàm             | DDCA 6.3 |
| s0–s11         | Thanh ghi phải giữ nguyên qua lời gọi       | DDCA 6.3 |
| sll            | Dịch trái = ×2ᴺ                             | DDCA 6.3 |
| sp / stack     | Đỉnh stack; stack mọc xuống (sp giảm)       | DDCA 6.3 |
| sra            | Dịch phải, lấp bit dấu (số có dấu)          | DDCA 6.3 |
| srl            | Dịch phải, lấp 0 (số không dấu)             | DDCA 6.3 |
| sw             | Thanh ghi → bộ nhớ, kiểu S                  | DDCA 6.2 |
| t0–t6          | Thanh ghi tạm, được ghi đè                  | DDCA 6.3 |
| Vòng lặp       | Kiểm tra → thoát → thân → `j` về đầu        | DDCA 6.3 |
| Word           | 32 bit = 4 byte                             | DDCA 6.2 |
| x0             | Luôn bằng 0                                 | DDCA 6.2 |
| xor            | Lật bit (khuôn 1 = lật)                     | DDCA 6.3 |
| Xoay bit       | `srli` + `slli` + `or`; Ascon dùng          | DDCA 6.3 |

## 4 nguyên tắc thiết kế (DDCA Ch.6)
| #   | Nguyên tắc                | RISC-V                          | Bài (1)                    |
| --- | ------------------------- | ------------------------------- | -------------------------- |
| 1   | Đều đặn → đơn giản        | Lệnh 32 bit, rs1/rs2/rd cố định | Dùng lại I-type            |
| 2   | Làm nhanh việc hay gặp    | add, lw chạy nhanh              | Tăng tốc vòng Ascon-p      |
| 3   | Nhỏ thì nhanh             | Chỉ 32 thanh ghi                | Thêm ~10% diện tích        |
| 4   | Thiết kế tốt cần đánh đổi | 6 kiểu lệnh                     | Chấp nhận ràng buộc hazard |

## Bẫy
- Bit 23–16 = 8 bit → khuôn `0xFF`.
- Khuôn andi/ori/xori ≤ `0x7FF`.
- Đường găng (critical path, phần cứng) ≠ đoạn găng (critical section, hệ điều hành).
