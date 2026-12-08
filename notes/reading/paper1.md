# Bài (1) – Steinegger & Primas, CARDIS 2020

"A Fast and Compact RISC-V Accelerator for Ascon and Friends" (ePrint 2020/1083).
Repo: github.com/Steinegger/riscv_asconp_accelerator (hw_core, sw).

## Tóm tắt kỹ thuật (mentor ghi sẵn – đối chiếu khi đọc)
- Lệnh I-type, opcode custom-0 0x0B, funct3 = 3; rd, rs1 không dùng.
- Immediate: bit 11 đảo endian, bit 10–8 số vòng, bit 7–0 hằng số vòng.
- State 320 bit nằm cố định ở x12–x17, x28–x31 (a2–a7, t3–t6). Không thêm cổng regfile, mux 10 thanh ghi.
- 1 vòng/chu kỳ, tổ hợp.
- Hazard: lệnh ngay trước không được ghi thanh ghi state; load vào state phải cách ≥ 2 lệnh.
- Lõi gốc RI5CY commit 528ddd4. ASIC 65 nm, 50 MHz: lõi 45,6 kGE, thêm 4,7 kGE.
- Ascon-128 v1.2: 15 chu kỳ/khối mã hóa, ~2,1 cycles/byte @1536 B, ~50× so với C -O3.

## Ghi chép của mình

### Abstract
- Ascon-p = core building block của Ascon (thắng CAESAR, hạng mục lightweight). Isap = AEAD scheme khác cũng dựng từ Ascon-p, chuyên chống implementation attack (DPA, DFA, SFA, SIFA) ở mức mode
- → Ascon-p dùng được cho nhiều việc: authenticated encryption, hashing, sinh số giả ngẫu nhiên, có/không cần implementation security
- Bài làm: Ascon-p thành instruction extension cho RISC-V, tightly coupled với register file → KHÔNG cần thanh ghi chuyên dụng; chỉ 1 lệnh
- Kết quả: ~2 cycles/byte (Ascon AEAD/hash), ~4 cycles/byte nếu cần chống fault attack/power analysis (Isap)
- Diện tích thêm: 4,7 kGE ≈ 1/2 co-processor Ascon chuyên dụng; dễ tích hợp vào Cortex-M hoặc RISC-V 32 bit
- Keywords: authenticated encryption, ascon, isap, hardware acceleration, risc-v, ri5cy, cv32e40p, side-channels, fault attacks, leakage resilience (có cả "cv32e40p" → tác giả xác định kỹ thuật áp dụng được cho CV32E40P)

### 1. Introduction
- Động lực: implementation attack (fault attack, power analysis) là mối đe doạ lớn; countermeasure thuật toán: masking (chống power analysis), redundancy (chống fault attack: DFA, SFA)
- NIST LWC muốn scheme thêm countermeasure với chi phí thấp; Isap, DryGASCON đảm bảo ở mức mode; Isap dựng trực tiếp từ Ascon-p
- → Tăng tốc Ascon-p = tăng tốc cả Ascon lẫn Isap
- Đóng góp:
  1. Instruction extension cho Ascon-p, tích hợp chặt vào register file, chi phí thấp; chọn có/không bảo vệ chỉ bằng đổi AEAD mode trong phần mềm
  2. Proof of concept trên RI5CY 32 bit: ~4,7 kGE (≈ 1/2 co-processor)
  3. Viết assembly các mode Ascon/Isap dùng lệnh mới; benchmark AEAD, hashing, PRNG → speed-up 50–80 lần so với phần mềm thuần
  4. Phân tích implementation security của Isap (ngoài phạm vi đề tài)
