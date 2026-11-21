# CONTEXT.md – Bàn giao cho mentor (Claude)

> Mỗi khi bắt đầu một phiên làm việc mới với Claude: đính kèm file này + notes.md,
> rồi nói: "Đọc CONTEXT.md, tiếp tục từ mục 'Việc tiếp theo'".
> Cuối mỗi phiên: cập nhật mục 4, 5, 6, 8 rồi commit.

## 1. Đề tài
- Tên: Nghiên cứu mở rộng tập lệnh RISC-V tăng tốc thuật toán mã hóa Ascon-AEAD128 trên Kit FPGA
- SV: Lê Hữu Hiếu – 20225315 · GVHD: Nguyễn Kim Khánh · Kỳ 2026.1
- Hạn tự đặt: 31/12/2026 · Hạn chính thức: 12/01/2027
- Roadmap (Claude Docs): https://claude.ai/artifact/U3NJu1FsPGDH4535vzDVoj
- Repo GitHub (private): <điền link>

## 2. Cách làm việc với mentor
- Claude đóng vai mentor: hướng dẫn từng bước, kiểm tra kết quả; KHÔNG tự viết code trừ khi được yêu cầu.
- Mỗi bước gồm: Mục tiêu → Việc cần làm → Xong khi → Gửi gì cho mentor.
- Khi lỗi: gửi nguyên văn dòng ERROR đầu tiên (Tcl Console / Messages), không tóm tắt.

## 3. Quyết định đã chốt
- Mục tiêu số 1: TÁI HIỆN bài (1) Steinegger & Primas, "A Fast and Compact RISC-V Accelerator for Ascon and Friends" (CARDIS 2020, ePrint 2020/1083). Tự mở rộng lệnh chỉ làm sau MVP (20/12).
- Phương án: PA0 = Ascon-AEAD128 phần mềm thuần; PA1 = tái hiện bài (1); mở rộng chọn 1 trong E1 (hazard bằng phần cứng), E2 (quét số vòng/lệnh trên FPGA), E3 (lệnh sigma của bài (2) trên cùng lõi).
- Công cụ: Vivado 2026.1 + xPack riscv-none-elf-gcc (C:\tools\riscv\bin) + Git/VS Code. Không dùng Vitis, Python, UART.
- Lõi: CV32E40P tag cv32e40p_v1.8.3 (openhwgroup), COREV_PULP=0, COREV_CLUSTER=0, FPU=0, ZFINX=0, NUM_MHPMCOUNTERS=1.
- Register file: cv32e40p_register_file_ff.sv (đã disable bản latch). Clock gate: cho clock đi thẳng (hw/rtl/soc/cv32e40p_fpga_clock_gate.sv).
- Clock CPU: 25 MHz từ clk_wiz_0 (MMCM, 125 MHz chân H16). Part xc7z020clg400-1, chỉ dùng PL.
- Cờ GCC: -march=rv32imc_zicsr -mabi=ilp32.
- Thư mục: F:\DATN\{hw/rtl/cv32e40p (gốc, không sửa), hw/rtl/soc, hw/tb, hw/constr, sw/, vivado/ (không commit), ref/, notes.md}. Vivado không copy source vào project.
- Git: tag core_original = lõi gốc chưa sửa. Xem thay đổi: git diff core_original -- hw/rtl/cv32e40p
- Board PYNQ-Z2 không phải lúc nào cũng mang theo → mọi việc làm bằng XSim/synthesis trước; gom việc cần board (M2 6/12, M4 20/12).

## 4. Trạng thái hiện tại (cập nhật: 21/11/2026)
- [x] I.1 Sắp xếp thư mục, project mới F:\DATN\vivado\datn_soc
- [x] I.2 Regfile FF – Synthesis: LUT 5353, FF 9109, Latch 0, BRAM 0, DSP 5 (chương trình cố định → số liệu chưa dùng làm mốc)
- [x] Mô phỏng: PASS result_o = 42, $finish tại 5046 ns
- [x] Git + GitHub private, 2 commit
- [x] I.3 Cài GCC xPack, biên dịch thử test.c OK (csrr a0,mcycle = 0xb0002573)
- [ ] Bài tập mục A: tự mã hoá `.insn i 0x0B, 3, x0, x0, 0x0F0` rồi so với objdump

