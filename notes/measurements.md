# Kết quả đo

Mọi số liệu chỉ ghi ở đây; nhật ký và CONTEXT chỉ tham chiếu. Dòng mới thêm xuống cuối.

## ★ BẢNG CHỐT (19/12) – quyển CHỈ lấy số từ mục này; các mục bên dưới là lịch sử

Cấu hình CHÍNH = N=2 + E1 (người học chọn 19/12). N=1 = bản tái hiện bài (1); lõi gốc + PA0 = mốc. Nguồn: 5 bitstream `vivado/final/`, firmware `-O2`, bench_aead.c hiện tại, GCC 15.2, rv32imc_zicsr, 25 MHz, mcycle − 4, AD = 0. Chu kỳ = XSim; **kit 20/12: goc, n1, n2h trùng XSim cả 8 ô VIO** (BRAM 0 chờ). → BẢNG ĐÃ CHỐT.

| Phép đo                                  | PA0 (lõi gốc)            | N=1 (tái hiện)          | **N=2 + E1 (chính)**    |
| ---------------------------------------- | ------------------------ | ----------------------- | ----------------------- |
| Mã hoá 0 B                               | 4 890                    | 1 007                   | 998                     |
| Mã hoá 64 B                              | 12 182                   | 1 118                   | 1 093                   |
| Mã hoá 256 B                             | 33 998                   | 1 418                   | 1 345                   |
| Mã hoá 1 024 B                           | 121 262                  | 2 618                   | 2 353                   |
| Mã hoá 1 536 B                           | 179 438                  | 3 418                   | 3 025                   |
| Giải mã 1 536 B                          | 182 517                  | 3 836                   | 3 422                   |
| c/B @1 536 B                             | 116,8                    | 2,23                    | 1,97                    |
| c/B @64 B                                | 190,3                    | 17,47                   | 17,08                   |
| c/B thông điệp dài ((1536−1024)/512 B)   | –                        | 1,56                    | 1,31                    |
| Tăng tốc mã hoá 1 536 B (so PA0)         | 1                        | 52,50×                  | 59,32×                  |
| Tăng tốc giải mã 1 536 B                 | 1                        | 47,58×                  | 53,34×                  |
| Tăng tốc mã hoá 64 B / 0 B               | 1                        | 10,90× / 4,86×          | 11,15× / 4,90×          |
| Chu kỳ mỗi khối 16 B                     | ≈ 1 826                  | 25                      | 21                      |
| p12 / p8 (chu kỳ, trên thanh ghi)        | 2 011 / 1 343            | 12 / 8                  | 6 / 4                   |
| Throughput 1 536 B @25 MHz               | 1,71 Mbps                | 89,9 Mbps               | 101,6 Mbps              |
| `.text` phần Ascon                       | 4 464 B                  | 3 380 B                 | 3 280 B                 |
| cpu_i LUT                                | 4 308                    | 5 017 (+709, +16,5%)    | 5 561 (+1 253, +29,1%)  |
| cpu_i FF                                 | 2 062                    | 2 074 (+12, +0,58%)     | 2 076 (+14, +0,68%)     |
| DSP / BRAM (hệ thống)                    | 5 / 8                    | 5 / 8                   | 5 / 8                   |
| Tổng hệ thống LUT / FF (có VIO)          | 5 648 / 4 608            | 6 358 / 4 620           | 6 902 / 4 622           |
| WNS (ns) @25 MHz; 0 CW                   | 17,473                   | 14,734                  | 18,471                  |
| Fmax ước lượng = 1/(40 − WNS) (MHz)      | 44,4                     | 39,6                    | 46,4                    |
| Mã hoá AD 32 B: PT 0 / 32 / 1 536 B      | 9 433 / 13 105 / 184 749 | 1 194 / 1 255 / 3 605   | 1 172 / 1 225 / 3 199   |
| Tăng tốc có AD 32 B: PT 0 / 32 / 1 536 B | 1                        | 7,90× / 10,44× / 51,25× | 8,05× / 10,70× / 57,75× |
| Đường khối Ascon (ns, tầng logic)        | –                        | 4,2 (3)                 | 9,2 (7)                 |

- So bài (1) 2,2 c/B @1 536 B: tái hiện 2,23 (≈ ngang); N=2+E1 1,97 → thấp hơn ≈ 10,5% ((2,2 − 1,969) / 2,2). Lưu ý: bài (1) là Ascon v1.2 trên ASIC/RI5CY, so ở mức c/B.
- Kiểm chứng: cả 3 đúng 1089 KAT (CRC A9EC2C35) + 5 thông điệp dài (khớp PA0 và pyascon) + giải mã 1 536 B; N=2+E1: hazard_test 18/18.
- Có AD 32 B: số ở 2 hàng cuối bảng (perf_extra, XSim; firmware perf khác bench nên không đo kit, cùng RTL đã trùng kit).
- Làm tròn: thân quyển ghi "thấp hơn bài (1) khoảng 10,5%"; Tóm tắt/Kết luận ghi "khoảng 10%".
- Các bản khảo sát N=4+E1, N=8+E1: xem mục "Bitstream chốt" và "E1/E2".