- Mã nguồn: github.com/Steinegger/riscv_asconp_accelerator (chỉ tham khảo – quy định tự viết)
- Bố cục bài & mức đọc cho đề tài:
  | Mục | Nội dung                                                               | Mức đọc            |
  | --- | ---------------------------------------------------------------------- | ------------------ |
  | 2   | Nền: RISC-V, RI5CY, Ascon, Isap                                        | Nhanh, bỏ Isap     |
  | 3   | Thiết kế bộ tăng tốc, giao diện phần mềm, sửa RI5CY, số liệu phần cứng | ⭐ Kỹ nhất          |
  | 4   | Benchmark hashing, PRNG, AEAD                                          | ⭐ Lấy bảng số liệu |
  | 5   | Implementation security của Isap                                       | Bỏ qua             |
  | 6   | Kết luận (future work → gợi ý mở rộng)                                 | Nhanh              |
- Thuật ngữ: kGE = diện tích ASIC tính theo số cổng NAND2 tương đương (FPGA → so % LUT tăng); tightly coupled = gắn vào lõi qua lệnh mới (≠ co-processor qua bus)

### 3. Hardware Acceleration for Ascon-p (⭐ phần tái hiện)
- 5 ý chính:
  1. Không làm co-processor (tốn thanh ghi riêng, tốn chu kỳ chuyển dữ liệu, kém linh hoạt) → dùng luôn register file chứa state, chỉ thêm mạch tổ hợp 1 round; mode AEAD viết bằng phần mềm
  2. Lệnh I-type: opcode 0x0B (custom-0), funct3 = 3, rd = rs1 = 0; imm[11] endianness, imm[10:8] ROUNDS, imm[7:0] round constant → mã = 0x___0300B (___ = imm), vd imm 0x0F0 → 0x0F00300B
  3. State cố định ở 10 thanh ghi (thanh ghi tuỳ ý → thêm nhiều cổng regfile, rất tốn):
     | Word (lane) | Thanh ghi       | Vai trò  |
     | ----------- | --------------- | -------- |
     | S0          | x12‖x13 (a2,a3) | rate     |
     | S1          | x14‖x15 (a4,a5) | rate     |
     | S2          | x16‖x17 (a6,a7) | capacity |
     | S3          | x28‖x29 (t3,t4) | capacity |
     | S4          | x30‖x31 (t5,t6) | capacity |
     - Đều là caller-saved → hàm assembly gọi từ C không phải cất/khôi phục; mặt trái: gọi hàm khác giữa chừng có thể ghi đè state → để cả quá trình mã hoá trong 1 hàm assembly
  4. Sửa phần cứng (giống ví dụ jal trong DDCA 7.3): decoder thêm 1 "hàng" cho 0x0B/funct3=3 → bật tín hiệu Ascon; mỗi thanh ghi trong 10 thanh ghi thêm mux (Write Port hay khối Ascon); khối Ascon-p (tổ hợp) đặt ở tầng ID (Fig.1)
  5. Kết quả: +4,2 kGE khối Ascon + 0,5 kGE mux/decoder ≈ +10% so với lõi 45,6 kGE; ≈ 1/2 co-processor (7,1–9,4 kGE)
- Pipeline RI5CY/CV32E40P: 4 tầng IF–ID–EX–WB, không có MEM riêng: EX gửi địa chỉ (ALU → Data Interface), WB nhận dữ liệu (RAM → LSU → RegFile)
- Endianness: Ascon v1.2 big-endian ≠ RISC-V little-endian → bit 11 cho khối Ascon tự đảo byte (gần như miễn phí: chỉ đổi thứ tự dây). ⚠️ Ascon-AEAD128 (SP 800-232) đã là little-endian → có thể không cần đảo nữa → điểm khác biệt khi port, kiểm tra ở tuần 2
- Hazard (giống RAW của DDCA 7.5): khối Ascon đọc thẳng 10 thanh ghi ở tầng ID, KHÔNG qua forwarding →
  - Lệnh ALU ghi state không được đứng ngay trước asconp (ghi xong cuối EX, asconp đọc ở ID cùng chu kỳ → giá trị cũ) → cách ≥ 1 lệnh
  - lw vào state: dữ liệu về ở WB → cách ≥ 2 lệnh
  - Giải pháp phần cứng (= hướng E1): stall tối đa 2 chu kỳ, hoặc forwarding vào khối Ascon (tốn mạch)
