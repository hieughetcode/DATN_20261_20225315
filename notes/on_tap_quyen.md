# Ôn tập quyển ĐATN – theo từng chương

> Ghi theo vòng lặp Làm → Kiểm tra → Ghi (12/12). Mỗi chương: ý chính · câu hỏi hội đồng hay hỏi + trả lời ngắn · số cần thuộc.
> Đọc file .tex tương ứng trong report/Chuong/ trước, rồi tự trả lời câu hỏi (che phần trả lời).

## Chương 1 – Giới thiệu (report/Chuong/1_Gioi_thieu.tex)

**Ý chính (mạch 1 câu):** IoT cần AEAD → NIST chuẩn hoá Ascon (SP 800-232, 2025) → trên CPU 32 bit không có lệnh xoay, hoán vị Ascon-p tốn nhiều lệnh và chạy ở mọi khối → tăng tốc bằng ISE → kế thừa bài (1), làm lại cho chuẩn mới + CV32E40P + FPGA.

| Câu hỏi                                | Trả lời ngắn                                                                                                                                                                                                                                                       |
| -------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Bài (1) làm rồi, em làm lại để làm gì? | Bài (1) làm cho Ascon-128 v1.2 (trước chuẩn), lõi RI5CY, đo diện tích ASIC. SP 800-232 dùng Ascon-128a (khối 128 bit, p8/khối), little-endian, IV mới → phần mềm và số đo cũ không dùng thẳng được. Đồ án làm cho chuẩn mới, lõi hiện hành CV32E40P, đo trên FPGA. |
| Sao không dùng bộ đồng xử lý?          | Cần thanh ghi trạng thái riêng (tốn diện tích) và tốn chu kỳ chuyển dữ liệu qua bus; bài (1): ISE chỉ bằng ~1/2 diện tích bộ đồng xử lý.                                                                                                                           |
| Sao không tối ưu phần mềm là đủ?       | Bị giới hạn bởi tập lệnh: RV32I không có lệnh xoay, mỗi xoay 64 bit = 6 lệnh.                                                                                                                                                                                      |
| Ascon "kém hiệu quả trên 32 bit" à?    | Không nói vậy. Nói: khó đạt hiệu năng cao trên CPU 32 bit KHÔNG CÓ LỆNH XOAY (Ascon vẫn thiết kế để chạy được trên 32 bit nhờ bit interleaving).                                                                                                                   |
| Phạm vi?                               | Chỉ Ascon-AEAD128 (không hash/XOF); CV32E40P RV32IMC; PYNQ-Z2; bare-metal; không xét kênh kề/chèn lỗi.                                                                                                                                                             |

## Chương 2 – Tổng quan (report/Chuong/2_Tong_quan.tex)

**Ý chính:**
1. RISC-V mô-đun: RV32I + M (nhân/chia) + C (lệnh nén 16 bit) + Zicsr (CSR, có `mcycle`). Không có lệnh xoay (chỉ có trong Zbb/Zbkb).
2. 6 định dạng lệnh R/I/S/B/U/J; opcode luôn ở [6:0]; I-type: imm[11:0] ở [31:20]. Vùng custom-0..3 dành cho lệnh riêng → custom-0 = `0001011` = 0x0B.
3. Phân loại ISE: tích hợp trong (trong đường ống) / ngoài (qua giao diện đồng xử lý); có trạng thái / không trạng thái. Lệnh `asconp` = tích hợp trong + có trạng thái.
4. 3 mức dùng lệnh tùy biến: (1) inline asm + `.insn` – không sửa compiler; (2) intrinsic – sửa compiler; (3) compiler tự nhận diện (ARVIS). Đồ án dùng mức 1 vì lệnh chỉ xuất hiện ở vài chỗ; mức 2 phải sửa compiler để giữ 10 thanh ghi cố định và tránh xung đột (compiler mô tả được toán hạng ngầm, chỉ tốn công); mức 3 chỉ hợp với mẫu tính toán nhỏ.
5. Ascon: state 320 bit = 5 từ 64 bit; rate 128 (S0‖S1), capacity 192. 1 vòng = pC (XOR hằng số vào S2) → pS (64 S-box 5 bit, bitsliced) → pL (mỗi từ XOR 2 bản xoay phải). p12 bắt đầu 0xf0, p8 bắt đầu 0xb4, cùng kết thúc 0x4b.
6. AEAD128: Init (IV‖K‖N → p12 → XOR K cuối) → AD (XOR + p8 mỗi khối, lật bit tách miền) → P (XOR, lấy C, p8; khối cuối không p8) → Final (XOR K → p12 → T = 128 bit cuối ⊕ K). Giải mã: P = rate ⊕ C, rồi rate = C.
7. Nhu cầu tăng tốc: 10 phép xoay/vòng × 6 lệnh = 60 lệnh chỉ cho xoay; số vòng tăng tuyến tính (1536 B → 792 vòng).