## 5. Vấn đề đã biết, chưa xử lý
- Bộ nhớ trong cv32e40p_system_top: imem/dmem mỗi bên 256 từ, tách 2 không gian cùng địa chỉ 0, bị tổng hợp thành FF (0 BRAM) vì result_o đọc thẳng dmem[16].
  → Kế hoạch: 1 RAM dual-port dùng chung ~32 KB, byte-enable, $readmemh("firmware.mem"); thanh ghi kết quả tách riêng (vd 0x1000_0000) → LED + VIO.
- Chương trình hiện là 4 lệnh hex viết tay → cần crt0.S, link.ld, luồng GCC → .mem.
- Chưa trả lời mentor: mức tự tin (1–5) với SystemVerilog / assembly RISC-V / C bare-metal; số giờ/ngày dành cho ĐATN.

## 6. Việc tiếp theo
- CN 22/11: đọc bài (1) lượt 1 (abstract, hình, bảng kết quả) và lượt 2 (phần thiết kế, vẽ lại sơ đồ, ghi định dạng lệnh + ràng buộc hazard vào notes.md mục 5).
- T2 23/11: mục A (định dạng lệnh, opcode, ABI) + B (pipeline, hazard – DDCA Ch.6–7).
- T3 24/11: mục C – lần theo lệnh addi qua từng tầng trong dạng sóng XSim.
- T4 25/11: mục D – SP 800-232 (Ascon-p, Ascon-AEAD128, khác biệt với v1.2).
- T5 26/11: bài (1) lượt 3 – đối chiếu repo hw_core, lập danh sách thay đổi RTL.
- T6–CN 27–29/11: mục E (crt0, link.ld), chạy chương trình C đầu tiên, nháp Chương 1. → Mốc M1 (29/11).

## 7. Tóm tắt kỹ thuật cần nhớ
- Bài (1): lệnh I-type, opcode custom-0 0x0B, funct3 = 3; rd, rs1 không dùng. Immediate: bit 11 đảo endian, bit 10–8 số vòng, bit 7–0 hằng số vòng. State 320 bit nằm cố định ở x12–x17, x28–x31 (a2–a7, t3–t6). Không thêm cổng regfile, mux 10 thanh ghi. 1 vòng/chu kỳ, tổ hợp. Hazard: lệnh ngay trước không được ghi thanh ghi state; load vào state phải cách ≥ 2 lệnh. Lõi gốc RI5CY commit 528ddd4. ASIC 65 nm, 50 MHz: lõi 45,6 kGE, thêm 4,7 kGE. Ascon-128 v1.2: 15 chu kỳ/khối mã hóa, ~2,1 cycles/byte @1536 B, ~50× so với C -O3. Repo: github.com/Steinegger/riscv_asconp_accelerator (hw_core, sw).
- Bài (2) Cheng et al. TCHES 2023: stateless, 2 lệnh sigma (lo/hi), S-box phần mềm; Rocket, Kintex-7, Vivado 2019.1, 50 MHz; +~470 LUT; Ascon-p6 700 → 280 chu kỳ; AEAD 1024 B 228119 → 118500 chu kỳ. Repo: github.com/scarv/lwise.
- Ascon-AEAD128 (NIST SP 800-232, 8/2025): little-endian, IV 0x00001000808C0001, rate 128 bit, p12 / p8, key/nonce/tag 128 bit. KAT: ascon-c, asconaead128, LWC_AEAD_KAT_128_128.txt.

## 8. Nhật ký phiên làm việc với mentor
| Ngày | Đã làm trong phiên | Kết thúc ở đâu |
|---|---|---|
| 21/11 | Lập roadmap; chọn hướng tái hiện bài (1); review project cũ (phát hiện regfile latch, bộ nhớ FF); chuyển sang F:\DATN; Git; cài GCC | Bài tập mã hoá .insn 0x0F0 |