- Ghép lệnh vào thuật toán: lệnh Ascon-p chỉ "xay 1 round"; nạp/XOR/lấy C vẫn dùng lw/xor/sw. p[12] = 12 lệnh (RC F0, E1, D2, C3, B4, A5, 96, 87, 78, 69, 5A, 4B); p[8] = 8 lệnh (B4 … 4B). Đặt 1 lệnh khác (vd sw) giữa lệnh ghi state và asconp
- 3.3 Hardware Metrics (ASIC – phần lớn thuật ngữ không dùng cho FPGA):
  | Bài (1) – ASIC       | Tương đương trong đề tài (FPGA)  |
  | -------------------- | -------------------------------- |
  | Cadence RTL Compiler | Vivado Synthesis                 |
  | NanoRoute            | Vivado Implementation            |
  | umc065LL (65 nm)     | Zynq-7020 (PYNQ-Z2)              |
  | SRAM macro 64 kbit   | BRAM (RAM dual-port)             |
  | Arbitration module   | Không cần (RAM dual-port)        |
  | ungroup-ok = false   | report_utilization -hierarchical |
  | kGE                  | LUT, FF                          |
  - Lõi RI5CY commit 528ddd4, 50 MHz, tắt FPU
  - Đường găng: thử 1–6 round/lệnh ở 50 MHz (20 ns) → đều đạt timing; diện tích tăng tuyến tính (6 round: khối Ascon 24,7 kGE, lõi 70,8 kGE) → suy ngược 1 round ≤ 20/6 ≈ 3,3 ns → ~300 MHz (ước lượng gián tiếp, không đo trực tiếp)
  - 💡 Hướng E2: làm lại thí nghiệm 1/2/3/6 round/lệnh trên FPGA, đo Fmax thật (WNS) + LUT
- Bảng 1 (kGE): RI5CY base 45,6 · This work 4,2 (+0,5 tích hợp) · Ascon co-processor 7,1 / 9,4 · Isap co-processor ≤ 12,8
- So sánh ASIC ↔ FPGA (cho Chương 4): so được cycles/byte, speedup, % tài nguyên tăng; KHÔNG so kGE ↔ LUT, MHz ↔ MHz. Báo cáo: nêu rõ ở phần phương pháp, bảng có cột "Nền tảng"; bài (2) đo trên FPGA (Kintex-7) → mốc so cùng loại

### 4. Performance Evaluation (⭐ số liệu đối chiếu)
- 4.1 Ascon-128 (v1.2), accelerator 1 round/chu kỳ, code viết bằng assembly để state luôn ở x12–x17, x28–x31
- Điều kiện đo: 0 byte associated data; message 64 B, 1536 B, "long"; so với C tối ưu của nhóm Ascon (-O3, -Os); đo cả binary size
- Code 1 – vòng lặp mã hoá (rate 64 bit = 8 byte, p[6]):
  ```asm
  lw t1,0(t0) ; lw s1,4(t0)      # nạp 8 byte P (t0 = con trỏ P)
  xor a2,a2,t1 ; xor a3,a3,s1    # XOR vào cửa sổ S0
  sw a2,0(s8) ; sw a3,4(s8)      # cửa sổ = C → cất (s8 = con trỏ C)
  ASCON-P(RC) × 6                # p[6]
  addi t0,t0,8 ; addi s8,s8,8 ; bgeu t2,t0,loop
  ```
  - 2 lw + 2 xor + 2 sw + 6 Ascon-p + 2 addi + 1 nhánh = 15 chu kỳ / 8 byte ≈ 1,9 cycles/byte ("15 cycles/block")
  - Sắp lệnh né hazard: lw cách xor dùng nó 1 lệnh; sw chen giữa xor (ghi state) và ASCON-P