| Câu hỏi                                 | Trả lời ngắn                                                                                                                                                                                  |
| --------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| pS khác pL thế nào?                     | pS phi tuyến, trộn DỌC (5 bit cùng vị trí của 5 từ = 1 cột); pL tuyến tính, trộn NGANG trong 1 từ bằng xoay.                                                                                  |
| Vì sao xoay 64 bit tốn 6 lệnh?          | 2 nửa 32 bit; mỗi nửa kết quả = (nửa này >> r) OR (nửa kia << 32−r) → 2 dịch + 1 OR, ×2 nửa = 6. Mình đo: 1 vòng C = 156 lệnh, riêng xoay 60.                                                 |
| Bit interleaving giải quyết được không? | Biến xoay 64 bit thành 2 xoay 32 bit, nhưng RV32I vẫn không có lệnh xoay 32 bit → vẫn 2 dịch + 1 OR mỗi xoay, lại thêm chi phí xáo bit khi nạp/xuất.                                          |
| Sao custom-0 an toàn?                   | Trình biên dịch/chương trình chuẩn không bao giờ sinh mã lệnh custom → không xung đột lệnh chuẩn; lõi vẫn chạy đúng mọi chương trình cũ. (Phải TẮT COREV_PULP vì PULP cũng dùng vùng custom.) |
| Bit tách miền để làm gì?                | Đánh dấu ranh giới AD / bản rõ, để không thể tráo AD thành P (và ngược lại) mà thẻ vẫn đúng.                                                                                                  |
| Cheng chê bài (1) thế nào?              | Lệnh trọn vòng dùng 10 thanh ghi cố định → tích hợp chặt, "giống bộ đồng xử lý hơn ISE truyền thống". Đáp: đổi lại tăng tốc ~50× (bài 3 dùng lệnh của Cheng chỉ 2,45×).                       |

**Số cần thuộc:** state 320 = 5×64; rate 128 / capacity 192; IV 0x00001000808c0001; p12/p8; 10 xoay/vòng; 156 lệnh/vòng C (60 xoay); bài (1) ≈ 2 c/B, ~50×, +4,7 kGE ≈ 1/2 đồng xử lý; bài (3) 2,45×.

## Chương 3 – Công nghệ (report/Chuong/3_Cong_nghe.tex)

**Ý chính:**
1. Toolchain GNU (xPack GCC 15.2.0) KHÔNG sửa: gcc → as (hiểu `.insn`) → ld (theo link.ld) → objcopy (ELF → .mem nạp BRAM). Cờ `-march=rv32imc_zicsr -mabi=ilp32 -O2 -nostdlib -ffreestanding`.
2. Bare-metal: crt0.S ở địa chỉ 0 (đặt sp = 0x8000, xoá .bss, gọi main); link.ld: 1 vùng RAM 32 KB từ 0.
3. SystemVerilog: `always_ff` (thanh ghi), `always_comb` (tổ hợp), `logic [4:0][63:0]` (state 5×64).
4. FPGA: LUT (logic), FF (nhớ bit), BRAM (bộ nhớ), DSP (nhân). XC7Z020: PS (2×Cortex-A9, KHÔNG dùng) + PL (53 200 LUT, 106 400 FF, 140 BRAM 36 Kb, 220 DSP).
5. CV32E40P v1.8.3: in-order, 4 tầng IF–ID–EX–WB; ALU ghi ở EX, load ghi ở WB → regfile 3 cổng đọc + 2 cổng ghi; forwarding EX→ID; load-use +1 chu kỳ; rẽ nhánh có nhảy 3 chu kỳ; đọc mcycle 4 chu kỳ (flush). COREV_PULP = 0 bắt buộc (PULP chiếm vùng custom).
6. OBI: req → gnt (pha địa chỉ), rvalid + rdata (pha đáp ứng). SoC: gnt = 1 luôn, rvalid sau 1 chu kỳ → không chờ.
7. Vivado 2026.1: XSim → synth → impl → bitstream. IP: Clocking Wizard (125 → 25 MHz), VIO (đọc tín hiệu qua JTAG – đồ nghề đo, tính riêng). Dùng số post-impl. Fmax ≈ 1/(T − WNS), T = 40 ns.

