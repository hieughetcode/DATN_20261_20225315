# Kết quả đo

Mọi số liệu chỉ ghi ở đây; nhật ký và CONTEXT chỉ tham chiếu. Dòng mới thêm xuống cuối.

## Tài nguyên và timing
| Ngày  | Cấu hình                   | LUT  | FF   | Latch | BRAM | DSP | Tần số | WNS (ns) | Ghi chú                                                                                                                                                                                                                                                              |
| ----- | -------------------------- | ---- | ---- | ----- | ---- | --- | ------ | -------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 18/10 | Project cũ (latch regfile) | 5323 | 8711 | 480   | 0    | …   | 25 MHz | 0.000    | Bộ nhớ bị tổng hợp thành FF                                                                                                                                                                                                                                          |
| 21/11 | Regfile FF, post-synth     | 5353 | 9109 | 0     | 0    | 5   | 25 MHz | –        | Chương trình cố định, Vivado đã cắt bớt logic → chưa dùng làm mốc                                                                                                                                                                                                    |
| 21/11 | Regfile FF, post-impl      | 5336 | 9113 | 0     | 0    | 5   | 25 MHz | 19,557   | Fmax ≈ 48,9 MHz; WHS 0,112. Đường găng: alu_operand_a_ex_o → data_rdata_q (mux đọc dmem 256:1, 8 levels), fanout 2385, 88% net delay; đường ghi → dmem_reg/CE cũng găng tương tự. 8192 FDRE là dmem; lõi bị cắt còn ~917 FF (FDCE 913 + FDPE 4) → KHÔNG dùng làm mốc |

## Phân tích lệnh: 1 round Ascon-p bằng C (sw/baseline/ascon_round.c, GCC 15.2 -O2, rv32imc)
| Ngày  | Nhóm                         | Lệnh                          | Số lệnh | Ghi chú |
| ----- | ---------------------------- | ----------------------------- | ------- | ------- |
| 29/11 | Logic (pC, pS, pL)           | xor 43, and 10, not 12        | 65      | not = xori −1 |
| 29/11 | Xoay 64 bit (pL)             | slli 20, srli 20, add 20      | 60      | 10 phép xoay × 6 lệnh (2 nửa 32 bit × slli+srli+add; add thay or vì bit không chồng nhau) |
| 29/11 | Bộ nhớ                       | lw 14, sw 14                  | 28      | 10 lw + 10 sw nạp/cất state; 4 lw + 4 sw cất/khôi phục s0–s3 (callee-saved) |
| 29/11 | Khác                         | addi 2, jr 1                  | 3       | stack + return |
| 29/11 | **Tổng 1 round**             |                               | **156** | |
- Ước lượng p[12] ≈ 12 × 156 ≈ 1 870 lệnh (chưa tính gọi hàm), so với 12 lệnh Ascon-p của bài (1) → ~150× cho riêng permutation
- Lý do tốn: word 64 bit trên máy 32 bit → mọi phép tách đôi; RISC-V cơ bản không có lệnh xoay → mỗi xoay 64 bit tốn 6 lệnh

## Hiệu năng (chu kỳ)
| Ngày | Phương án | Phép đo | Số chu kỳ | Ghi chú |
| ---- | --------- | ------- | --------- | ------- |