- Code 2 – absorb của hash: không có sw, 12 round → 18 chu kỳ / 8 byte
- Bảng 2 (cycles/byte; phần Ascon):
  | Bản                  | 64 B  | 1536 B | long  | Binary (B) |
  | -------------------- | ----- | ------ | ----- | ---------- |
  | Ascon-C (-O3)        | 164,3 | 110,6  | 108,3 | 11 716     |
  | Ascon-C (-Os)        | 269,7 | 187,1  | 183,5 | 2 104      |
  | Ascon-ASM + HW-A     | 4,2   | 2,2    | 2,1   | 888        |
  | AsconHash-C (-O3)    | 306,9 | 208,0  | 203,8 | 20 244     |
  | AsconHash-C (-Os)    | 423,3 | 268,0  | 261,3 | 1 528      |
  | AsconHash-ASM + HW-A | 4,6   | 2,6    | 2,5   | 484        |
  | AsconXOF-ASM + HW-A  | 4,0   | 2,3    | 2,3   | 484        |
  - Speedup: AEAD 108,3/2,1 ≈ 50×; hash 203,8/2,5 ≈ 80×; binary nhỏ hơn cả C -Os
  - Message ngắn chậm hơn vì Init/Final (p[12]) chiếm tỉ lệ lớn
- 4.2 Isap (ngoài phạm vi): re-keying ~1 600 chu kỳ; message dài 4,2–5,0 cycles/byte (≈ 2× Ascon)
- 🔑 Cho đề tài:
  1. Đo giống bài để so được: 0 byte A; 64 B, 1536 B, dài; C với -O3 và -Os; binary size (riscv-none-elf-size)
  2. Dự đoán PA1 (Ascon-AEAD128: rate 16 byte, p[8]): 4 lw + 4 xor + 4 sw + 8 Ascon-p + 3 lệnh vòng lặp ≈ 23 chu kỳ / 16 B ≈ 1,4 cycles/byte (chưa tính stall bộ nhớ CV32E40P) → con số mục tiêu
  3. Bài so với C tối ưu của nhóm Ascon; đề tài so với C tự viết → ghi rõ trong báo cáo

### Tổng hợp
- Bài toán: tăng tốc Ascon-p (dùng chung cho Ascon, Isap, hash, PRNG) trên CPU nhúng với chi phí thấp
- Ý tưởng chính: 1 lệnh Ascon-p đọc/ghi thẳng state trong register file (không thêm thanh ghi)
- Định dạng lệnh: I-type, opcode 0x0B, funct3 = 3, imm = endian | rounds | round constant, rd = rs1 = 0 → 0x___0300B
- Ràng buộc / hạn chế: state cố định 10 thanh ghi; không forwarding vào khối Ascon → lệnh ALU ghi state cách ≥ 1 lệnh, lw cách ≥ 2 lệnh; số liệu trên ASIC (kGE)
- Số liệu để đối chiếu: +4,7 kGE (~10% lõi 45,6 kGE); 15 chu kỳ/block (Ascon-128 v1.2); 2,1 cycles/byte (long), 2,2 @1536 B; speedup ~50× (AEAD), ~80× (hash)
- Câu hỏi còn chưa hiểu:
  - ~~Trường ROUNDS mã hoá thế nào?~~ → ĐÃ RÕ (07/12, đọc RTL): instr[30:28] = số round − 1 (000 = 1 round, 111 = 8 round); phần cứng tự suy hằng số các round sau (xem mục RTL bên dưới).
  - Với Ascon-AEAD128 little-endian, bit 11 (endianness) còn cần không? → Trong commit f55af14 bit này KHÔNG được decode; đảo byte là tham số cố định SWAP_ENDIANESS = 1 (cho v1.2 big-endian). SP 800-232 little-endian → có lẽ đặt 0 (kiểm chứng ở PA1).

### RTL bài (1) đã sửa – commit f55af14 "added ascon-p instruction" (mentor nháp 07/12, mình đọc lại)
Repo: ref/repos/hw_core (lõi RI5CY, tên file `riscv_*`). 13 file, +651/−111; 8 file RTL thật, 5 file phụ (.gitignore, .gitmodules, fpnew, sim_clock_gate, register_file_test_wrap) bỏ qua.