| Câu hỏi                               | Trả lời ngắn                                                                                           |
| ------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| Sao không cần sửa compiler?           | Lệnh phát bằng `.insn` – assembler tự ghép bit theo định dạng I; compiler không cần biết lệnh.         |
| Sao tập thanh ghi có 2 cổng ghi?      | ALU ghi ở EX, load ghi ở WB (dữ liệu về trễ 1 chu kỳ) → 2 lệnh có thể ghi cùng chu kỳ.                 |
| Load-use là gì?                       | Lệnh ngay sau `lw` dùng dữ liệu vừa nạp → phải chờ 1 chu kỳ (dữ liệu chưa về).                         |
| Sao đọc mcycle tốn 4 chu kỳ?          | Decoder coi là CSR trạng thái → controller xoá đường ống để số đếm chính xác (đo được 4, khớp manual). |
| WNS dương nghĩa là gì? Fmax tính sao? | Đường chậm nhất vẫn còn dư thời gian → đạt tần số. Fmax ≈ 1/(40 ns − WNS).                             |
| Sao dùng số post-impl?                | Synth chưa gồm IP tổng hợp riêng (VIO) và debug hub chèn ở impl.                                       |
| Sao không dùng lõi ARM trên Zynq?     | Đề tài là lõi RISC-V trên PL; PS không cần cho đo (VIO đọc kết quả qua JTAG).                          |

**Số cần thuộc:** 25 MHz (T = 40 ns); RAM 32 KB; XC7Z020 53 200 LUT / 106 400 FF; mcycle 4 chu kỳ; rẽ nhánh nhảy 3; load-use +1.

## Chương 4 – Thiết kế và triển khai (report/Chuong/4_Thiet_ke.tex)

> Tên trong quyển: PA0 = C thuần; PA1 bản 1 = ascon_aead_isa.c; **PA1 bản 2 = ascon_aead_asm.c (trong notes gọi "bản 2b")**.