## Tài nguyên và timing
| Ngày  | Cấu hình                                                                                                                  | LUT  | FF   | Latch | BRAM | DSP | Tần số | WNS (ns) | Ghi chú                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| ----- | ------------------------------------------------------------------------------------------------------------------------- | ---- | ---- | ----- | ---- | --- | ------ | -------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 18/10 | Project cũ (latch regfile)                                                                                                | 5323 | 8711 | 480   | 0    | …   | 25 MHz | 0.000    | Bộ nhớ bị tổng hợp thành FF                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
| 21/11 | Regfile FF, post-synth                                                                                                    | 5353 | 9109 | 0     | 0    | 5   | 25 MHz | –        | Chương trình cố định, Vivado đã cắt bớt logic → chưa dùng làm mốc                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |
| 21/11 | Regfile FF, post-impl                                                                                                     | 5336 | 9113 | 0     | 0    | 5   | 25 MHz | 19,557   | Fmax ≈ 48,9 MHz; WHS 0,112. Đường găng: alu_operand_a_ex_o → data_rdata_q (mux đọc dmem 256:1, 8 levels), fanout 2385, 88% net delay; đường ghi → dmem_reg/CE cũng găng tương tự. 8192 FDRE là dmem; lõi bị cắt còn ~917 FF (FDCE 913 + FDPE 4) → KHÔNG dùng làm mốc                                                                                                                                                                                                                                                                     |
| 29/11 | RAM dual-port (dp_ram 32 KB) + thanh ghi KQ 0x1000_0000, post-synth                                                       | 4319 | 2097 | 0     | 8    | 5   | 25 MHz | –        | ĐÃ SỬA lỗi bộ nhớ: BRAM 0 → 8 (8 × 4 KB = 32 KB); FF −7 012. Chương trình nằm trong BRAM → Vivado không cắt lõi nữa → ~2 100 FF là lõi thật (regfile ~992 FF + pipeline + CSR). ✅ Dùng làm MỐC (cần thêm WNS sau implementation)                                                                                                                                                                                                                                                                                                         |
| 29/11 | RAM dual-port + thanh ghi KQ, post-impl (MỐC BASELINE)                                                                    | 4293 | 2101 | 0     | 8    | 5   | 25 MHz | 18,637   | Fmax ≈ 1/(40 − 18,637) ≈ 46,8 MHz; WHS 0,040; 0 failing endpoints; F7 mux 294 (trước 1008), F8 0 (trước 473). Fmax thấp hơn bản 21/11 (48,9) vì nay lõi đầy đủ (không bị cắt) → đường găng nằm trong lõi: From …_b_ex_o_reg[29] (toán hạng B tầng EX, có lẽ alu_operand_b_ex_o) → To …c_id_o_reg[29]/CE (chân enable thanh ghi IF/ID, có lẽ pc_id_o); 12 levels, 20,736 ns (logic 2,17 + net 18,57 ≈ 90% đi dây), fanout 70 → đường quyết định rẽ nhánh/stall ở EX điều khiển enable pipeline (giống đường găng tầng Execute DDCA 7.5.4) |
| 06/12 | Lõi riêng (cpu_i, cv32e40p_top), post-impl – MỐC LÕI GỐC                                                                  | 4238 | 2062 | 0     | 0    | 5   | 25 MHz | –        | report_utilization -hierarchical (chạy lại impl, tổng hệ thống khớp 29/11: 4293/2101/8/5). Phần SoC còn lại: 55 LUT, 39 FF (32 FF thanh ghi KQ), 8 BRAM. Lõi ≈ 99% LUT/FF. % tăng khi thêm Ascon = (LUT lõi mới − 4238)/4238. WNS là của cả hệ thống → xem dòng 29/11                                                                                                                                                                                                                                                                    |
| 08/12 | Hệ thống + 8 ô KQ + VIO (8×32 bit) + debug hub, post-impl – MỐC HỆ THỐNG CÓ VIO                                           | 5648 | 4602 | 0     | 8    | 5   | 25 MHz | 19,031   | WHS 0,048; 0 failing; Fmax ≈ 1/(40 − 19,031) ≈ 47,7 MHz. +1 355 LUT / +2 501 FF so với 29/11 là đồ nghề đo (VIO, debug hub, 224 FF ô KQ) – KHÔNG tính vào lõi; % tăng PA1 vẫn lấy riêng cpu_i (mốc 4238/2062). Synth: 4398 LUT, 2324 FF                                                                                                                                                                                                                                                                                                  |
| 09/12 | Như 08/12 + locked_once (sửa reset, 3 FF), đã gỡ mạch chẩn đoán, post-impl – MỐC HỆ THỐNG CÓ VIO (DÙNG SỐ NÀY)            | 5651 | 4605 | 0     | 8    | 5   | 25 MHz | 19,615   | WHS 0,058; TNS/THS 0; Fmax ≈ 1/(40 − 19,615) ≈ 49,1 MHz. +3 FF = lock_sync[1:0] + locked_once. WNS dao động 19,0–19,6 giữa các lần impl (đặt/đi dây khác). Synth: 4398 LUT, 2327 FF. 4 CW TIMING-17/27: create_clock 125 MHz trong xdc đang comment → sửa ở lần build sau. VIO kit: 8 ô trùng 08/12                                                                                                                                                                                                                                      |
| 10/12 | PA1 (lõi + lệnh asconp: decoder, regfile 320 bit, ascon_round trong id_stage) + VIO, post-impl – firmware bench PA1 bản 1 | 6355 | 4616 | 0     | 8    | 5   | 25 MHz | 19,860   | WHS 0,049; Fmax ≈ 1/(40 − 19,860) ≈ 49,7 MHz (không giảm → đường găng KHÔNG qua khối Ascon ở 25 MHz). Hierarchical: **cpu_i 5014 LUT / 2073 FF → +776 LUT (+18,3%), +11 FF (+0,53%) so với mốc 4238/2062**; DSP 5 không đổi. id_stage_i 3836 LUT, register_file_i 2950 LUT (ascon_round bị Vivado gộp vào regfile, không còn dòng riêng). Synth 5105 LUT / 2338 FF. 4 CW TIMING-17/27 cũ. vivado/util_pa1.txt                                                                                                                            |

