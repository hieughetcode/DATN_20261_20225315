# Kết quả đo

Mọi số liệu chỉ ghi ở đây; nhật ký và CONTEXT chỉ tham chiếu. Dòng mới thêm xuống cuối.

## Tài nguyên và timing
| Ngày  | Cấu hình                                                            | LUT  | FF   | Latch | BRAM | DSP | Tần số | WNS (ns) | Ghi chú                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| ----- | ------------------------------------------------------------------- | ---- | ---- | ----- | ---- | --- | ------ | -------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 18/10 | Project cũ (latch regfile)                                          | 5323 | 8711 | 480   | 0    | …   | 25 MHz | 0.000    | Bộ nhớ bị tổng hợp thành FF                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
| 21/11 | Regfile FF, post-synth                                              | 5353 | 9109 | 0     | 0    | 5   | 25 MHz | –        | Chương trình cố định, Vivado đã cắt bớt logic → chưa dùng làm mốc                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |
| 21/11 | Regfile FF, post-impl                                               | 5336 | 9113 | 0     | 0    | 5   | 25 MHz | 19,557   | Fmax ≈ 48,9 MHz; WHS 0,112. Đường găng: alu_operand_a_ex_o → data_rdata_q (mux đọc dmem 256:1, 8 levels), fanout 2385, 88% net delay; đường ghi → dmem_reg/CE cũng găng tương tự. 8192 FDRE là dmem; lõi bị cắt còn ~917 FF (FDCE 913 + FDPE 4) → KHÔNG dùng làm mốc                                                                                                                                                                                                                                                                     |
| 29/11 | RAM dual-port (dp_ram 32 KB) + thanh ghi KQ 0x1000_0000, post-synth | 4319 | 2097 | 0     | 8    | 5   | 25 MHz | –        | ĐÃ SỬA lỗi bộ nhớ: BRAM 0 → 8 (8 × 4 KB = 32 KB); FF −7 012. Chương trình nằm trong BRAM → Vivado không cắt lõi nữa → ~2 100 FF là lõi thật (regfile ~992 FF + pipeline + CSR). ✅ Dùng làm MỐC (cần thêm WNS sau implementation)                                                                                                                                                                                                                                                                                                         |
| 29/11 | RAM dual-port + thanh ghi KQ, post-impl (MỐC BASELINE)              | 4293 | 2101 | 0     | 8    | 5   | 25 MHz | 18,637   | Fmax ≈ 1/(40 − 18,637) ≈ 46,8 MHz; WHS 0,040; 0 failing endpoints; F7 mux 294 (trước 1008), F8 0 (trước 473). Fmax thấp hơn bản 21/11 (48,9) vì nay lõi đầy đủ (không bị cắt) → đường găng nằm trong lõi: From …_b_ex_o_reg[29] (toán hạng B tầng EX, có lẽ alu_operand_b_ex_o) → To …c_id_o_reg[29]/CE (chân enable thanh ghi IF/ID, có lẽ pc_id_o); 12 levels, 20,736 ns (logic 2,17 + net 18,57 ≈ 90% đi dây), fanout 70 → đường quyết định rẽ nhánh/stall ở EX điều khiển enable pipeline (giống đường găng tầng Execute DDCA 7.5.4) |
| 06/12 | Lõi riêng (cpu_i, cv32e40p_top), post-impl – MỐC LÕI GỐC             | 4238 | 2062 | 0     | 0    | 5   | 25 MHz | –        | report_utilization -hierarchical (chạy lại impl, tổng hệ thống khớp 29/11: 4293/2101/8/5). Phần SoC còn lại: 55 LUT, 39 FF (32 FF thanh ghi KQ), 8 BRAM. Lõi ≈ 99% LUT/FF. % tăng khi thêm Ascon = (LUT lõi mới − 4238)/4238. WNS là của cả hệ thống → xem dòng 29/11 |
| 08/12 | Hệ thống + 8 ô KQ + VIO (8×32 bit) + debug hub, post-impl – MỐC HỆ THỐNG CÓ VIO | 5648 | 4602 | 0 | 8 | 5 | 25 MHz | 19,031 | WHS 0,048; 0 failing; Fmax ≈ 1/(40 − 19,031) ≈ 47,7 MHz. +1 355 LUT / +2 501 FF so với 29/11 là đồ nghề đo (VIO, debug hub, 224 FF ô KQ) – KHÔNG tính vào lõi; % tăng PA1 vẫn lấy riêng cpu_i (mốc 4238/2062). Synth: 4398 LUT, 2324 FF |
| 09/12 | Như 08/12 + locked_once (sửa reset, 3 FF), đã gỡ mạch chẩn đoán, post-impl – MỐC HỆ THỐNG CÓ VIO (DÙNG SỐ NÀY) | 5651 | 4605 | 0 | 8 | 5 | 25 MHz | 19,615 | WHS 0,058; TNS/THS 0; Fmax ≈ 1/(40 − 19,615) ≈ 49,1 MHz. +3 FF = lock_sync[1:0] + locked_once. WNS dao động 19,0–19,6 giữa các lần impl (đặt/đi dây khác). Synth: 4398 LUT, 2327 FF. 4 CW TIMING-17/27: create_clock 125 MHz trong xdc đang comment → sửa ở lần build sau. VIO kit: 8 ô trùng 08/12 |
| 10/12 | PA1 (lõi + lệnh asconp: decoder, regfile 320 bit, ascon_round trong id_stage) + VIO, post-impl – firmware bench PA1 bản 1 | 6355 | 4616 | 0 | 8 | 5 | 25 MHz | 19,860 | WHS 0,049; Fmax ≈ 1/(40 − 19,860) ≈ 49,7 MHz (không giảm → đường găng KHÔNG qua khối Ascon ở 25 MHz). Hierarchical: **cpu_i 5014 LUT / 2073 FF → +776 LUT (+18,3%), +11 FF (+0,53%) so với mốc 4238/2062**; DSP 5 không đổi. id_stage_i 3836 LUT, register_file_i 2950 LUT (ascon_round bị Vivado gộp vào regfile, không còn dòng riêng). Synth 5105 LUT / 2338 FF. 4 CW TIMING-17/27 cũ. vivado/util_pa1.txt |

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
| Ngày | Phương án | Phép đo | Số chu kỳ | Ghi chú |
| ---- | --------- | ------- | --------- | ------- |
| 06/12 | – | Chi phí đo: 2 lệnh `csrr mcycle` liền nhau (sw/tests/cycle_test.c, XSim) | 4 | Đọc mcycle bị decoder coi là "status CSR" (cv32e40p_decoder.sv ~dòng 2859) → controller flush pipeline (FLUSH_EX) → mỗi lần đọc tốn ~4 chu kỳ. Trừ 4 khỏi mọi phép đo. Phải `csrw mcountinhibit, zero` trước (reset = tắt đếm, cs_registers.sv:1529) |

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
| Bản | 64 B | 1536 B | long | chu kỳ/round (long) |
| --- | ---- | ------ | ---- | ------------------- |
| Bài (1) C -O3 | 164,3 | 110,6 | 108,3 | 108,3 × 8/6 ≈ 144 |
| Mình C -O3 | 154,8 | 91,0 | 88,3 | 88,3 × 16/8 ≈ 177 |
| Bài (1) C -Os | 269,7 | 187,1 | 183,5 | ≈ 245 |
| Mình C -Os | 237,7 | 150,2 | 146,4 | ≈ 293 |
| Bài (1) Ascon-ASM + HW-A | 4,2 | 2,2 | 2,1 | — |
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
| --- | --- | --- | --- | --- | --- |
| 0 B | 4 883 | 1 012 | 4,83× | – | – |
| 64 B | 12 207 | 3 138 | 3,89× | 190,7 | 49,0 |
| 256 B | 34 119 | 9 450 | 3,61× | 133,3 | 36,9 |
| 1024 B | 121 767 | 34 698 | 3,51× | 118,9 | 33,9 |
| 1536 B | 180 199 | 51 530 | 3,50× | 117,3 | 33,5 |
| Giải mã 1536 B | 181 856 | 55 094 | 3,30× | 118,4 | 35,9 |