**Ý chính:**
1. SoC: bộ nhớ 32 KB tại 0x0000_0000 (addr[31:28] = 0), 8 ô KQ tại 0x1000_0000 + 4i (addr[31:28] = 1). dp_ram 2 cổng: A đọc lệnh, B đọc/ghi dữ liệu theo byte; đọc đồng bộ, không reset → 8 BRAM. OBI: gnt = 1, rvalid = req trễ 1 chu kỳ.
2. Ô 0 → LED (4 bit thấp) + VIO; VIO đọc 8 ô qua JTAG trong Hardware Manager.
3. 25 MHz từ Clocking Wizard (Fmax ≈ 2×) – chu kỳ không phụ thuộc tần số. Clock gate = dây thẳng. Reset = ~BTN0 AND locked_once (đồng bộ 2 FF + nhớ lần khoá đầu) vì nguồn 125 MHz chập chờn làm mất khoá.
4. PA0: ascon_round C theo 3 lớp; hằng số 0xF0 − i·0x0F (i = 12−r … 11); load_le/store_le từng byte; pad 0x01; DSEP = 0x8000…0 vào S4; so tag bằng XOR + OR (thời gian không phụ thuộc vị trí sai), tag sai → xoá P. 1 vòng = 156 lệnh (60 xoay).
5. asconp: I-type, opcode 0x0B (custom-0), funct3 = 3, imm[7:0] = hằng số vòng, rd = rs1 = x0. Ví dụ rc 0xF0 → 0x0F00300B. p12 = 12 lệnh (F0…4B), p8 = 8 lệnh cuối (B4…4B).
6. Ánh xạ: S0 = {x13,x12}, S1 = {x15,x14}, S2 = {x17,x16}, S3 = {x29,x28}, S4 = {x31,x30} (lẻ = nửa cao). Khớp little-endian → lw thẳng vào thanh ghi.
7. Lựa chọn: thanh ghi cố định (khỏi thêm cổng/bộ chọn 32 thanh ghi); 1 vòng/lệnh (đơn vị chung, trễ nhỏ, hằng số trong lệnh → không cần bộ đếm/bảng).
8. Sửa lõi 3 tệp (+92/−5 dòng): decoder (custom-0 + funct3 = 3 → ascon_en; rc = instr[27:20]; bị xoá khi deassert_we), id_stage (thanh ghi ID/EX ascon_en_ex, ascon_rc_ex; ascon_round; ghi = ascon_en_ex & ex_ready), register_file_ff (cổng đọc 320 bit nối thẳng; cổng ghi 320 bit ưu tiên cao nhất).
9. Chu kỳ: ID (giải mã) → EX (tính từ giá trị hiện tại của 10 thanh ghi, ghi ở sườn cuối) → asconp sau đọc được ngay → 1 vòng/chu kỳ.
10. Xung đột (vì rd = rs1 = x0 → lõi không thấy phụ thuộc): (1) ALU ghi state ngay trước → OK (ghi cuối EX); (2) lw vào state ngay trước → SAI (lw ghi cuối WB = lúc asconp đang ở EX) → cần ≥ 1 lệnh xen; (3) lệnh ngay sau đọc state → SAI (đọc ở ID khi chưa ghi, forwarding không có đường asconp). Giải: nop đầu/cuối khối asm; trong vòng lặp lw vào w0–w3, lệnh sau asconp cuối là bne.
11. Bản 1: chỉ thay ascon_p (register asm + "+r"); bản 2: vòng lặp asm, state nằm yên trong 10 thanh ghi, lw/sw 4 byte, 23 lệnh/khối mã hoá (4 lw, 4 xor, 4 sw, 2 addi, 8 asconp, 1 bne). "=&r" early-clobber, "memory"; vòng kiểu do-while → `if (nb)`.

| Câu hỏi                                         | Trả lời ngắn                                                                                                                                                                                                  |
| ----------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Sao đặt khối Ascon ở tầng ID mà tính ở EX?      | Khối nằm trong id_stage cạnh tập thanh ghi (đọc thẳng 10 thanh ghi), nhưng dùng hằng số trên thanh ghi ID/EX → tính trong chu kỳ lệnh ở EX, ghi khi rời EX (theo ex_ready) → đi đúng cơ chế dừng/xoá của lõi. |
| Ghi trạng thái đúng 1 lần thế nào?              | we = ascon_en_ex AND ex_ready: chỉ ở chu kỳ lệnh rời EX; nếu EX bị dừng thì chờ.                                                                                                                              |
| Sao cổng ghi Ascon ưu tiên cao nhất?            | Phần mềm đảm bảo không có lệnh khác ghi state cùng lúc; ưu tiên chỉ để mạch xác định. 22 thanh ghi còn lại mạch ghi như cũ.                                                                                   |
| Sao không thêm interlock phần cứng?             | Đơn giản, không tốn phần cứng; quy tắc phần mềm (nop) đủ, chi phí ~2 chu kỳ mỗi khối asm.                                                                                                                     |
| Sao lw thẳng vào state lại sai mà xor thì đúng? | xor (ALU) ghi ở cuối EX → trước khi asconp vào EX; lw ghi ở cuối WB → cùng chu kỳ asconp ở EX.                                                                                                                |
| Sao chọn a2–a7, t3–t6?                          | Như bài (1); caller-saved → hàm dùng không phải cất/khôi phục; 2 thanh ghi/từ, khớp little-endian.                                                                                                            |
| Sao PA0 so tag bằng XOR/OR?                     | Luôn so đủ 16 byte → thời gian không lộ vị trí sai; -nostdlib không có memcmp.                                                                                                                                |
| Bản 1 sao chỉ nhanh 3,5×?                       | Amdahl: hoán vị còn ~60 chu kỳ/khối nhưng phần C (load_le/store_le từng byte, dịch 64 bit, nạp/cất state) ~466 chu kỳ/khối.                                                                                   |
| Mã máy asconp 0xF0?                             | imm 0x0F0 << 20 = 0x0F000000; funct3 3 << 12 = 0x3000; opcode 0x0B → 0x0F00300B.                                                                                                                              |