- ⚠️ 11/12: mốc cpu_i 4238/2062 đo 06/12 trong hệ thống KHÁC (chưa VIO). So cùng hệ thống: tổng 5651 → 6355 LUT (+704), 4605 → 4616 FF (+11); synth 4398 → 5105 (+707) → Δ thật ≈ +704 LUT = 16,6% lõi gốc, không phải +776 (18,3%). 72 LUT chênh = Vivado tối ưu xuyên ranh giới khác nhau giữa 2 cấu hình. Cần đo lại cpu_i lõi gốc TRONG hệ thống 09/12 (checkout core_original → impl → report_utilization -hierarchical).
- Synth (Design Runs) 5105 ≠ impl 6355 vì dòng synth_1 KHÔNG gồm IP out-of-context (vio_0 836 LUT/1537 FF, dbg_hub chèn lúc impl) → luôn dùng số post-impl.

## Phân tích lệnh: 1 round Ascon-p bằng C (sw/baseline/ascon_round.c, GCC 15.2 -O2, rv32imc)
| Ngày  | Nhóm               | Lệnh                     | Số lệnh | Ghi chú                                                                                   |
| ----- | ------------------ | ------------------------ | ------- | ----------------------------------------------------------------------------------------- |
| 29/11 | Logic (pC, pS, pL) | xor 43, and 10, not 12   | 65      | not = xori −1                                                                             |
| 29/11 | Xoay 64 bit (pL)   | slli 20, srli 20, add 20 | 60      | 10 phép xoay × 6 lệnh (2 nửa 32 bit × slli+srli+add; add thay or vì bit không chồng nhau) |
| 29/11 | Bộ nhớ             | lw 14, sw 14             | 28      | 10 lw + 10 sw nạp/cất state; 4 lw + 4 sw cất/khôi phục s0–s3 (callee-saved)               |
| 29/11 | Khác               | addi 2, jr 1             | 3       | stack + return                                                                            |
| 29/11 | **Tổng 1 round**   |                          | **156** |                                                                                           |
- Ước lượng p[12] ≈ 12 × 156 ≈ 1 870 lệnh (chưa tính gọi hàm), so với 12 lệnh Ascon-p của bài (1) → ~150× cho riêng permutation
- Lý do tốn: word 64 bit trên máy 32 bit → mọi phép tách đôi; RISC-V cơ bản không có lệnh xoay → mỗi xoay 64 bit tốn 6 lệnh

## Hiệu năng (chu kỳ)
| Ngày  | Phương án | Phép đo                                                                  | Số chu kỳ | Ghi chú                                                                                                                                                                                                                                              |
| ----- | --------- | ------------------------------------------------------------------------ | --------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 06/12 | –         | Chi phí đo: 2 lệnh `csrr mcycle` liền nhau (sw/tests/cycle_test.c, XSim) | 4         | Đọc mcycle bị decoder coi là "status CSR" (cv32e40p_decoder.sv ~dòng 2859) → controller flush pipeline (FLUSH_EX) → mỗi lần đọc tốn ~4 chu kỳ. Trừ 4 khỏi mọi phép đo. Phải `csrw mcountinhibit, zero` trước (reset = tắt đếm, cs_registers.sv:1529) |

## PA0 – Ascon-AEAD128 C thuần (sw/baseline/ascon_round.c + ascon_aead.c, bench sw/tests/bench_aead.c, tb hw/tb/tb_bench_aead.sv)
Đúng: 1089/1089 KAT trên PC (sw/tests/kat_check_pc.c, ref/kat/LWC_AEAD_KAT_128_128.txt); 4/4 KAT trên CV32E40P (XSim). Đo: mcycle, đã trừ 4 chu kỳ chi phí đo; AD = 0; GCC 15.2, rv32imc_zicsr.

| Ngày  | Cờ  | 0 B   | 16 B  | 64 B   | 256 B  | 1024 B  | 1536 B  | c/B @64 | c/B @1536 | c/B long* | Code Ascon** |
| ----- | --- | ----- | ----- | ------ | ------ | ------- | ------- | ------- | --------- | --------- | ------------ |
| 07/12 | -O2 | 4 883 | 6 729 | 12 207 | 34 119 | 121 767 | 180 199 | 190,7   | 117,3     | 114,1     | 2 502 B      |
| 07/12 | -O3 | 4 249 | 5 672 | 9 908  | 26 852 | 94 628  | 139 812 | 154,8   | 91,0      | 88,3      | 2 808 B      |
| 07/12 | -Os | 5 839 | 8 182 | 15 211 | 43 327 | 155 791 | 230 767 | 237,7   | 150,2     | 146,4     | 1 620 B      |