| File                                   | +/−  | Sửa gì                                                                                                                                                                                                                                                                                            | Ứng với CV32E40P của mình                                              |
| -------------------------------------- | ---- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------- |
| `include/riscv_ascon_defines.sv` (MỚI) | +80  | Package: kiểu `ascon_state_t` (5 lane × {x_hi, x_low} 32 bit = 320 bit), `ascon_meta_t` {rounds 3 bit, roundconstant 8 bit}, bảng 10 thanh ghi state, macro xoay và đảo byte                                                                                                                      | file mới trong include/                                                |
| `include/riscv_defines.sv`             | 13   | Thêm `OPCODE_ASCON = 7'h0b` (TRÙNG `OPCODE_LOAD_POST` của PULP) + chú thích custom-0..3                                                                                                                                                                                                           | `cv32e40p_pkg.sv`: dùng sẵn `OPCODE_CUSTOM_0` (PULP tắt → không trùng) |
| `riscv_decoder.sv`                     | 120  | Nhận opcode 0x0b + funct3 011 (mượn mã `ld` RV64) → bật `ascon_instruction_ex_o`, tách rounds = [30:28], roundconstant = [27:20]. Phần lớn diff chỉ là thụt lề (code load cũ bọc vào `else`)                                                                                                      | `cv32e40p_decoder.sv`: thêm nhánh riêng, gọn hơn                       |
| `riscv_register_file.sv`               | 112  | ⭐ Thêm cổng ĐỌC 320 bit (luôn nối 10 thanh ghi) + cổng GHI 320 bit; 10 thanh ghi state ưu tiên ghi Ascon trước cổng a/b. Thanh ghi thường không đổi                                                                                                                                               | `cv32e40p_register_file_ff.sv`                                         |
| `riscv_ascon.sv` (MỚI)                 | +244 | ⭐ Khối tính: TỔ HỢP hoàn toàn (không clock), `update_done = instruction_en` → 1 chu kỳ/lệnh. Trải phẳng `UNROLLED_ROUNDS` round nối tiếp; mux chọn đầu ra sau rounds+1 round. Hằng số round r: nửa cao = rc[7:4] − r, byte = {nửa cao, ~nửa cao} (F0 → E1 → D2…). Tuỳ chọn đảo byte mỗi thanh ghi | khối mới trong EX                                                      |
| `riscv_ex_stage.sv`                    | 47   | Thêm 4 tham số (ASCON_INSTR, UNROLLED_ROUNDS, SWAP_ENDIANESS, INTERMEDIATE_MULTIPLEXER) + 5 cổng; đặt `riscv_ascon` trong `generate if (ASCON_INSTR)` (như FPU)                                                                                                                                   | `cv32e40p_ex_stage.sv`                                                 |
| `riscv_id_stage.sv`                    | 27   | Chỉ chuyển dây: meta + cờ từ decoder → EX; state đọc từ regfile → EX; state mới từ EX → cổng ghi regfile                                                                                                                                                                                          | `cv32e40p_id_stage.sv`                                                 |
| `riscv_core.sv`                        | 40   | Khai báo 5 dây nội bộ, nối id_stage ↔ ex_stage, truyền 4 tham số xuống                                                                                                                                                                                                                            | `cv32e40p_core.sv`                                                     |

- 10 thanh ghi state (bitmap trong code): x0 = a2:a3, x1 = a4:a5, x2 = a6:a7, x3 = t3:t4, x4 = t5:t6 (mem[12..17], mem[28..31]; hi trước, low sau).
- Luồng 1 lệnh: decoder bật cờ → regfile đưa 320 bit → riscv_ascon tính (tổ hợp) → ghi lại 320 bit cùng lúc.
- ⚠ Nhận xét cần kiểm chứng: id_stage nối thẳng cờ decoder sang EX, KHÔNG thấy thanh ghi ID/EX → đường tổ hợp regfile → Ascon → regfile dài → ảnh hưởng Fmax (đo ở PA1).
- Sửa 4 khối đúng như dự đoán (Lớp 0): pkg → decoder (ID) → EX + register file.