**Số cần thuộc:** 32 KB / 8 BRAM; 0x1000_0000; 25 MHz; 156 lệnh/vòng; 3 tệp +92/−5; 23 lệnh/khối (bản 2); 0x0F00300B.

---

## Chương 5 – Đánh giá thực nghiệm (report/Chuong/5_Thuc_nghiem.tex)

**Mạch chương:** môi trường + cách đo → đúng chưa (4 mức) → nhanh bao nhiêu (PA0, PA1) → tốn bao nhiêu phần cứng → so với bài (1).

**Ý chính:**
1. Đo bằng `mcycle`: bật bằng `csrw mcountinhibit, zero`, đọc trước/sau lời gọi hàm, trừ 4 chu kỳ (2 lần đọc liền nhau cho hiệu 4). AD = 0; mã hoá 0/64/256/1024/1536 B + giải mã 1536 B. Ô 0 = trạng thái, ô 1 = CRC, ô 2–6 = mã hoá, ô 7 = giải mã.
2. Vì sao dùng chu kỳ chứ không dùng thời gian: không phụ thuộc tần số → so được với ASIC (bài 1). c/B dài = (c1536 − c1024)/512 → bỏ phần cố định (init + final).
3. Bộ nhớ không chờ → số chu kỳ kit PHẢI trùng khít XSim → trùng khít = bằng chứng phần cứng đúng.
4. Kiểm chứng 4 mức: (1) tb_ascon_round vs C (cấy lỗi rotr 19→18 → bắt được); (2) asconp trên lõi (decode + 1/12 vòng); (3) PC 1089/1089 KAT; (4) trên lõi 1089 KAT bằng CRC-32 A9EC2C35 vì CT‖tag = 34 848 B > 32 KB.
5. Hạn chế kiểm chứng: KAT ≤ 32 B; 1536 B chỉ kiểm bằng giải mã lại (roundtrip), không có đáp án độc lập.
6. Mô hình chi phí = cố định + k × số khối: mỗi khối 1 826 (PA0) → 526 (bản 1) → 25 (bản 2); cố định 4 883 → 1 012 (bản 1) / 1 007 (bản 2). Tiệm cận 1 826/25 ≈ 73×.
7. Bản 1 chậm vì Amdahl: hoán vị ~60/526 chu kỳ, còn ~466 là keo C. Bản 2: vòng asm 23 lệnh; theo bảng độ trễ = 22 + 3 (bne nhảy) = 25 = số đo. Lần đo đầu (10/12) ra 26 vì đích nhảy 0x90A lệch 2 byte, lệnh lw 32 bit vắt qua 2 word → aligner chờ thêm 1 lần nạp; sửa bằng `.balign 4` trước nhãn vòng.
8. Thông điệp ngắn tăng tốc thấp (64 B: 10,92×) vì ~1 007/1 118 chu kỳ là phần cố định viết bằng C.
9. Tài nguyên cùng hệ thống: +704 LUT (16,6% lõi gốc 4 238), +11 FF (0,53%); BRAM/DSP không đổi. Phân cấp: +776 (18,3%) do mốc lõi gốc đo trong hệ thống khác → báo khoảng 16,6–18,3%.
10. FF gần như không tăng vì trạng thái nằm sẵn trong tập thanh ghi; chỉ thêm ascon_en_ex, ascon_rc_ex. WNS không giảm → đường găng không qua ascon_round; Fmax ≈ 49 MHz.
11. VIO + debug hub + ô KQ = đồ nghề đo (+1 355 LUT / +2 501 FF), giống nhau ở 2 cấu hình → không tính vào lõi.
12. So bài (1): dài 1,56 vs 2,1 c/B (một phần nhờ AEAD128: 8 vòng/16 B = 0,5 vòng/B so với 6 vòng/8 B = 0,75); 1536 B: 2,23 vs 2,2 (gần bằng); 64 B: 17,47 vs 4,2 (thua vì init/final còn C). Diện tích: +4,7 kGE ≈ 10% (ASIC) vs +16,6% LUT (FPGA) → khác đơn vị, chỉ so tương đối.