- Mỗi khối 16 B (1536 B): PA0 ≈ 1 826 chu kỳ, PA1 ≈ 526 chu kỳ; trong đó p8 bằng lệnh ≈ 60 (8 asconp + 20 lw/sw + nop) → ≈ 466 chu kỳ là "keo" C (load_le/store_le từng byte, dịch 64 bit trên RV32) → NÚT CỔ CHAI (Amdahl). Bài (1) dự kiến ≈ 23 chu kỳ/khối nhờ assembly giữ state trong thanh ghi → bản 2 cần tối ưu keo.

- KIT PYNQ-Z2 (10/12, VIO): ô 0 = 600D600D, ô 1 = A9EC2C35, ô 2–7 = 3F4/C42/24EA/878A/C94A/D736 → TRÙNG KHÍT XSim → PA1 bản 1 đúng 1089 KAT TRÊN KIT.

## PA1 bản 2b – vòng lặp khối 16 B bằng hợp ngữ (sw/asconp/ascon_aead_asm.c, -O2; 10/12, XSim tb_bench_aead)
absorb_blocks / encrypt_blocks / decrypt_blocks: state giữ trong a2–a7, t3–t6 suốt vòng lặp; lw/sw 4 byte (little-endian); 8 asconp/khối; nop khi thoát. Phần khởi tạo, khối cuối, kết thúc giống bản 1.
Đúng: ô 0 = 600D600D, CRC-32 = A9EC2C35 → 1089/1089 KAT (mã hoá + giải mã + từ chối tag sai, XSim). Thời gian mô phỏng 82 106 855 ns (≈ 8,2 triệu chu kỳ, phần lớn là 1089 KAT ngắn + CRC từng bit).