\* long = (chu kỳ @1536 − @1024) / 512 = chi phí mỗi byte thêm vào (bỏ Init/Final). ** chỉ ascon_round.o + ascon_aead.o (.text), chưa có giải mã.
- 0 B = chỉ Init + Final (2 × p12) → ~2 400 chu kỳ / p12 (-O2). Mỗi khối 16 B (-O2) ≈ 1 826 chu kỳ ≈ p8 + XOR/load/store.

### So với bài (1) (Ascon-128 v1.2 trên RI5CY, C tối ưu của nhóm Ascon) – cycles/byte
| Bản                      | 64 B  | 1536 B | long  | chu kỳ/round (long) |
| ------------------------ | ----- | ------ | ----- | ------------------- |
| Bài (1) C -O3            | 164,3 | 110,6  | 108,3 | 108,3 × 8/6 ≈ 144   |
| Mình C -O3               | 154,8 | 91,0   | 88,3  | 88,3 × 16/8 ≈ 177   |
| Bài (1) C -Os            | 269,7 | 187,1  | 183,5 | ≈ 245               |
| Mình C -Os               | 237,7 | 150,2  | 146,4 | ≈ 293               |
| Bài (1) Ascon-ASM + HW-A | 4,2   | 2,2    | 2,1   | —                   |
- Mình nhanh hơn ~19%/byte vì AEAD128 xay 0,5 round/byte (p8 / 16 B) so với 0,75 (p6 / 8 B) của v1.2; quy về chu kỳ/round thì chậm hơn ~20% (C viết thẳng theo đặc tả, không phải ascon-c tối ưu; khác lõi RI5CY/CV32E40P, khác GCC).
- Code size không so được (bài có thể gồm cả giải mã).

### Giải mã PA0 (08/12, -O2, XSim, bench có 8 ô KQ)
- Giải mã + kiểm tra tag: 1089/1089 KAT trên PC (giải mã đúng + từ chối khi lật 1 bit tag/CT/AD); 13/13 kiểm tra trên CV32E40P (XSim).
- Giải mã 1536 B = 181 855 chu kỳ (118,4 c/B), chậm hơn mã hoá (180 199) ~0,9%. Ô 1–6 mã hoá không đổi sau khi thêm hàm giải mã.
- KIT PYNQ-Z2 (08/12, đọc VIO): ô 0 = 600D600D, ô 1–7 = 1313/1A49/2FAF/8547/1DBA7/2BFE7/2C65F → TRÙNG KHÍT XSim từng chu kỳ (BRAM không chờ). LED 1101.
- KIT, bench đủ 1089 KAT (08/12): ô 0 = 600D600D, CRC-32 = A9EC2C35 (khớp file KAT) → mã hoá + giải mã + từ chối tag sai 1089/1089 TRÊN KIT. Mã hoá 0/64/256/1024/1536 B không đổi; giải mã 1536 B = 2C660 = 181 856 (+1 so với bản bench trước: binary khác → căn lệnh/nhánh quanh lần đo khác, không phải lệch kit–XSim).

## PA1 bản 1 – AEAD C + ascon_p bằng lệnh asconp (sw/asconp/ascon_aead_isa.c, -O2; 09/12, XSim tb_bench_aead)
Lõi: decoder + regfile cổng 320 bit + ascon_round trong id_stage (tính ở chu kỳ EX). ascon_p: nạp s[5] vào a2–a7, t3–t6 → 8/12 lệnh asconp (nop trước/sau) → cất lại s[5]. Phần AEAD giống hệt PA0.
Đúng: bench đủ 1089 KAT → ô 0 = 600D600D, CRC-32 = A9EC2C35 (mã hoá + giải mã + từ chối tag sai 1089/1089, XSim). Bench tổng ≈ 9,74 triệu chu kỳ (PA0 ≈ 40 triệu). text 4874 B.

| Độ dài (AD = 0) | PA0 (chu kỳ) | PA1 bản 1 (chu kỳ) | Tăng tốc | PA0 c/B | PA1 c/B |
| --------------- | ------------ | ------------------ | -------- | ------- | ------- |
| 0 B             | 4 883        | 1 012              | 4,83×    | –       | –       |
| 64 B            | 12 207       | 3 138              | 3,89×    | 190,7   | 49,0    |
| 256 B           | 34 119       | 9 450              | 3,61×    | 133,3   | 36,9    |
| 1024 B          | 121 767      | 34 698             | 3,51×    | 118,9   | 33,9    |
| 1536 B          | 180 199      | 51 530             | 3,50×    | 117,3   | 33,5    |
| Giải mã 1536 B  | 181 856      | 55 094             | 3,30×    | 118,4   | 35,9    |