| Câu hỏi hội đồng                          | Trả lời ngắn                                                                                                                                   |
| ----------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------- |
| Sao trừ 4 chu kỳ?                         | Hai lần đọc mcycle liền nhau cho hiệu 4 = chi phí đo; trừ đi để chỉ còn thời gian của hàm.                                                     |
| Làm sao kiểm 1089 KAT khi RAM 32 KB?      | Tự sinh lại đầu vào theo quy luật file KAT (Key 00..0F, Nonce 10..1F, PT 20.., AD 30..), cộng CT‖tag vào CRC-32, so với A9EC2C35 tính trên PC. |
| Sao tin kit chạy đúng như mô phỏng?       | Ô 0 = 600D600D, CRC đúng, và 6 số chu kỳ trùng khít XSim (bộ nhớ không chờ nên phải trùng).                                                    |
| Sao 1536 B nhanh 52,7× mà 64 B chỉ 10,9×? | Phần cố định ~1 007 chu kỳ (init/final còn C) chiếm ~90% ở 64 B.                                                                               |
| Sao so với -O2 chứ không -O3?             | Cùng cờ cho cả PA0 và PA1 (công bằng); có ghi thêm 40,90× so với -O3 (bản C nhanh nhất).                                                       |
| 16,6% hay 18,3%?                          | 16,6% so cùng hệ thống (chênh tổng); 18,3% từ báo cáo phân cấp với mốc đo ở hệ thống khác → báo khoảng.                                        |
| Sao nhanh hơn bài (1) với thông điệp dài? | AEAD128 cần ít vòng/byte hơn (0,5 so với 0,75); tính theo khối: 25 chu kỳ/16 B vs 15 chu kỳ/8 B.                                               |
| Sao chậm hơn bài (1) với thông điệp ngắn? | Bài (1) viết cả chế độ bằng asm; đồ án còn init/final/khối cuối bằng C đọc ghi từng byte.                                                      |

**Số cần thuộc:** 3 418 chu kỳ / 2,23 c/B / 52,72× (-O2), 40,90× (-O3); giải mã 3 836 / 47,41×; dài 1,5625 c/B = 25 chu kỳ/khối; 1 826 → 526 → 25; +704 LUT (16,6%) / +11 FF (0,53%); WNS 19,860; A9EC2C35; 34 848 B.

---

## Chương 6 – Kết luận và hướng phát triển (report/Chuong/6_Ket_luan.tex)

**Mạch chương (theo template):** 6.1 Kết luận = kết quả đạt được + hạn chế; 6.2 Hướng phát triển.

**Kết quả (nói được trong 30 giây):** lệnh asconp (1 vòng, trạng thái cố định trong 10 thanh ghi, custom-0) trong CV32E40P, sửa 3 tệp; SoC trên PYNQ-Z2; 3 phiên bản PA0 / PA1-1 / PA1-2; 1089 KAT đúng trên kit; 1536 B: 3 418 chu kỳ = 2,23 c/B = 52,72×; +704 LUT (16,6%) / +11 FF; Fmax không giảm. Bài học: Amdahl (bản 1 chỉ 3,5×).

**4 hạn chế:** (1) KAT ≤ 32 B, thông điệp dài so với PA0 (không phải vectơ chuẩn), AD = 0; (2) init/final/khối cuối còn C → ~1 007 chu kỳ cố định, 64 B thua bài (1); (3) không interlock phần cứng, chỉ dùng qua inline asm; (4) mốc tài nguyên lõi gốc đo ở hệ thống khác (16,6–18,3%), chưa đo công suất, chưa so hướng stateless trên cùng lõi.

