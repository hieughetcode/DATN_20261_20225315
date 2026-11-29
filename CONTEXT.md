# CONTEXT.md – Bàn giao cho mentor (Claude)

> Đầu phiên Claude chỉ đọc file này; ghi chép chi tiết nằm trong notes/ (xem mục 7).
> Bắt đầu phiên: "Đọc CONTEXT.md, tiếp tục từ mục 'Việc tiếp theo'".
> Cuối mỗi phiên: cập nhật mục 4, 5, 6, 8 rồi commit. Giữ file này ≤ 80 dòng.

## 1. Đề tài
- Tên: Nghiên cứu mở rộng tập lệnh RISC-V tăng tốc thuật toán mã hóa Ascon-AEAD128 trên Kit FPGA
- SV: Lê Hữu Hiếu – 20225315 · GVHD: Nguyễn Kim Khánh · Kỳ 2026.1
- 27/12/2026: THẦY DUYỆT BẢO VỆ – cần demo trên board, thiết kế, số liệu đầy đủ (gồm phần mở rộng), báo cáo nháp. 1/1–12/1/2027: viết quyển báo cáo (hạn chính thức 12/01/2027).
- THỨ 3 HÀNG TUẦN báo cáo thầy: file văn bản + trình bày miệng. Mẫu: notes/weekly/YYYY-MM-DD.md (6 mục + ghi chú nói). Mentor nhắc chuẩn bị từ tối thứ 2.
- Roadmap (Claude Docs): https://claude.ai/artifact/U3NJu1FsPGDH4535vzDVoj · Repo GitHub (private): <điền link>

## 2. Cách làm việc với mentor
- Claude đóng vai mentor: hướng dẫn từng bước, kiểm tra kết quả; KHÔNG tự viết code trừ khi được yêu cầu.
- Mỗi bước gồm: Mục tiêu → Việc cần làm → Xong khi → Gửi gì cho mentor.
- Khi lỗi: gửi nguyên văn dòng ERROR đầu tiên (Tcl Console / Messages), không tóm tắt.

## 3. Quyết định đã chốt
- Mục tiêu số 1: TÁI HIỆN bài (1) Steinegger & Primas, "A Fast and Compact RISC-V Accelerator for Ascon and Friends" (CARDIS 2020, ePrint 2020/1083). MVP 21/12.
- Phương án: PA0 = Ascon-AEAD128 phần mềm thuần; PA1 = tái hiện bài (1). Mở rộng BẮT BUỘC (21–27/12), 2 bậc: (1) mở rộng theo bài báo + tự đánh giá (E1 hazard bằng phần cứng / E2 quét số vòng/lệnh / E3 lệnh sigma bài (2)); (2) xong bậc 1 thì tự nghĩ hướng riêng, so với bài báo.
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
- Board PYNQ-Z2 không phải lúc nào cũng mang theo → mọi việc làm bằng XSim/synthesis trước; gom việc cần board (M2 10/12, M4 21/12). Lịch chỉnh 26/11 theo tốc độ thực tế: M1 3/12, M2 10/12, M3 16/12, M4 21/12, mở rộng 22–25/12, 26/12 dự phòng.

## 4. Trạng thái hiện tại (cập nhật: 29/11/2026)
- [x] I.1–I.3: project datn_soc, regfile FF (Latch 0), mô phỏng PASS 42, GCC xPack chạy được
- [x] Nền 1 (23/11): DDCA Ch.6, mã hoá tay lệnh khớp objdump. Nền 2 (25–26/11): DDCA 7.1–7.5 (single-cycle, multicycle, pipeline, hazard), trả lời đúng 3 câu. Nền 3 (26/11): hiểu Ascon-AEAD128 (state, round pC/pS/pL, 4 giai đoạn) – notes/reading/ascon.md
- [x] Roadmap: quy định tự viết code; mốc 27/12 duyệt bảo vệ; mở rộng bắt buộc; lịch chỉnh theo tốc độ thực tế + sơ đồ mới (26/11). docs/roadmap.md đồng bộ
- [x] Tài liệu trong ref/papers/: p1, p2, p4, p5, p7, SP 800-232, survey (thiếu p3, p6 – chưa cần). Mẫu báo cáo tuần: notes/weekly/2026-12-01.md
- [x] 29/11: DDCA ch.7 xong hết (7.6 HDL, 7.7+ ý chính). Bài (1) đọc toàn bài → notes/reading/paper1.md. Nền 3+: sw/baseline/ascon_round.c, 1 round = 156 lệnh rv32 (notes/measurements.md)
- [x] RAM phần 1: hw/rtl/soc/dp_ram.sv (8192 word, cổng A đọc lệnh, cổng B đọc/ghi byte-enable, theo 3 quy tắc BRAM) + hw/tb/tb_dp_ram.sv → XSim PASS (word, byte, 2 byte)
- [x] RAM phần 2 (29/11): system_top dùng dp_ram (INIT_FILE = sw/test_prog.mem, thêm vào Vivado), giải mã addr[31:28], thanh ghi KQ 0x1000_0000 → tb_cv32e40p_system PASS 42; synthesis BRAM 8, FF 2097, LUT 4319
- [x] MỐC BASELINE post-impl (29/11): LUT 4293, FF 2101, BRAM 8, DSP 5, WNS 18,637 → Fmax ≈ 46,8 MHz; đường găng trong lõi (toán hạng B tầng EX → quyết định rẽ nhánh/stall → CE thanh ghi IF/ID, 90% đi dây). Chi tiết: notes/measurements.md
- [ ] Vẽ draw.io 1 round Ascon (để dành cho Chương 2)
- Người học: tự chấm 2/5; ~5 ngày làm/tuần, 6 giờ/ngày; mỗi chủ đề nền ~1 ngày. Hiểu tốt khi có ví dụ số cụ thể / mô hình "tí hon"; cần trả lời NGẮN, thích bản dịch đầy đủ khi dán đoạn sách