- Mỗi khối 16 B (1536 B): PA0 ≈ 1 826 chu kỳ, PA1 ≈ 526 chu kỳ; trong đó p8 bằng lệnh ≈ 60 (8 asconp + 20 lw/sw + nop) → ≈ 466 chu kỳ là "keo" C (load_le/store_le từng byte, dịch 64 bit trên RV32) → NÚT CỔ CHAI (Amdahl). Bài (1) dự kiến ≈ 23 chu kỳ/khối nhờ assembly giữ state trong thanh ghi → bản 2 cần tối ưu keo.

- KIT PYNQ-Z2 (10/12, VIO): ô 0 = 600D600D, ô 1 = A9EC2C35, ô 2–7 = 3F4/C42/24EA/878A/C94A/D736 → TRÙNG KHÍT XSim → PA1 bản 1 đúng 1089 KAT TRÊN KIT.

## PA1 bản 2b – vòng lặp khối 16 B bằng hợp ngữ (sw/asconp/ascon_aead_asm.c, -O2; 10/12, XSim tb_bench_aead)
absorb_blocks / encrypt_blocks / decrypt_blocks: state giữ trong a2–a7, t3–t6 suốt vòng lặp; lw/sw 4 byte (little-endian); 8 asconp/khối; nop khi thoát. Phần khởi tạo, khối cuối, kết thúc giống bản 1.
Đúng: ô 0 = 600D600D, CRC-32 = A9EC2C35 → 1089/1089 KAT (mã hoá + giải mã + từ chối tag sai, XSim). Thời gian mô phỏng 82 106 855 ns (≈ 8,2 triệu chu kỳ, phần lớn là 1089 KAT ngắn + CRC từng bit).

| Độ dài (AD = 0) | PA0 -O2 | PA1 bản 1 | PA1 bản 2b | Tăng tốc vs PA0 -O2 | vs PA0 -O3 | vs bản 1 | c/B bản 2b |
| --------------- | ------- | --------- | ---------- | ------------------- | ---------- | -------- | ---------- |
| 0 B             | 4 883   | 1 012     | 1 013      | 4,82×               | 4,19×      | 1,00×    | –          |
| 64 B            | 12 207  | 3 138     | 1 127      | 10,83×              | 8,79×      | 2,78×    | 17,61      |
| 256 B           | 34 119  | 9 450     | 1 439      | 23,71×              | 18,66×     | 6,57×    | 5,62       |
| 1024 B          | 121 767 | 34 698    | 2 687      | 45,32×              | 35,22×     | 12,91×   | 2,62       |
| 1536 B          | 180 199 | 51 530    | 3 519      | 51,21×              | 39,73×     | 14,64×   | 2,29       |
| Giải mã 1536 B  | 181 856 | 55 094    | 3 823      | 47,57×              | –          | 14,41×   | 2,49       |

- long = (3 519 − 2 687) / 512 = 1,625 c/B → 26 chu kỳ/khối 16 B (bản 1: 526; PA0 -O2: ≈ 1 826).
- So bài (1) (Ascon-128 v1.2, ASM + HW): 2,2 c/B @1536, 2,1 long; mình 2,29 @1536, 1,63 long (AEAD128: p8 cho 16 B, v1.2: p6 cho 8 B).
- PA0 -O3 dùng số 07/12 (bench cũ 4 KAT, cùng hàm mã hoá); cần đo lại PA0 -O3 trên bench 1089 KAT để có cột giải mã.
- 0 B: 1 013 (+1 so với bản 1) do binary khác → căn lệnh khác; phần khởi tạo/kết thúc không đổi.
- KIT PYNQ-Z2 (10/12, VIO): 600D600D, A9EC2C35, 3F5/467/59F/A7F/DBF/EEF → TRÙNG KHÍT XSim → PA1 bản 2b đúng 1089 KAT TRÊN KIT (M4). Build lại (synth 21:07): 6 355 LUT / 4 616 FF tổng, WNS 19,860, WHS 0,049, TNS/THS/TPWS 0 → giống hệt bản 1 (phần cứng không đổi, chỉ đổi nội dung BRAM).

## PA1 bản 2 chốt (12/12) – vòng lặp căn lề 4 B + kiểm tra thông điệp dài (XSim dòng lệnh, hw/scripts/sim_bench.ps1)
Nguyên nhân 26 chu kỳ/khối ở bản 10/12 (đọc sw/build/firmware.elf thật của kit, build `bench_aead.c ascon_aead_asm.c`): đích `bne` vòng mã hoá = 0x90A (lệch 2 B), lệnh tại đó là `lw` 32 bit vắt qua 2 word → cv32e40p_aligner.sv trạng thái BRANCH_MISALIGNED (instr_valid_o = 0 một chu kỳ) → 22 + 3 + 1 = 26. Vòng giải mã: đích 0xED0 (thẳng), 27 lệnh → 26 + 3 = 29 chu kỳ/khối; khớp 3 823 − 3 519 = 304 = 96 × 3 + 16.
Sửa: `.balign 4` trước nhãn `1:` của absorb/encrypt/decrypt_blocks → đích 0x3D8/0x96C/0xF34 (đều thẳng hàng). bench_aead.c thêm LONG_CRC: CRC-32 của CT‖tag 5 độ dài so với PC (sw/tests/long_ref_pc.c = PA0 C); mentor đối chiếu thêm bằng bản Python viết lại từ SP 800-232 (1089/1089 KAT) → 5/5 trùng: 5CBA4F04, C9DF98A2, 92D1CFFC, 18A815DB, 9A576FEA.
Đúng: ô 0 = 600D600D (1089 KAT mã hoá/giải mã/từ chối + 5 thông điệp dài), CRC-32 = A9EC2C35. text 4 120 B. Ô 2–7 (hex): 3EF / 45E / 58A / A3A / D5A / EFC.

