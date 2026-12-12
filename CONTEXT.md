# CONTEXT.md – Bàn giao cho mentor (Claude)

> Đầu phiên Claude chỉ đọc file này; chi tiết trong notes/ (mục 7). Cuối phiên cập nhật mục 4, 5, 6, 8 rồi commit.
> Giới hạn: ≤ 80 dòng VÀ ≤ 6 KB; mỗi gạch đầu dòng ≤ 2 dòng; số liệu chi tiết để ở notes/measurements.md.

## 1. Đề tài
- Mở rộng tập lệnh RISC-V tăng tốc Ascon-AEAD128 trên Kit FPGA · Lê Hữu Hiếu 20225315 · GVHD Nguyễn Kim Khánh · 2026.1
- 27/12/2026: THẦY DUYỆT BẢO VỆ (demo board, thiết kế, số liệu đầy đủ gồm mở rộng, báo cáo nháp). 1/1–12/1/2027 viết quyển (hạn 12/1).
- THỨ 3 hàng tuần báo cáo thầy (văn bản + nói), mẫu notes/weekly/. Mentor nhắc chuẩn bị từ tối thứ 2.
- Roadmap: https://claude.ai/artifact/U3NJu1FsPGDH4535vzDVoj · Repo: https://github.com/hieughetcode/DATN_20261_20225315

## 2. Cách làm việc
- Mentor hướng dẫn từng bước: Mục tiêu → Việc cần làm → Xong khi → Gửi gì. Lỗi: gửi nguyên văn dòng ERROR đầu tiên.

## 3. Quyết định đã chốt
- Tái hiện bài (1) Steinegger & Primas, CARDIS 2020 (ePrint 2020/1083). PA0 = C thuần; PA1 = lệnh Ascon-p của bài (1). MVP 21/12.
- Chốt 09/12 MỨC CAO: MVP + E2 (quét số round/lệnh) + E1 (hazard phần cứng). Điểm rẽ T6 18/12: PA1 chưa đúng 1089 KAT trên kit → bỏ E1. Quyển hoàn chỉnh 27/12–12/1.
- Thầy: mọi mã (C, asm, RTL) phải TỰ VIẾT, mã có sẵn chỉ tham khảo; lõi CV32E40P dùng nguyên nhưng phải hiểu TOÀN BỘ code (1/12).
- Công cụ: Vivado 2026.1, xPack GCC (-march=rv32imc_zicsr -mabi=ilp32), Git/VS Code. Không Vitis/Python/UART.
- Lõi CV32E40P v1.8.3, COREV_PULP=0, FPU=0, NUM_MHPMCOUNTERS=1, regfile FF, clock gate đi thẳng. Clock 25 MHz (clk_wiz_0), xc7z020clg400-1, chỉ PL.
- Bộ nhớ: dp_ram 32 KB (RAM 0x0000_0000–0x0000_7FFF, word = addr[14:2]); thanh ghi KQ 0x1000_0000 (addr[31:28] = 1) → LED + VIO.
- So sánh với bài (1) (ASIC): chỉ dùng chu kỳ, cycles/byte, speedup, % tài nguyên tăng; không so kGE ↔ LUT. Fmax tính từ WNS. Thầy đồng ý 1/12; được dùng KAT chuẩn, GCC, IP Vivado (VIO, clk_wiz).
- Roadmap = kế hoạch (sửa khi quyết định đổi, rồi xuất lại docs/roadmap.md); CONTEXT = trạng thái.
- Thư mục: hw/{rtl/cv32e40p (gốc, KHÔNG sửa, tag core_original), rtl/soc, tb, constr}; sw/{common, tests, baseline (PA0), asconp (PA1), build (không commit)}; notes/; docs/; ref/; vivado/ (không commit).
- Lịch: M1 3/12 · M2 10/12 · M3 16/12 · M4 21/12 (MVP) · mở rộng 22–25/12 · 26/12 dự phòng · 27/12 duyệt BV.