| Độ dài (AD = 0) | PA0 -O2 | PA1 bản 1 | PA1 bản 2b | Tăng tốc vs PA0 -O2 | vs PA0 -O3 | vs bản 1 | c/B bản 2b |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 B | 4 883 | 1 012 | 1 013 | 4,82× | 4,19× | 1,00× | – |
| 64 B | 12 207 | 3 138 | 1 127 | 10,83× | 8,79× | 2,78× | 17,61 |
| 256 B | 34 119 | 9 450 | 1 439 | 23,71× | 18,66× | 6,57× | 5,62 |
| 1024 B | 121 767 | 34 698 | 2 687 | 45,32× | 35,22× | 12,91× | 2,62 |
| 1536 B | 180 199 | 51 530 | 3 519 | 51,21× | 39,73× | 14,64× | 2,29 |
| Giải mã 1536 B | 181 856 | 55 094 | 3 823 | 47,57× | – | 14,41× | 2,49 |

- long = (3 519 − 2 687) / 512 = 1,625 c/B → 26 chu kỳ/khối 16 B (bản 1: 526; PA0 -O2: ≈ 1 826).
- So bài (1) (Ascon-128 v1.2, ASM + HW): 2,2 c/B @1536, 2,1 long; mình 2,29 @1536, 1,63 long (AEAD128: p8 cho 16 B, v1.2: p6 cho 8 B).
- PA0 -O3 dùng số 07/12 (bench cũ 4 KAT, cùng hàm mã hoá); cần đo lại PA0 -O3 trên bench 1089 KAT để có cột giải mã.
- 0 B: 1 013 (+1 so với bản 1) do binary khác → căn lệnh khác; phần khởi tạo/kết thúc không đổi.
- KIT PYNQ-Z2 (10/12, VIO): 600D600D, A9EC2C35, 3F5/467/59F/A7F/DBF/EEF → TRÙNG KHÍT XSim → PA1 bản 2b đúng 1089 KAT TRÊN KIT (M4). Build lại (synth 21:07): 6 355 LUT / 4 616 FF tổng, WNS 19,860, WHS 0,049, TNS/THS/TPWS 0 → giống hệt bản 1 (phần cứng không đổi, chỉ đổi nội dung BRAM).