| Độ dài (AD = 0) | PA0 -O2 | PA1 bản 1 | PA1 bản 2 (12/12) | Tăng tốc vs PA0 -O2 | vs PA0 -O3 | vs bản 1 | c/B   |
| --------------- | ------- | --------- | ----------------- | ------------------- | ---------- | -------- | ----- |
| 0 B             | 4 883   | 1 012     | 1 007             | 4,85×               | 4,22×      | 1,00×    | –     |
| 64 B            | 12 207  | 3 138     | 1 118             | 10,92×              | 8,86×      | 2,81×    | 17,47 |
| 256 B           | 34 119  | 9 450     | 1 418             | 24,06×              | 18,94×     | 6,66×    | 5,54  |
| 1024 B          | 121 767 | 34 698    | 2 618             | 46,51×              | 36,15×     | 13,25×   | 2,56  |
| 1536 B          | 180 199 | 51 530    | 3 418             | 52,72×              | 40,90×     | 15,08×   | 2,23  |
| Giải mã 1536 B  | 181 856 | 55 094    | 3 836             | 47,41×              | –          | 14,36×   | 2,50  |

- long = (3 418 − 2 618) / 512 = 1,5625 c/B → 25 chu kỳ/khối = 22 × 1 + 3 (bne) → KHỚP bảng độ trễ. Tiệm cận 1 826 / 25 ≈ 73,0×.
- Phần cố định đổi vài chu kỳ theo vị trí mã C (0 B: 1 013 → 1 007; giải mã 1 536 B: 3 823 → 3 836 dù vòng giải mã không đổi) → số chu kỳ tính đến ±vài chu kỳ phụ thuộc bố trí mã.
- So bài (1): 2,23 vs 2,2 c/B @1536; 1,56 vs 2,1 long; 64 B 17,47 vs 4,2.
- KIT PYNQ-Z2 (12/12, bitstream chốt build_hw/ – reset đồng bộ 25 MHz, xdc không create_clock): VIO 600D600D, A9EC2C35, 3EF/45E/58A/A3A/D5A/EFC → TRÙNG KHÍT XSim, ổn định qua nhiều lần BTN0, chỉ cắm USB (không LAN). Phần cứng: 6 354 LUT / 4 619 FF tổng, cpu_i 5 014 / 2 073, BRAM 8, DSP 5, WNS 12,302 (đường găng = mạng reset tới ~2 300 FF, trước đây không được phân tích), WHS 0,067, Fmax ≈ 36,1 MHz; 0 critical warning.

## PA0 -O3 đo lại trên bench mới (13/12, XSim dòng lệnh, tb 100 triệu chu kỳ)
Build: `-O3`, thứ tự `ascon_round.c ascon_aead.c bench_aead.c` (bench có LONG_CRC). Text 6 968 B. Đúng: 600D600D (1089 KAT + 5 thông điệp dài), CRC A9EC2C35. Mô phỏng ≈ 26 triệu chu kỳ (259,9 ms ở 100 MHz).

| Độ dài (AD = 0)              | 0 B   | 64 B  | 256 B  | 1024 B | 1536 B  | Giải mã 1536 B |
| ---------------------------- | ----- | ----- | ------ | ------ | ------- | -------------- |
| PA0 -O3 (13/12)              | 4 251 | 9 910 | 26 854 | 94 630 | 139 814 | 140 688        |
| PA0 -O3 (07/12, bench 4 KAT) | 4 249 | 9 908 | 26 852 | 94 628 | 139 812 | –              |

- Mỗi ô +2 chu kỳ so với 07/12 (bố trí mã khác, phần tỷ lệ không đổi: long = 88,25 c/B). c/B @1536: 91,0 (mã hoá), 91,6 (giải mã).
- PA1 bản 2 (12/12) so với PA0 -O3 (13/12): mã hoá 1536 B 139 814 / 3 418 = 40,91×; giải mã 140 688 / 3 836 = 36,68×.

## Mốc lõi gốc trong hệ thống bản cuối (15/12, build non-project bằng hw/scripts/build_bitstream.tcl)
Lõi = tag `core_original` (đối chiếu từng file, không còn dòng ascon); hệ thống = bản 12/12 (reset đồng bộ 25 MHz, VIO); firmware PA0 -O2 (bench_aead.c + baseline). Bản sao ở thư mục tạm, không sửa repo. Bitstream: vivado/pa0_core_goc/.

| Cấu hình                                     | cpu_i LUT         | cpu_i FF         | DSP | Tổng LUT | Tổng FF | BRAM | WNS (ns)                 |
| -------------------------------------------- | ----------------- | ---------------- | --- | -------- | ------- | ---- | ------------------------ |
| Lõi gốc + PA0 (15/12)                        | 4 308             | 2 062            | 5   | 5 648    | 4 608   | 8    | 17,473 (WHS 0,054; 0 CW) |
| Lõi có asconp + PA1 bản 2 (12/12, build_hw/) | 5 014             | 2 073            | 5   | 6 354    | 4 619   | 8    | 12,302                   |
| Chênh                                        | **+706 (+16,4%)** | **+11 (+0,53%)** | 0   | +706     | +11     | 0    | –                        |

