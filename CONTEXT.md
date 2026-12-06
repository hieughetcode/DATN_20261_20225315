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
- Mở rộng BẮT BUỘC 22–25/12: bậc 1 theo bài báo + tự đánh giá (E1 hazard phần cứng / E2 quét số round/lệnh, mặc định / E3 sigma bài 2); bậc 2 hướng tự nghĩ.
- Thầy: mọi mã (C, asm, RTL) phải TỰ VIẾT, mã có sẵn chỉ tham khảo; lõi CV32E40P dùng nguyên nhưng phải hiểu.
- Công cụ: Vivado 2026.1, xPack GCC (-march=rv32imc_zicsr -mabi=ilp32), Git/VS Code. Không Vitis/Python/UART.
- Lõi CV32E40P v1.8.3, COREV_PULP=0, FPU=0, NUM_MHPMCOUNTERS=1, regfile FF, clock gate đi thẳng. Clock 25 MHz (clk_wiz_0), xc7z020clg400-1, chỉ PL.
- Bộ nhớ: dp_ram 32 KB (RAM 0x0000_0000–0x0000_7FFF, word = addr[14:2]); thanh ghi KQ 0x1000_0000 (addr[31:28] = 1) → LED + VIO.
- So sánh với bài (1) (ASIC): chỉ dùng chu kỳ, cycles/byte, speedup, % tài nguyên tăng; không so kGE ↔ LUT. Fmax tính từ WNS. Thầy đồng ý 1/12; được dùng KAT chuẩn, GCC, IP Vivado (VIO, clk_wiz).
- Roadmap = kế hoạch (sửa khi quyết định đổi, rồi xuất lại docs/roadmap.md); CONTEXT = trạng thái.
- Thư mục: hw/{rtl/cv32e40p (gốc, KHÔNG sửa, tag core_original), rtl/soc, tb, constr}; sw/{common, tests, baseline (PA0), asconp (PA1), build (không commit)}; notes/; docs/; ref/; vivado/ (không commit).
- Lịch: M1 3/12 · M2 10/12 · M3 16/12 · M4 21/12 (MVP) · mở rộng 22–25/12 · 26/12 dự phòng · 27/12 duyệt BV.

## 4. Trạng thái hiện tại (cập nhật: 06/12/2026)
- [x] Học nền xong: DDCA ch.6–7, Ascon-AEAD128, bài (1) toàn bài (notes/reading/).
- [x] Baseline: 1 round Ascon C = 156 lệnh; dp_ram 32 KB + thanh ghi KQ; post-impl LUT 4293, FF 2101, BRAM 8, DSP 5, Fmax ≈ 46,8 MHz.
- [x] MỐC LÕI GỐC (cpu_i, 06/12): LUT 4238, FF 2062, DSP 5 → % tăng tính theo số này.
- [x] M1 (06/12, trễ 3 ngày): sw/common/crt0.S + link.ld, sw/build.ps1 (.c → sw/build/firmware.mem), C chạy XSim PASS 42.
- [x] mcycle: phải `csrw mcountinhibit, zero` trước (reset = tắt); chi phí đo = 4 chu kỳ (đọc HPM CSR → flush).
- [ ] M2: PA0 Ascon-AEAD128 C + KAT, VIO, board. Chưa đọc SP 800-232, chưa tải repo bài (1); nháp Ch.1, draw.io.

## 5. Vấn đề đã biết, chưa xử lý
- Testbench cứng: chờ 500 chu kỳ, đáp án 42 → với Ascon: chương trình tự so KAT, ghi mã PASS/FAIL; tb chờ lâu hơn.
- mtvec = 0x80 nằm giữa code → có exception thì CPU nhảy vào giữa chương trình (nhớ khi debug bị treo).
- Khi thêm khối Ascon: chạy lại implementation, xem Path 1 có chuyển sang khối Ascon không.
- Bài (1) còn mở: mã hoá trường ROUNDS; bit endianness với AEAD128 → kiểm tra khi đọc SP 800-232.
- Trễ 3 ngày; mốc kiểm tra tối 11/12 (M2), 17/12 (M3), 21/12 (M4). Lịch mới + đề xuất cắt (bỏ v1.2, PA1 = C + inline asm, Ch.2 sau 27/12) chưa duyệt, chưa vào roadmap.

## 6. Việc tiếp theo
- T2 7/12: đọc SP 800-232 (AEAD128); ascon_aead.c test trên PC (MinGW). TỐI: notes/weekly/2026-12-08.md.
- T3 8/12: báo cáo thầy; Ascon C: AD, mã hoá, padding, tag.
- T4–T5 9–10/12: KAT đúng trên PC → XSim (sửa tb) → VIO + board, đo mcycle 16/64/256/1024/1536 B → M2.
- T6 11/12: dự phòng M2; đọc vi kiến trúc CV32E40P (decoder, id_stage, regfile) → M3 (11–16/12).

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
| hôm trước làm gì | khối ngày cuối trong notes/log/YYYY-MM.md |

Quy tắc ghi: bảng/gạch đầu dòng; nhật ký ngày ≤ 10 dòng, tiêu đề `### YYYY-MM-DD`; số liệu chỉ ở measurements.md; lỗi ghi ngay vào errors.md.

## 8. Nhật ký phiên (giữ 3 phiên gần nhất, mỗi dòng ≤ 1 câu; chi tiết ở notes/log/)
| Ngày | Đã làm | Kết thúc ở đâu |
| --- | --- | --- |
| 25–26/11 | DDCA 7.1–7.5, Nền 3 Ascon; mốc 27/12, mở rộng bắt buộc, lịch mới, mẫu báo cáo tuần. | Nền 3+ |
| 29/11 | Bài (1), round C 156 lệnh, DDCA ch.7, RAM BRAM PASS, baseline 46,8 MHz, dọn cấu trúc repo. | crt0/link.ld 30/11 |
| 06/12 | (30/11–5/12 chỉ có báo cáo tuần) Mốc lõi gốc, crt0/link.ld/build.ps1, C chạy XSim → M1, đo mcycle (chi phí 4). | PA0 7/12 |