## PA1 bản 2 chốt (12/12) – vòng lặp căn lề 4 B + kiểm tra thông điệp dài (XSim dòng lệnh, hw/scripts/sim_bench.ps1)
Nguyên nhân 26 chu kỳ/khối ở bản 10/12 (đọc sw/build/firmware.elf thật của kit, build `bench_aead.c ascon_aead_asm.c`): đích `bne` vòng mã hoá = 0x90A (lệch 2 B), lệnh tại đó là `lw` 32 bit vắt qua 2 word → cv32e40p_aligner.sv trạng thái BRANCH_MISALIGNED (instr_valid_o = 0 một chu kỳ) → 22 + 3 + 1 = 26. Vòng giải mã: đích 0xED0 (thẳng), 27 lệnh → 26 + 3 = 29 chu kỳ/khối; khớp 3 823 − 3 519 = 304 = 96 × 3 + 16.
Sửa: `.balign 4` trước nhãn `1:` của absorb/encrypt/decrypt_blocks → đích 0x3D8/0x96C/0xF34 (đều thẳng hàng). bench_aead.c thêm LONG_CRC: CRC-32 của CT‖tag 5 độ dài so với PC (sw/tests/long_ref_pc.c = PA0 C); mentor đối chiếu thêm bằng bản Python viết lại từ SP 800-232 (1089/1089 KAT) → 5/5 trùng: 5CBA4F04, C9DF98A2, 92D1CFFC, 18A815DB, 9A576FEA.
Đúng: ô 0 = 600D600D (1089 KAT mã hoá/giải mã/từ chối + 5 thông điệp dài), CRC-32 = A9EC2C35. text 4 120 B. Ô 2–7 (hex): 3EF / 45E / 58A / A3A / D5A / EFC.

| Độ dài (AD = 0) | PA0 -O2 | PA1 bản 1 | PA1 bản 2 (12/12) | Tăng tốc vs PA0 -O2 | vs PA0 -O3 | vs bản 1 | c/B |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 B | 4 883 | 1 012 | 1 007 | 4,85× | 4,22× | 1,00× | – |
| 64 B | 12 207 | 3 138 | 1 118 | 10,92× | 8,86× | 2,81× | 17,47 |
| 256 B | 34 119 | 9 450 | 1 418 | 24,06× | 18,94× | 6,66× | 5,54 |
| 1024 B | 121 767 | 34 698 | 2 618 | 46,51× | 36,15× | 13,25× | 2,56 |
| 1536 B | 180 199 | 51 530 | 3 418 | 52,72× | 40,90× | 15,08× | 2,23 |
| Giải mã 1536 B | 181 856 | 55 094 | 3 836 | 47,41× | – | 14,36× | 2,50 |

- long = (3 418 − 2 618) / 512 = 1,5625 c/B → 25 chu kỳ/khối = 22 × 1 + 3 (bne) → KHỚP bảng độ trễ. Tiệm cận 1 826 / 25 ≈ 73,0×.
- Phần cố định đổi vài chu kỳ theo vị trí mã C (0 B: 1 013 → 1 007; giải mã 1 536 B: 3 823 → 3 836 dù vòng giải mã không đổi) → số chu kỳ tính đến ±vài chu kỳ phụ thuộc bố trí mã.
- So bài (1): 2,23 vs 2,2 c/B @1536; 1,56 vs 2,1 long; 64 B 17,47 vs 4,2.
- KIT PYNQ-Z2 (12/12, bitstream chốt build_hw/ – reset đồng bộ 25 MHz, xdc không create_clock): VIO 600D600D, A9EC2C35, 3EF/45E/58A/A3A/D5A/EFC → TRÙNG KHÍT XSim, ổn định qua nhiều lần BTN0, chỉ cắm USB (không LAN). Phần cứng: 6 354 LUT / 4 619 FF tổng, cpu_i 5 014 / 2 073, BRAM 8, DSP 5, WNS 12,302 (đường găng = mạng reset tới ~2 300 FF, trước đây không được phân tích), WHS 0,067, Fmax ≈ 36,1 MHz; 0 critical warning.
