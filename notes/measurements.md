# Kết quả đo

Mọi số liệu chỉ ghi ở đây; nhật ký và CONTEXT chỉ tham chiếu. Dòng mới thêm xuống cuối.

## Tài nguyên và timing
| Ngày  | Cấu hình                   | LUT  | FF   | Latch | BRAM | DSP | Tần số | WNS (ns) | Ghi chú                                                                                                                                                                                                                                                              |
| ----- | -------------------------- | ---- | ---- | ----- | ---- | --- | ------ | -------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 18/10 | Project cũ (latch regfile) | 5323 | 8711 | 480   | 0    | …   | 25 MHz | 0.000    | Bộ nhớ bị tổng hợp thành FF                                                                                                                                                                                                                                          |
| 21/11 | Regfile FF, post-synth     | 5353 | 9109 | 0     | 0    | 5   | 25 MHz | –        | Chương trình cố định, Vivado đã cắt bớt logic → chưa dùng làm mốc                                                                                                                                                                                                    |
| 21/11 | Regfile FF, post-impl      | 5336 | 9113 | 0     | 0    | 5   | 25 MHz | 19,557   | Fmax ≈ 48,9 MHz; WHS 0,112. Đường găng: alu_operand_a_ex_o → data_rdata_q (mux đọc dmem 256:1, 8 levels), fanout 2385, 88% net delay; đường ghi → dmem_reg/CE cũng găng tương tự. 8192 FDRE là dmem; lõi bị cắt còn ~917 FF (FDCE 913 + FDPE 4) → KHÔNG dùng làm mốc |
| 29/11 | RAM dual-port (dp_ram 32 KB) + thanh ghi KQ 0x1000_0000, post-synth | 4319 | 2097 | 0 | 8 | 5 | 25 MHz | – | ĐÃ SỬA lỗi bộ nhớ: BRAM 0 → 8 (8 × 4 KB = 32 KB); FF −7 012. Chương trình nằm trong BRAM → Vivado không cắt lõi nữa → ~2 100 FF là lõi thật (regfile ~992 FF + pipeline + CSR). ✅ Dùng làm MỐC (cần thêm WNS sau implementation) |
| 29/11 | RAM dual-port + thanh ghi KQ, post-impl (MỐC BASELINE) | 4293 | 2101 | 0 | 8 | 5 | 25 MHz | 18,637 | Fmax ≈ 1/(40 − 18,637) ≈ 46,8 MHz; WHS 0,040; 0 failing endpoints; F7 mux 294 (trước 1008), F8 0 (trước 473). Fmax thấp hơn bản 21/11 (48,9) vì nay lõi đầy đủ (không bị cắt) → đường găng nằm trong lõi: From …_b_ex_o_reg[29] (toán hạng B tầng EX, có lẽ alu_operand_b_ex_o) → To …c_id_o_reg[29]/CE (chân enable thanh ghi IF/ID, có lẽ pc_id_o); 12 levels, 20,736 ns (logic 2,17 + net 18,57 ≈ 90% đi dây), fanout 70 → đường quyết định rẽ nhánh/stall ở EX điều khiển enable pipeline (giống đường găng tầng Execute DDCA 7.5.4) |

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
