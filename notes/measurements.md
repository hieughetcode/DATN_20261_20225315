# Kết quả đo

Mọi số liệu chỉ ghi ở đây; nhật ký và CONTEXT chỉ tham chiếu. Dòng mới thêm xuống cuối.

## Tài nguyên và timing
| Ngày  | Cấu hình                   | LUT  | FF   | Latch | BRAM | DSP | Tần số | WNS (ns) | Ghi chú                                                                                                                                                                                                                                                              |
| ----- | -------------------------- | ---- | ---- | ----- | ---- | --- | ------ | -------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 18/10 | Project cũ (latch regfile) | 5323 | 8711 | 480   | 0    | …   | 25 MHz | 0.000    | Bộ nhớ bị tổng hợp thành FF                                                                                                                                                                                                                                          |
| 21/11 | Regfile FF, post-synth     | 5353 | 9109 | 0     | 0    | 5   | 25 MHz | –        | Chương trình cố định, Vivado đã cắt bớt logic → chưa dùng làm mốc                                                                                                                                                                                                    |
| 21/11 | Regfile FF, post-impl      | 5336 | 9113 | 0     | 0    | 5   | 25 MHz | 19,557   | Fmax ≈ 48,9 MHz; WHS 0,112. Đường găng: alu_operand_a_ex_o → data_rdata_q (mux đọc dmem 256:1, 8 levels), fanout 2385, 88% net delay; đường ghi → dmem_reg/CE cũng găng tương tự. 8192 FDRE là dmem; lõi bị cắt còn ~917 FF (FDCE 913 + FDPE 4) → KHÔNG dùng làm mốc |

## Hiệu năng (chu kỳ)
| Ngày | Phương án | Phép đo | Số chu kỳ | Ghi chú |
| ---- | --------- | ------- | --------- | ------- |
