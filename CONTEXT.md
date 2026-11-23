# CONTEXT.md – Bàn giao cho mentor (Claude)

> Đầu phiên Claude chỉ đọc file này; ghi chép chi tiết nằm trong notes/ (xem mục 7).
> Bắt đầu phiên: "Đọc CONTEXT.md, tiếp tục từ mục 'Việc tiếp theo'".
> Cuối mỗi phiên: cập nhật mục 4, 5, 6, 8 rồi commit. Giữ file này ≤ 80 dòng.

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
- Quy định của thầy: mọi mã thêm vào (Ascon bằng C, assembly, RTL khối Ascon-p, sửa decoder/regfile) phải TỰ VIẾT; ascon-c và repo bài (1) chỉ để tham khảo. Lõi CV32E40P được dùng nguyên nhưng phải hiểu. Tự viết Ascon C tốn thêm ~2–3 ngày ở tuần 2.
- Công cụ: Vivado 2026.1 + xPack riscv-none-elf-gcc (C:\tools\riscv\bin, cờ -march=rv32imc_zicsr -mabi=ilp32) + Git/VS Code. Không dùng Vitis, Python, UART.
- Lõi: CV32E40P tag cv32e40p_v1.8.3 (openhwgroup), COREV_PULP=0, COREV_CLUSTER=0, FPU=0, ZFINX=0, NUM_MHPMCOUNTERS=1.
- Register file: cv32e40p_register_file_ff.sv (đã disable bản latch). Clock gate: cho clock đi thẳng (hw/rtl/soc/cv32e40p_fpga_clock_gate.sv).
- Clock CPU: 25 MHz từ clk_wiz_0 (MMCM, 125 MHz chân H16). Part xc7z020clg400-1, chỉ dùng PL.
- Bộ nhớ: 1 RAM dual-port dùng chung lệnh + dữ liệu (~32 KB, byte-enable, $readmemh("firmware.mem")); thanh ghi kết quả tách riêng tại 0x1000_0000 → LED + VIO. Làm trước khi chạy chương trình C đầu tiên (tiền đề M1).
- RTL khối Ascon-p: không tính vào M1; làm sớm nếu dư thời gian (sau buổi đọc SP 800-232), hạn cứng tuần 3.
- Roadmap là kế hoạch (chỉ sửa khi quyết định thay đổi); CONTEXT là trạng thái. Chốt quyết định mới → sửa roadmap ngay trong phiên, xuất lại docs/roadmap.md.
- Thư mục: F:\DATN\{hw/rtl/cv32e40p (gốc, không sửa), hw/rtl/soc, hw/tb, hw/constr, sw/, vivado/ (không commit), ref/, notes/, docs/}. Vivado không copy source vào project.
- Git: tag core_original = lõi gốc chưa sửa. Xem thay đổi: git diff core_original -- hw/rtl/cv32e40p
- Board PYNQ-Z2 không phải lúc nào cũng mang theo → mọi việc làm bằng XSim/synthesis trước; gom việc cần board (M2 6/12, M4 20/12).

## 4. Trạng thái hiện tại (cập nhật: 23/11/2026)
- [x] I.1–I.3: project datn_soc, regfile FF (Latch 0), mô phỏng PASS 42, GCC xPack chạy được. Implementation đạt 25 MHz, Fmax ≈ 48,9 MHz – KHÔNG dùng làm mốc (xem notes/measurements.md)
- [x] Roadmap cập nhật 6 điểm + sơ đồ kiến trúc; docs/roadmap.md đồng bộ. Ghi chép tách thành notes/ (23/11)
- [x] Git: 4 commit (mới nhất "Add roadmap"). Chưa commit: CLAUDE.md, CONTEXT.md, docs/roadmap.md, notes/ (xoá notes.md), sw/
- [ ] Học nền tảng 3 ngày (xem mục 6) – chưa bắt đầu
- [ ] Bài tập: mã hoá tay `addi x5, x0, 42` và `.insn i 0x0B, 3, x0, x0, 0x0F0`, so với objdump
- Người học: tự chấm 2/5 cho SystemVerilog, assembly, C, kiến trúc máy tính; chưa đọc tài liệu/bài báo nào; 6 giờ/ngày; có sách DDCA bản RISC-V

## 5. Vấn đề đã biết, chưa xử lý
- Bộ nhớ trong cv32e40p_system_top: imem/dmem tách 2 không gian cùng địa chỉ 0, dmem bị tổng hợp thành 8192 FF (0 BRAM), cũng là đường găng timing. 3 nguyên nhân + cách sửa: notes/errors.md.
  → Kế hoạch: RAM dual-port dùng chung (mục 3). Kiểm tra: BRAM > 0, FDRE giảm ~8192.
