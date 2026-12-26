# Cải thiện quyển theo quyển tham khảo (19/12)

Quyển tham khảo: `NguyenTrungHieu-20225188-QuyenDATN6.pdf` (cùng GVHD, 48 trang, 25 hình, 7 bảng).
Quyển mình hiện: 4 hình TikZ, 0 ảnh chụp, 18 bảng. Hình để trong `report/figures/` (đã có `\graphicspath`).
Giọng văn: theo quyển tham khảo (câu dài nối "nhằm, cho phép, đồng thời, nhờ đó"; thuật ngữ Anh trong ngoặc; số làm tròn "khoảng").

## 1. Ảnh cần CHỤP (chỉ chụp được trên máy/kit của mình) – ưu tiên cao

| # | Ảnh | Chụp ở đâu / khi nào | Đặt ở mục |
|---|---|---|---|
| C1 | Ảnh kit PYNQ-Z2 thật, ghi chú cổng PROG/UART, Ethernet, BTN0, LED | điện thoại, nền sáng | 3.4 |
| C2 | Cửa sổ VIO 8 ô (Hex) của **n2h**, goc, n1 | **ngay khi đo kit** (Win+Shift+S), chụp rõ chữ | 5.2.3 |
| C3 | Hộp thoại Program Device (chọn .bit + .ltx) | khi đo kit | 3.6 hoặc 5.1 |
| C4 | Dạng sóng XSim của lệnh `asconp`: `ascon_en_ex`, thanh ghi x12.., tín hiệu stall khi xung đột (E1) | XSim GUI, mở `build_sim` | 4.5.5 / 5.2.2 |
| C5 | Console `sim_bench.ps1` in PASS 600D600D + 7 ô | PowerShell | 5.2.3 |
| C6 | Report Utilization (Hierarchical) dòng `cpu_i`: lõi gốc và n2h | Vivado GUI (project datn_soc) | 5.4 |
| C7 | Design Timing Summary (WNS, WHS, 0 failing) của n2h | Vivado GUI | 5.4 |
| C8 | Giao diện Vivado (project datn_soc) | Vivado GUI | 3.6 |
| C9 | Schematic RTL của `pynq_z2_top` (lõi, RAM, VIO, clk_wiz) | Vivado → RTL Analysis → Schematic | 4.2 |
| C10 | objdump vòng lặp hợp ngữ 23 lệnh, cạnh vòng C của PA0 | `sw/build/firmware.lst` | 4.6.2 / 5.3.2 |
| C11 | Đoạn code: macro `asconp` (`.insn`), khối decoder trong RTL | VS Code, chụp gọn | 4.4.1 / 4.5.1 |
| C12 | Console hazard_test 18/18 (E1 bật) và ca sai khi tắt E1 | XSim | 5.2.2 |

Lưu ý: C6, C7, C9 cần project GUI có thêm `ascon_pkg.sv`, `ascon_rounds.sv`.

## 2. Hình cần VẼ (draw.io hoặc TikZ)

| # | Hình | Mục |
|---|---|---|
| V1 | Bảng tập lệnh RV32I + 6 định dạng lệnh (R/I/S/B/U/J) – vẽ lại theo đặc tả, cite | 2.1.1 |
| V2 | Một vòng Ascon-p: cộng hằng số → lớp S-box 5 bit → khuếch tán tuyến tính | 2.3.1 |
| V3 | Pipeline 4 tầng CV32E40P (IF, ID, EX, WB) – vẽ lại theo tài liệu lõi, cite | 3.2.1 |
| V4 | Định dạng bit lệnh `asconp` (opcode, funct3, imm[7:0] hằng số, imm[10:8] số vòng − 1) | 4.4.1 |
| V5 | Khối `ascon_rounds`: N khối `ascon_round` nối tiếp, hằng số giảm 0x0F mỗi vòng, mux đầu ra | 4.4.4 |
| V6 | Luồng lệnh `asconp` qua pipeline (giống Hình 4.7 quyển tham khảo) | 4.5.3 |
| V7 | Biểu đồ cột: chu kỳ theo độ dài thông điệp (PA0 / tái hiện / N2+E1, trục log) | 5.3.2 |
| V8 | Biểu đồ đánh đổi: c/B theo LUT cho N = 1, 2, 4, 8 | 5.3.3 |