**4 hướng phát triển:** (1) asm cho init/final (như bài 1) → giảm phần cố định; (2) interlock phần cứng, nhiều vòng/lệnh (dư timing: Fmax ≈ 49 MHz so với 25 MHz); (3) dùng lại asconp cho Ascon-Hash256 / XOF128 / CXOF128 (cùng hoán vị, SP 800-232); (4) đo lại mốc, đo công suất, AD ≠ 0, cài Cheng (stateless) trên CV32E40P để so.

| Câu hỏi hội đồng               | Trả lời ngắn                                                                                              |
| ------------------------------ | --------------------------------------------------------------------------------------------------------- |
| Hạn chế lớn nhất?              | Thông điệp ngắn: phần cố định ~1 007 chu kỳ còn C → 64 B chỉ 10,92×. Hướng sửa: viết init/final bằng asm. |
| Sao không làm interlock?       | Đơn giản hoá phần cứng; quy tắc nop chỉ tốn ~2 chu kỳ/khối asm. Interlock là hướng phát triển.            |
| Dùng lệnh cho hash được không? | Được: Ascon-Hash256/XOF dùng cùng Ascon-p → không sửa phần cứng, chỉ viết phần mềm.                       |

---

## Tóm tắt (0_3) – thuộc lòng để mở đầu buổi bảo vệ

Vấn đề: Ascon (SP 800-232, 2025) dùng từ 64 bit → CPU 32 bit tốn lệnh. 3 hướng: phần mềm (giới hạn tập lệnh), đồng xử lý (diện tích + truyền dữ liệu), ISE (công trình cũ cho v1.2, ASIC). Chọn ISE vì dùng thẳng tập thanh ghi. Giải pháp: lệnh asconp 1 vòng, trạng thái cố định 10 thanh ghi, sửa decoder/id_stage/regfile; SoC trên PYNQ-Z2; vòng lặp asm. Kết quả: 1089 KAT đúng trên kit; 1536 B 3 418 chu kỳ = 2,23 c/B = 52,72×; +704 LUT (16,6%) / +11 FF; Fmax không giảm; ngang bài (1) với thông điệp dài.

## Sản phẩm chốt MVP (12/12) – 3 thay đổi cần hiểu

1. **Căn lề vòng lặp** (`.balign 4`): lõi nạp lệnh theo word 4 B; nhảy về lệnh 32 bit ở địa chỉ lẻ 2 B → aligner (trạng thái BRANCH_MISALIGNED) chờ word thứ 2 → +1 chu kỳ. 26 → 25 chu kỳ/khối; số đo không còn phụ thuộc thứ tự link.
2. **Kiểm tra thông điệp dài**: CT‖tag của 0/64/256/1024/1536 B so CRC-32 với PA0 trên PC (long_ref_pc.c). Tính SAU mcycle → không đổi số chu kỳ.
3. **Reset đồng bộ**: mạch locked_once + đồng bộ BTN0 chạy bằng clk 25 MHz, reset ra từ 1 FF. Trước đó locked_once chạy 125 MHz → khi khai đủ create_clock, Vivado báo recovery âm trên đường reset → CLR của ~2 300 FF.
   - Recovery = khoảng thời gian tối thiểu từ lúc nhả reset bất đồng bộ đến cạnh clock kế tiếp (giống setup nhưng cho chân reset).

| Câu hỏi hội đồng                              | Trả lời ngắn                                                                       |
| --------------------------------------------- | ---------------------------------------------------------------------------------- |
| 23 lệnh sao tốn 25 chu kỳ?                    | 22 lệnh × 1 + bne nhảy 3 (quyết định ở EX, xoá IF/ID).                             |
| Sao lần đầu ra 26?                            | Đích nhảy lệch 2 B, lệnh 32 bit vắt qua 2 word → thêm 1 lần nạp. `.balign 4` sửa.  |
| Bản mã 1536 B có đúng chuẩn không?            | Trùng CRC-32 với PA0 (đã đúng 1089 KAT) – 2 cài đặt khác nhau cho cùng kết quả.    |
| Không có project Vivado thì dựng lại thế nào? | hw/scripts/build_bitstream.tcl (non-project) – tạo IP, tổng hợp, bitstream + .ltx. |