- Chương trình hiện là 4 lệnh hex viết tay → cần crt0.S, link.ld, luồng GCC → .mem.
- Thiếu kiến thức nền (ISA, pipeline, Ascon) → học nền 3 ngày trước khi đọc bài (1). Mentor giải thích thuật ngữ bằng lời đơn giản.
- Lịch tuần 1 lùi khoảng 2 ngày do học nền → M1 có thể trễ sang 1/12; việc "danh sách thay đổi RTL của bài (1)" và SP 800-232 dời sang đầu tuần 2.

## 6. Việc tiếp theo
- CN 22/11 – Nền 1: DDCA 6.1–6.4 (thanh ghi, định dạng lệnh R/I/S/B/U/J). Mã hoá tay addi x5,x0,42 và .insn 0x0F0, kiểm tra bằng objdump (sw/insn_test.S). Ghi vào notes/reading/ddca.md và notes/glossary.md. Trả lời 3 câu: x0 khác gì; vì sao imm 12 bit; opcode ở đâu, dùng làm gì.
- T2 23/11 – Nền 2: DDCA 7.5 (pipeline, hazard).
- T3 24/11 – Nền 3: Ascon ở mức ý tưởng (ascon.iaik.tugraz.at: AEAD, state 320 bit, hoán vị).
- T4 25/11: đọc bài (1) lượt 1 + 2 (abstract, hình, bảng; phần thiết kế, định dạng lệnh, ràng buộc hazard → notes/reading/paper1.md).
- T5 26/11: mục C – lần theo lệnh addi qua từng tầng trong dạng sóng XSim.
- T6–T7 27–28/11: dựng RAM dual-port + thanh ghi kết quả; synthesis kiểm tra BRAM > 0.
- CN 29/11 – T2 1/12: crt0.S, link.ld, chạy chương trình C đầu tiên (XSim); nháp Chương 1. → Mốc M1 (mục tiêu 29/11, chấp nhận 1/12).
- Đầu tuần 2: SP 800-232 (Ascon-p, Ascon-AEAD128, khác biệt v1.2); bài (1) lượt 3 – đối chiếu repo hw_core, lập danh sách thay đổi RTL.

## 7. Bản đồ ghi chép (mở file khi cần, không đọc hết)
| Khi hỏi về… | Mở file |
|---|---|
| lệnh terminal hay dùng, nguồn mã, lệnh Tcl | notes/setup.md |
| lỗi Vivado/GCC đã gặp | notes/errors.md |
| số liệu LUT/FF/WNS, số chu kỳ | notes/measurements.md |
| thuật ngữ đã học | notes/glossary.md |
| câu hỏi cho thầy | notes/questions.md |
| DDCA (ISA, pipeline) | notes/reading/ddca.md |
| bài (1): định dạng lệnh, hazard, số liệu | notes/reading/paper1.md |
| bài (2) | notes/reading/paper2.md |
| Ascon, SP 800-232 | notes/reading/ascon.md |
| hôm trước đã làm gì | khối ngày cuối trong notes/log/YYYY-MM.md |

Quy tắc ghi: bảng/gạch đầu dòng, không viết đoạn dài; nhật ký mỗi ngày ≤ 10 dòng, tiêu đề `### YYYY-MM-DD`; số liệu chỉ ghi ở measurements.md; lỗi ghi ngay vào errors.md. Mục 8 chỉ giữ 3 phiên gần nhất, phiên cũ hơn chuyển sang notes/log/.

## 8. Nhật ký phiên làm việc với mentor
| Ngày | Đã làm trong phiên | Kết thúc ở đâu |
|---|---|---|
| 21/11 (sáng) | Lập roadmap; chọn hướng tái hiện bài (1); review project cũ (phát hiện regfile latch, bộ nhớ FF); chuyển sang F:\DATN; Git; cài GCC | Bài tập mã hoá .insn 0x0F0 |
| 21/11 (chiều) | Dọn định dạng notes.md; đối chiếu roadmap ↔ CONTEXT, sửa 6 điểm + sơ đồ kiến trúc + bảng rủi ro; chạy implementation, phân tích đường găng (do dmem dạng FF) và 3 nguyên nhân không suy ra BRAM; người học báo chưa có nền → chèn 3 ngày học nền | Bắt đầu Nền 1 (DDCA 6.1–6.4) ngày 22/11 |