- CHỐT: asconp tốn +706 LUT (+16,4%) / +11 FF (+0,53%) so với lõi gốc cùng hệ thống; cách tính theo cpu_i và theo tổng hệ thống cho cùng một số → bỏ khoảng 16,6–18,3% và mốc 4 238 (đo 06/12, hệ thống không VIO).
- WNS không dùng để so (dao động theo lần đặt/đi dây; đường găng bản 12/12 là mạng reset).

## PA0 -O2 trên bench hiện tại, lõi gốc (15/12, XSim, firmware vivado/pa0_core_goc/)
Build: `bench_aead.c ascon_round.c ascon_aead.c`, -O2 (bench có LONG_CRC, giống bench của PA1 bản 2). Lõi = core_original. 600D600D, A9EC2C35.

| 0 B          | 64 B          | 256 B         | 1024 B          | 1536 B          | Giải mã 1536 B  |
| ------------ | ------------- | ------------- | --------------- | --------------- | --------------- |
| 4 890 (131A) | 12 182 (2F96) | 33 998 (84CE) | 121 262 (1D9AE) | 179 438 (2BCEE) | 182 517 (2C8F5) |

- Lệch so với 07/12 (bench 4 KAT): 1536 B −761 (−0,42%), giải mã +661 → -O2 nhạy với bố trí mã hơn -O3 (chỉ lệch 2). Cùng bench với PA1 bản 2: 179 438 / 3 418 = 52,50× (số cũ 52,72× dùng PA0 bench 07/12).
- Đây là giá trị VIO kỳ vọng khi demo bitstream vivado/pa0_core_goc/.

## Đo bổ sung (15/12, XSim, sw/tests/perf_extra.c)
p12/p8 với PA1 đo ngay trên 10 thanh ghi (không tính nạp/cất state); kết quả p12/p8 khớp mô hình C (ô 0 = 600D600D) ở cả 5 cấu hình. Mã hoá có AD = 32 B; AD 0 B ở bảng trên.

| Cấu hình      | p12   | p8    | Mã hoá 16 B | PT 0 + AD 32 | PT 32 + AD 32 | PT 1536 + AD 32 |
| ------------- | ----- | ----- | ----------- | ------------ | ------------- | --------------- |
| PA0 -O2 (C)   | 2 011 | 1 343 | 6 732       | 9 433        | 13 105        | 184 749         |
| PA1 N=1 (MVP) | 12    | 8     | 1 044       | 1 194        | 1 255         | 3 605           |
| N=2 + E1      | 6     | 4     | 1 031       | 1 172        | 1 225         | 3 199           |
| N=4 + E1      | 3     | 2     | 1 023       | 1 160        | 1 209         | 2 995           |
| N=8 + E1      | 2     | 1     | 1 020       | 1 155        | 1 202         | 2 894           |

- p12: 2 011 → 12 chu kỳ = 167,6×; một vòng C ≈ 168 chu kỳ (156 lệnh). N=8: p12 = 4 + 8 → 2 lệnh.
- AD 32 B tốn thêm ≈ 187 chu kỳ (N=1) so với AD rỗng (1 194 − 1 007); PA0 ≈ 4 543. Speedup có AD: 1536 B 51,25×, 32+32 B 10,44×, 0+32 B 7,90× (9 433 / 1 194).

## Kích thước mã và throughput (15/12)
- `.text` phần Ascon (mã hoá + giải mã, -O2): PA0 = ascon_round.o 526 + ascon_aead.o 3 938 = 4 464 B; PA1 ascon_aead_asm.o: N=1 3 380 B, N=2+E1 3 280, N=4+E1 3 236, N=8+E1 3 216 B.
- Throughput @25 MHz, mã hoá 1536 B = 25 × 8 / (c/B): PA0 -O2 1,71 Mbps; -O3 2,20; PA1 N=1 89,9; N=2+E1 101,6; N=4+E1 108,7; N=8+E1 112,6 Mbps.

## E1/E2 (13–14/12, XSim + Vivado, chưa đo trên kit)
Đúng: 1089 KAT + 5 thông điệp dài, CRC A9EC2C35, ở cả 8 cấu hình; hazard_test 18/18 khi bật E1 (tắt E1: sai đúng 13 ca 0–12). Tài nguyên post-impl, 25 MHz, 0 CW; đường Ascon = report_timing từ ascon_rc_ex_reg.