## 5. Vấn đề đã biết, chưa xử lý
- Bản đồ địa chỉ: RAM 0x0000_0000–0x0000_7FFF (word = addr[14:2]); thanh ghi KQ 0x1000_0000 (addr[31:28] = 1). Khi thêm khối Ascon: chạy lại implementation, xem Path 1 có chuyển sang khối Ascon không.
- Chương trình hiện là 4 lệnh hex viết tay (sw/test_prog.mem) → cần crt0.S, link.ld, luồng GCC → firmware.mem.
- Lịch rất sát: chỉ còn 1 ngày dự phòng (26/12). 27–28/11 nghỉ, đã bù bằng ngày 29/11 (8–18h).
- 3 câu hỏi chờ thầy (KAT, công cụ/IP, cách so ASIC ↔ FPGA) → hỏi trong buổi báo cáo 1/12.

## 6. Việc tiếp theo
- T2 30/11: bắt đầu crt0.S, link.ld (mentor hướng dẫn). TỐI: điền notes/weekly/2026-12-01.md (156 lệnh/round; lỗi BRAM đã sửa: BRAM 0 → 8, FF 9109 → 2101; mốc Fmax 46,8 MHz).
- T3 1/12: báo cáo thầy (văn bản + nói). Tiếp crt0.S, link.ld.
- T4–T5 2–3/12: GCC → firmware.mem, chạy chương trình C đầu tiên (XSim); lần theo addi trên dạng sóng; nháp Chương 1 → M1 (3/12).
- Giai đoạn 2 (4–10/12): PA0 tự viết Ascon-AEAD128 bằng C + KAT; VIO lên board; SP 800-232; bài (1) lượt 3 → M2 (10/12).

## 7. Bản đồ ghi chép (mở file khi cần, không đọc hết)
| Khi hỏi về…                                | Mở file                                   |
| ------------------------------------------ | ----------------------------------------- |
| lệnh terminal hay dùng, nguồn mã, lệnh Tcl | notes/setup.md                            |
| lỗi Vivado/GCC đã gặp                      | notes/errors.md                           |
| số liệu LUT/FF/WNS, số chu kỳ              | notes/measurements.md                     |
| thuật ngữ đã học                           | notes/glossary.md                         |
| câu hỏi cho thầy; báo cáo tuần thứ 3       | notes/questions.md; notes/weekly/         |
| DDCA (ISA, pipeline)                       | notes/reading/ddca.md                     |
| bài (1): định dạng lệnh, hazard, số liệu   | notes/reading/paper1.md                   |
| bài (2)                                    | notes/reading/paper2.md                   |
| Ascon, SP 800-232                          | notes/reading/ascon.md                    |
| hôm trước đã làm gì                        | khối ngày cuối trong notes/log/YYYY-MM.md |

Quy tắc ghi: bảng/gạch đầu dòng, không viết đoạn dài; nhật ký mỗi ngày ≤ 10 dòng, tiêu đề `### YYYY-MM-DD`; số liệu chỉ ghi ở measurements.md; lỗi ghi ngay vào errors.md. Mục 8 chỉ giữ 3 phiên gần nhất, phiên cũ hơn chuyển sang notes/log/.

## 8. Nhật ký phiên làm việc với mentor
| Ngày          | Đã làm trong phiên                                                                                                                                                                                                                                                                     | Kết thúc ở đâu                          |
| ------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------- |
| 23/11         | Tách notes.md → notes/ (CLAUDE.md chỉ đọc CONTEXT); thầy yêu cầu tự viết code → cập nhật CONTEXT mục 3 + 10 điểm roadmap; học DDCA Ch.6 (lw/sw, logic/shift, gọi hàm, định dạng lệnh); bài tập .insn/objdump đúng; thêm glossary, bảng lệnh trong setup.md                             | Nền 2 (DDCA 7.3, 7.5) ngày 24/11        |
| 25–26/11      | DDCA 7.1–7.5 (dịch + ghi ddca.md), Nền 2 xong; thầy: duyệt bảo vệ 27/12, mở rộng bắt buộc 2 bậc, hạn quyển 12/1, báo cáo thứ 3 hàng tuần → cập nhật CONTEXT, questions, roadmap (28 thẻ) + vẽ lại sơ đồ lịch theo tốc độ thực tế; Nền 3 Ascon (ví dụ "Ascon tí hon"); mẫu báo cáo tuần | Nền 3+ (hàm round C) sáng 27/11         |
| 29/11         | (27–28/11 nghỉ) Bù cả ngày: đọc toàn bài (1) (dịch, giải thích Fig.1–3, hazard, endianness, Bảng 1–2) → paper1.md; viết ascon_round.c (sửa lỗi x2 ^= ~x2), đếm 156 lệnh/round; DDCA 7.6–7.9 → ddca.md; thiết kế RAM (bản đồ địa chỉ, be, addr[14:2]), viết dp_ram.sv + tb_dp_ram.sv → XSim PASS; RAM phần 2: system_top + test_prog.mem (lui tự mã hoá) → PASS 42, BRAM 8; implementation → MỐC BASELINE Fmax 46,8 MHz, phân tích đường găng | crt0.S/link.ld ngày 30/11 |