## 3. Bảng nên thêm / sửa

| # | Bảng | Mục |
|---|---|---|
| B1 | Vùng mã lệnh custom-0..3 (mã opcode, đồ án dùng vùng nào) | 2.1.2 |
| B2 | Đặc tả lệnh `asconp`: tên, cú pháp, chức năng, kiểu lệnh | 4.4.1 |
| B3 | Giản đồ pipeline theo chu kỳ cho từng ca xung đột (IF/ID/EX/WB, chu kỳ 1..6, ô "stall") – trước và sau E1 | 4.5.4, 4.5.5 |
| B4 | Bảng N = 1/2/4/8 (chu kỳ, c/B, LUT, FF, WNS, đường Ascon) | 5.3.3 |
| B5 | Tài nguyên dạng "Lõi gốc | Lõi đề xuất | Mức tăng (số + %)" – thay bảng tổng hệ thống | 5.4 |
| B6 | Kịch bản kiểm thử: mục tiêu – mô tả – kết quả (KAT, thông điệp dài, từ chối thẻ sai, xung đột) | 5.2 |

## 4. Công cụ: Ch.3 nên có, mỗi công cụ một đoạn "là gì – dùng làm gì trong đồ án – vì sao chọn"

- Vivado: tách các công cụ con thật sự dùng: XSim (mô phỏng dòng lệnh), Clocking Wizard, VIO + Hardware Manager, luồng Tcl không cần project (`build_bitstream.tcl`) để tái hiện kết quả.
- GCC xPack: thêm `objdump` (đọc mã máy, đếm lệnh vòng lặp), `.insn` (mã hóa lệnh mới khi trình biên dịch chưa biết lệnh).
- Lý do chọn: CV32E40P (đã kiểm chứng công nghiệp, pipeline 4 tầng, bộ đếm hiệu năng; so với PicoRV32 không pipeline) – đặt ở đầu 3.2; GCC + hợp ngữ nhúng thay vì sửa trình biên dịch (phạm vi đồ án); VIO thay vì UART/PS (không cần phần mềm phía ARM, đọc thẳng qua JTAG).
- pyascon (Python): bản tham chiếu đối chiếu thông điệp dài – nêu ở 5.1.

## 5. Cách trình bày học theo

- Đầu mỗi chương có đoạn "Tổng quan chương" nối chương trước và liệt kê các mục.
- Mỗi kịch bản kiểm thử ở 5.2: **Mục tiêu → Mô tả kịch bản → Hình mã kiểm thử → Kết quả**.
- Sau mỗi hình kết quả có một đoạn giải thích hình cho thấy gì (ví dụ: "Kết quả VIO cho thấy ô 0 bằng 0x600D600D, nghĩa là …").
- Tài nguyên: luôn có cột "Mức tăng" ghi cả số tuyệt đối và %.
- 6.1 viết theo khối "Về phần cứng… / Về phần mềm… / Về hiệu năng… / So sánh với công trình tham khảo…"; 6.2 hạn chế; 6.3 hướng phát triển chia tiêu đề nhỏ.

## 6. Thứ tự làm đề xuất

1. Khi đo kit: chụp C2, C3, C1 (không chụp lại được nếu đã cất kit).
2. Thêm 2 file vào project GUI → chụp C6, C7, C8, C9.
3. Vẽ V4, V5, B3 (phục vụ mục mới 4.4.4, 4.5.5).
4. C4 (dạng sóng) + C12 cho phần E1.
5. V7, V8, B4 cho 5.3.3; các hình Ch.2–3 làm sau cùng.
