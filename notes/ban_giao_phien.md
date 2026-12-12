# Bàn giao phiên (12/12/2026, tối) – đọc file này sau khi reset context

Yêu cầu đang làm: "hoàn chỉnh SẢN PHẨM mức MVP" (người học cho phép sửa hw/, sw/; KHÔNG đụng hw/rtl/cv32e40p/).
Quyển Ch.1–6 + Tóm tắt đã nháp xong trước đó (report/Chuong/), build thử: scratchpad/build (build.py).

## Đã làm trong phiên này (chưa commit – người học tự commit)
1. **Chu kỳ thứ 26 giải thích xong**: ELF thật của kit (sw/build/firmware.elf 10/12, link `bench_aead.c ascon_aead_asm.c`): đích bne vòng mã hoá 0x90A lệch 2 B → cv32e40p_aligner BRANCH_MISALIGNED +1. Giải mã đích 0xED0 thẳng, 27 lệnh → 29/khối.
2. **sw/asconp/ascon_aead_asm.c**: `.balign 4` trước nhãn `1:` của 3 vòng → 25 chu kỳ/khối.
3. **sw/tests/long_ref_pc.c** (mới) + **bench_aead.c** bảng LONG_CRC (5CBA4F04, C9DF98A2, 92D1CFFC, 18A815DB, 9A576FEA), kiểm sau mcycle. Đối chiếu Python từ spec (scratchpad/ascon_spec.py) trùng 5/5, 1089/1089 KAT.
4. **XSim (dòng lệnh) PASS**: 600D600D, A9EC2C35, ô 2–7 = 3EF/45E/58A/A3A/D5A/EFC (1007/1118/1418/2618/3418/3836). Đã ghi measurements.md mục "PA1 bản 2 chốt (12/12)".
5. **hw/rtl/soc/pynq_z2_top.sv**: lock_sync/locked_once + btn_sync (2 FF) + rst_q chạy bằng clk_25mhz (trước: 125 MHz → khi khai đủ clock, recovery −4,107 ns trên 2 335 điểm).
6. **hw/constr/pynq_z2_top.xdc**: create_clock để comment (IP đã khai; khai thêm → CW 18-1055/1056). Ghi chú lý do trong file.
7. **hw/scripts/build_bitstream.tcl** (non-project, tạo IP, .bit + .ltx + util/timing/methodology; tham số 3 = xdc khác) và **hw/scripts/sim_bench.ps1** (XSim dòng lệnh; bỏ file regfile latch). .gitignore thêm build_sim/, build_hw/. tb_bench_aead.sv sửa chuỗi in.
8. **Bitstream chốt (phương án A, scratchpad/hwA/out/pynq_z2_top.bit + .ltx)**: 0 critical warning, không TIMING-17/27; tổng 6 354 LUT / 4 619 FF, cpu_i 5 014 / 2 073 (không đổi), BRAM 8, DSP 5; WNS 12,302, WHS 0,067 → Fmax ≈ 36,1 MHz (đường reset fanout lớn giờ mới được kiểm tra). (B: có create_clock → 2 CW, WNS 13,428 – loại.)
9. Quyển đã sửa theo số mới: Ch.3 (bảng độ trễ +1 chu kỳ đích lệch), Ch.4 (listing .balign; đoạn Đ3 đồng bộ reset), Ch.5 (kiểm chứng thông điệp dài, bảng VIO, tab:pa1, Đ4/Đ4b căn lề, so sánh, kết chương), Ch.6, Tóm tắt. Build quyển OK 57 trang.
10. notes: todo_tu_go.md (A10–A12), setup.md (lệnh mới), errors.md (2 dòng 12/12), on_tap_quyen.md (số mới + mục "Sản phẩm chốt MVP"), README.md gốc repo (mới).

## Việc còn lại
- [x] measurements.md: đã ghi kit 12/12 + phần cứng chốt.
- [ ] Ch.5 mục tài nguyên/định thời (tab:resources, Đ4 định thời, Fmax ≈ 49 MHz trong Ch.4 Đ1 clk và Ch.6 "Fmax không giảm") → cập nhật theo bitstream chốt: đường găng giờ là mạng reset; Fmax ≈ 36,1 MHz vẫn > 25 MHz. Cân nhắc giữ bảng cũ (cặp so sánh cùng đỉnh) + câu về bản chốt.
- [x] Bitstream chốt đã copy vào F:\DATN\build_hw\ (.bit, .ltx, báo cáo, firmware.mem; thư mục không commit).
- [ ] Log notes/log/2026-12.md (≤ 10 dòng/ngày – gộp), tin nhắn tổng kết cho người học.
- [x] Người học TỰ chạy lại: build firmware (text 4120, đích 96c) + sim_bench.ps1 → PASS, 7 ô trùng (sửa script: log console đổi tên *_console.txt).
- [x] KIT 12/12: 8 ô VIO trùng XSim (chỉ USB). Người học còn: commit + tag mvp, "cập nhật CONTEXT", báo giờ làm.