## 4. Trạng thái hiện tại (cập nhật: 09/12/2026)
- [x] Học nền DDCA 6–7, Ascon, bài (1); đọc lõi Lớp 0. Mốc cpu_i: LUT 4238, FF 2062, DSP 5.
- [x] M1: main42 trên kit LED 1010, BTN0 reset OK.
- [x] M2: PA0 mã hoá + giải mã; PC 1089/1089 (mã hoá/giải mã/từ chối); KIT đủ 1089 KAT (CRC A9EC2C35, 600D600D), chu kỳ kit = XSim.
- [x] SoC 8 ô KQ → VIO (ô 1 CRC, 2–6 mã hoá, 7 giải mã); có VIO + chẩn đoán: 5648/4602, WNS 19,0.
- [x] Quyển: skill .claude/skills/viet-quyen; Ch.1 4 mục (Đóng góp bỏ tới M4); Tóm tắt chỉ kết quả đã có; Lời cảm ơn.
- [x] notes/todo_tu_go.md: A1–A8 mã mentor viết hộ cần tự gõ lại.
- [ ] M3: PA1 lệnh Ascon-p trong lõi (XSim) – chưa bắt đầu RTL.

## 5. Vấn đề đã biết, chưa xử lý
- 08/12 THẦY CẢNH CÁO tiến độ; T6 11/12 gửi lại báo cáo cho thầy kiểm tra.
- Mốc PA0 chưa chốt: -O2 (~117 c/B, bản đang chạy trên kit) hay -O3 (91 c/B) → hỏi thầy.
- pynq_z2_top.sv còn mạch chẩn đoán → gỡ, GIỮ dịch lock_sync; Tcl VIO chưa vào setup.md. Demo nên cắm LAN.
- Ch.1 Bố cục theo cấu trúc chương cũ → sửa khi thầy chốt. Nhật ký 7/12 thiếu giờ kết thúc.
- mtvec_addr 0x80 → lõi giữ [31:8] = 0x00: exception = chạy lại từ đầu (nhớ khi debug treo). XSim 1089 KAT ~1 giờ → kiểm trên kit.

## 6. Việc tiếp theo
- T4 9/12: gỡ chẩn đoán, VIO 8 probe → bitstream, ghi LUT/FF/WNS; Tcl VIO → setup.md; commit; tự gõ A4/A5; ascon_round.sv + tb.
- T5 10/12: decoder opcode 0x0B/funct3 011, C gọi bằng .insn; soạn báo cáo T6 kèm ảnh kit + VIO.
- T6 11/12: gửi báo cáo; hỏi -O2/-O3, cấu trúc chương, E3/E2.
- T7–CN 12–13/12: regfile cổng 320 bit, nối EX → PA1 đúng KAT XSim (M3 16/12); xem đường găng khối Ascon.

## 7. Bản đồ ghi chép (mở file khi cần, không đọc hết)
| Khi hỏi về… | Mở file |
| --- | --- |
| lệnh terminal, nguồn mã, Tcl | notes/setup.md |
| lỗi đã gặp | notes/errors.md |
| số liệu LUT/FF/WNS, số chu kỳ/lệnh | notes/measurements.md |
| thuật ngữ | notes/glossary.md |
| câu hỏi cho thầy; báo cáo tuần | notes/questions.md; notes/weekly/ |
| DDCA ch.6 (ISA) / ch.7 (vi kiến trúc) | notes/reading/ddca_ch6.md / ddca_ch7.md |
| bài (1); bài (2); Ascon | notes/reading/paper1.md; paper2.md; ascon.md |
| đọc hiểu lõi CV32E40P | notes/reading/cv32e40p.md |
| mã mentor viết hộ cần tự gõ | notes/todo_tu_go.md |
| hôm trước làm gì | khối ngày cuối trong notes/log/YYYY-MM.md |

Quy tắc ghi: bảng/gạch đầu dòng; nhật ký ngày ≤ 10 dòng, tiêu đề `### YYYY-MM-DD`; số liệu chỉ ở measurements.md; lỗi ghi ngay vào errors.md.

## 8. Nhật ký phiên (giữ 3 phiên gần nhất, mỗi dòng ≤ 1 câu; chi tiết ở notes/log/)
| Ngày | Đã làm | Kết thúc ở đâu |
| --- | --- | --- |
| 07/12 | M1 trên kit, PA0 C 1089/1089 KAT PC + đo XSim 3 mức tối ưu, RTL bài (1), nháp Ch.1/cảm ơn/tóm tắt. | Báo cáo thầy 8/12 |
| 08/12 | Bị cảnh cáo; M1+M2 100% trên kit (giải mã, 1089 KAT, VIO), sửa reset do clk_wiz mất khoá; skill viết quyển. | PA1 ascon_round 9/12 |
| 09/12 | Lập todo_tu_go.md (A1–A8), chốt lịch viết Ch.1/Tóm tắt. | Gỡ chẩn đoán → PA1 |
