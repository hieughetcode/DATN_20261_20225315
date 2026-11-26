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

## 4. Trạng thái hiện tại (cập nhật: 26/11/2026)
- [x] I.1–I.3: project datn_soc, regfile FF (Latch 0), mô phỏng PASS 42, GCC xPack chạy được. Implementation đạt 25 MHz, Fmax ≈ 48,9 MHz – KHÔNG dùng làm mốc (notes/measurements.md)
- [x] Nền 1 (23/11): DDCA Ch.6, mã hoá tay lệnh khớp objdump. Nền 2 (25–26/11): DDCA 7.1–7.5 (single-cycle, multicycle, pipeline, hazard), trả lời đúng 3 câu. Nền 3 (26/11): hiểu Ascon-AEAD128 (state, round pC/pS/pL, 4 giai đoạn) – notes/reading/ascon.md
- [x] Roadmap: quy định tự viết code; mốc 27/12 duyệt bảo vệ; mở rộng bắt buộc; lịch chỉnh theo tốc độ thực tế + sơ đồ mới (26/11). docs/roadmap.md đồng bộ
- [x] Tài liệu trong ref/papers/: p1, p2, p4, p5, p7, SP 800-232, survey (thiếu p3, p6 – chưa cần). Mẫu báo cáo tuần: notes/weekly/2026-12-01.md
- [ ] DDCA 7.6, 7.7+ (thầy yêu cầu đọc hết ch.7, đọc ý chính). Vẽ draw.io 1 round Ascon (để dành cho Chương 2)
- Người học: tự chấm 2/5; ~5 ngày làm/tuần, 6 giờ/ngày; mỗi chủ đề nền ~1 ngày. Hiểu tốt khi có ví dụ số cụ thể / mô hình "tí hon"; cần trả lời NGẮN, thích bản dịch đầy đủ khi dán đoạn sách

## 5. Vấn đề đã biết, chưa xử lý
- Bộ nhớ trong cv32e40p_system_top: dmem bị tổng hợp thành 8192 FF (0 BRAM), cũng là đường găng. 3 nguyên nhân + cách sửa: notes/errors.md. Kế hoạch: RAM dual-port dùng chung (mục 3). Kiểm tra: BRAM > 0, FDRE giảm ~8192.
- Chương trình hiện là 4 lệnh hex viết tay → cần crt0.S, link.ld, luồng GCC → .mem.
- Lịch rất sát: chỉ còn 1 ngày dự phòng (26/12) trước 27/12. Giai đoạn 2 nặng do tự viết Ascon bằng C.
- 2 câu hỏi chờ thầy (KAT, công cụ/IP) → hỏi trong buổi báo cáo 1/12.

## 6. Việc tiếp theo
- T6 27/11: sáng Nền 3+ – tự viết hàm 1 round Ascon-p bằng C, dịch -O2 -S, đếm lệnh theo nhóm → notes/measurements.md. Chiều: bài (1) lượt 1 + 2 → notes/reading/paper1.md.
- T7 28/11: dựng RAM dual-port + thanh ghi kết quả 0x1000_0000 (RTL + XSim); lần theo addi trên dạng sóng.
- CN 29/11: nghỉ / dự phòng.
- T2 30/11: synthesis RAM (BRAM > 0); TỐI: điền notes/weekly/2026-12-01.md.
- T3 1/12: báo cáo thầy (văn bản + nói). crt0.S, link.ld.
- T4–T5 2–3/12: chạy chương trình C đầu tiên (XSim); nháp Chương 1 → M1 (3/12).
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
| Ngày          | Đã làm trong phiên                                                                                                                                                                                                                                         | Kết thúc ở đâu                          |
| ------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------- |
| 21/11 (chiều) | Dọn định dạng notes.md; đối chiếu roadmap ↔ CONTEXT, sửa 6 điểm + sơ đồ kiến trúc + bảng rủi ro; chạy implementation, phân tích đường găng (do dmem dạng FF) và 3 nguyên nhân không suy ra BRAM; người học báo chưa có nền → chèn 3 ngày học nền           | Bắt đầu Nền 1 (DDCA 6.1–6.4) ngày 22/11 |
| 23/11         | Tách notes.md → notes/ (CLAUDE.md chỉ đọc CONTEXT); thầy yêu cầu tự viết code → cập nhật CONTEXT mục 3 + 10 điểm roadmap; học DDCA Ch.6 (lw/sw, logic/shift, gọi hàm, định dạng lệnh); bài tập .insn/objdump đúng; thêm glossary, bảng lệnh trong setup.md | Nền 2 (DDCA 7.3, 7.5) ngày 24/11        |
| 25–26/11      | DDCA 7.1–7.5 (dịch + ghi ddca.md), Nền 2 xong; thầy: duyệt bảo vệ 27/12, mở rộng bắt buộc 2 bậc, hạn quyển 12/1, báo cáo thứ 3 hàng tuần → cập nhật CONTEXT, questions, roadmap (28 thẻ) + vẽ lại sơ đồ lịch theo tốc độ thực tế; Nền 3 Ascon (ví dụ "Ascon tí hon"); mẫu báo cáo tuần | Nền 3+ (hàm round C) sáng 27/11 |