| Cấu hình          | 0 B   | 64 B  | 256 B | 1024 B | 1536 B | Giải mã | cpu_i LUT | FF    | WNS    | Đường Ascon (ns, mức logic) |
| ----------------- | ----- | ----- | ----- | ------ | ------ | ------- | --------- | ----- | ------ | --------------------------- |
| N=1 (MVP, có nop) | 1 007 | 1 118 | 1 418 | 2 618  | 3 418  | 3 836   | 5 017     | 2 074 | 14,734 | 4,2 (3)                     |
| N=1 + E1          | 1 010 | 1 121 | 1 421 | 2 621  | 3 421  | 3 818   | 5 030     | 2 073 | 20,633 | 5,0 (3)                     |
| N=2               | 995   | 1 090 | 1 342 | 2 350  | 3 022  | 3 440   | 5 555     | 2 076 | 19,772 | 9,3 (7)                     |
| N=2 + E1          | 998   | 1 093 | 1 345 | 2 353  | 3 025  | 3 422   | 5 561     | 2 076 | 18,471 | 9,2 (7)                     |
| N=4               | 989   | 1 076 | 1 304 | 2 216  | 2 824  | 3 242   | 6 884     | 2 078 | 19,646 | –                           |
| N=4 + E1          | 992   | 1 079 | 1 307 | 2 219  | 2 827  | 3 224   | 6 900     | 2 078 | 18,492 | 19,2 (12)                   |
| N=8               | 987   | 1 070 | 1 286 | 2 150  | 2 726  | 3 144   | 8 816     | 2 081 | 8,519  | 31,2 (18)                   |
| N=8 + E1          | 990   | 1 073 | 1 289 | 2 153  | 2 729  | 3 126   | 8 846     | 2 082 | 8,967  | 30,7 (18)                   |

- Chu kỳ/khối = 17 + 8/N (25/21/19/18). E1 thêm 3 chu kỳ ở mã hoá (nop chèn tay vốn không nằm trên đường đi nóng) nhưng bớt 18 ở giải mã.
- Chu kỳ × LUT so với MVP: N=2 0,98; N=4 1,14; N=8 1,41 → N=2 hiệu quả nhất, N=4/8 nhanh hơn nhưng tốn LUT tăng nhanh. N=8: khối Ascon thành đường găng (WNS 8,5–9,0).
- WNS dao động giữa các lần build (đặt/đi dây), không kết luận E1 làm nhanh/chậm.

## Bitstream chốt (19/12, build_bitstream.tcl repo, cùng hệ thống, thư mục vivado/final/)

| Bản                     | cpu_i LUT | ΔLUT             | cpu_i FF | ΔFF          | DSP | Tổng LUT/FF    | WNS (ns) | asconp ns (tầng) | Công suất tổng / cpu_i (W) |
| ----------------------- | --------- | ---------------- | -------- | ------------ | --- | -------------- | -------- | ---------------- | -------------------------- |
| goc (lõi gốc + PA0 -O2) | 4 308     | –                | 2 062    | –            | 5   | 5 648 / 4 608  | 17,473   | –                | 0,232 / 0,005              |
| n1 (MVP)                | 5 017     | +709 (+16,5%)    | 2 074    | +12 (+0,58%) | 5   | 6 358 / 4 620  | 14,734   | 4,2 (3)          | 0,233 / 0,005              |
| n2h (N=2 + E1)          | 5 561     | +1 253 (+29,1%)  | 2 076    | +14 (+0,68%) | 5   | 6 902 / 4 622  | 18,471   | 9,2 (7)          | 0,234 / 0,006              |
| n4h (N=4 + E1)          | 6 900     | +2 592 (+60,2%)  | 2 078    | +16 (+0,78%) | 5   | 8 241 / 4 624  | 18,492   | 19,2 (12)        | 0,271 / 0,043              |
| n8h (N=8 + E1)          | 8 846     | +4 538 (+105,3%) | 2 082    | +20 (+0,97%) | 5   | 10 193 / 4 628 | 8,967    | 30,7 (18)        | 0,521 / 0,288              |

- Tất cả 0 critical warning, WHS > 0. Đây là bộ số CHỐT cho quyển: MVP +709 LUT (+16,5%) thay cho +706 (+16,4%) của build 15/12 (lệch 3 LUT do script đọc thêm ascon_rounds.sv).
- Công suất: report_power vectorless (toggle mặc định 12,5%), chỉ so tương đối giữa các bản; N=8 tăng mạnh do chuỗi tổ hợp dài sinh glitch ước lượng.
- Kit 20/12: goc, n1, n2h trùng XSim cả 8 ô (ảnh VIO = C1). n4h, n8h chưa đo kit (chỉ khảo sát, số lấy từ XSim).

## Đối chiếu bản tham chiếu độc lập pyascon (19/12, PC)

- Nguồn: github.com/meichlseder/pyascon, ascon.py commit f14520f (18/11/2025, "NIST SP 800-232"), chạy Python 3.9 (chỉ sửa 3 dòng khai báo kiểu, không sửa thuật toán). Script: scratchpad xref/xref.py.
- 1089/1089 vector KAT khớp pyascon; CRC-32 cột CT = A9EC2C35 (= hằng KAT_CRC32 của bench).
- Đáp án thông điệp dài LONG_CRC của bench_aead.c (vốn tính từ PA0 bằng long_ref_pc.c) khớp pyascon cả 5 độ dài: 0 B 5CBA4F04, 64 B C9DF98A2, 256 B 92D1CFFC, 1024 B 18A815DB, 1536 B 9A576FEA.
- CRC-32 có AD 32 B (chưa dùng trong firmware): PT0 9028282E, PT32 0A31A8F2, PT1536 88FC1394.
