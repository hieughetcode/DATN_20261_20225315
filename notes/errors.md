# Bảng lỗi đã gặp

Ghi ngay khi gặp lỗi. Dòng mới thêm xuống cuối.

| Ngày | Triệu chứng | Nguyên nhân | Cách sửa |
|---|---|---|---|
| 21/11 | Synthesis có 480 latch | File latch và file FF cùng tên module, Vivado tự tắt bản FF | Disable register_file_latch.sv, bật register_file_ff.sv |
| 21/11 | 10 file vendor/ báo Syntax Error | Thiếu include dir cho common_cells | Khai báo include_dirs |
| 21/11 | Simulation Sources vẫn báo 10 lỗi | sim_1 có danh sách include riêng | Khai báo include_dirs cho sim_1 |
| 21/11 | Không thấy dòng PASS | Runtime mặc định 1000 ns, testbench cần khoảng 5046 ns | Đặt xsim.simulate.runtime = all |
| 21/11 | dmem bị tổng hợp thành 8192 FF (BRAM = 0), đường găng nằm ở bộ nhớ | cv32e40p_system_top.sv: (1) dmem được ghi trong always_ff có reset bất đồng bộ; (2) data_rdata_q có reset bất đồng bộ; (3) result_o = dmem[16] đọc tổ hợp | Khi dựng RAM mới: mảng nhớ ghi trong always_ff @(posedge clk) không reset; đọc có clock (reset nếu cần thì đồng bộ); thanh ghi kết quả tách riêng tại 0x1000_0000. Kiểm tra: BRAM > 0, FDRE giảm ~8192 |
| 29/11 | (Đã sửa) dmem dạng FF ở dòng trên | – | dp_ram.sv + giải mã địa chỉ + thanh ghi KQ riêng → synthesis BRAM = 8, FF 9109 → 2097 |
| 29/11 | XSim: `WARNING: 0ns : none of the conditions were true for unique case … cv32e40p_load_store_unit.sv:419` | Ở 0 ns (trước reset) tín hiệu còn là x → unique case không khớp nhánh nào | Vô hại, nằm trong lõi gốc → BỎ QUA, không sửa |
| 06/12 | `Fatal error: can't create sw/build/crt0.o: No such file or directory` | Thư mục sw/build chưa có; gcc không tự tạo thư mục | `New-Item -ItemType Directory -Force sw/build` (build.ps1 đã tự làm) |
| 06/12 | `unrecognized opcode '_start'`; `junk at end of line ... '3'` | Nhãn thiếu `:` (`_start`), gõ `3.` thay `3:`; đặt `:` nhầm sang `.globl _start:` | Nhãn có `:` (`_start:`), chỉ thị `.globl` không có `:` |
| 06/12 | `link.ld:10: syntax error` | Gõ `SECTION` thay `SECTIONS` → lỗi báo ở dòng `{` ngay sau | Sửa `SECTIONS`; lỗi cú pháp xem dòng báo và dòng trước |
| 06/12 | build.ps1 không tạo firmware.elf, mô phỏng vẫn chạy bản cũ | Biến gõ sai `@flag`, `@Srcc` → PowerShell coi là rỗng, KHÔNG báo lỗi; `Write-Host "Ok" -> file` tạo file rác | `@flags`, `@Src`; để cả chuỗi trong nháy. Luôn đọc output build trước khi mô phỏng |
| 06/12 | `FAIL: result_o = 66 (0x42)` | Viết `0x42` (hệ 16) thay vì `42` | `42` = `0x2A` |
| 06/12 | `unknown CSR 'mcounttinhibit'` | Gõ thừa chữ t | `mcountinhibit` (hoặc số hiệu `0x320`) |
| 06/12 | Đọc mcycle luôn ra 0 | Sau reset `mcountinhibit` = 1 (tắt đếm), cs_registers.sv:1529 | `csrw mcountinhibit, zero` ở đầu chương trình |
| 08/12 | Kit: LED nháy đều (tắt ~1,5 s / sáng ~1,5 s), chỉ lộ ra khi chương trình chạy lâu (1089 KAT ~1,6 s); VIO thấy cả 8 ô về 0 | Nguồn 125 MHz (H16) chập chờn khi không cắm dây mạng → clk_wiz mất khoá ~1–3 s/lần (unlock_cnt tăng, btn_cnt = 0); rst_ni = ~btn0 & clk_locked nên CPU bị reset | pynq_z2_top.sv: locked_once (chờ khoá LẦN ĐẦU, sau đó chỉ BTN0 reset). Kiểm chứng: unlock_cnt vẫn tăng nhưng LED đứng yên, 600D600D + CRC A9EC2C35 sau 3 lần BTN0. Demo nên cắm dây LAN |
| 12/12 | XSim dòng lệnh: `cannot find port 'ascon_we_i'` (id_stage.sv:977) | Đưa cả cv32e40p_register_file_latch.sv vào xvlog: cùng tên module với bản FF, biên dịch sau nên đè bản FF (không có cổng Ascon) | Bỏ file latch khỏi danh sách (hw/scripts/sim_bench.ps1 đã bỏ) – cùng gốc với lỗi 21/11 |
| 12/12 | Chu kỳ/khối vòng mã hoá PA1 bản 2 = 26, bảng độ trễ cho 25 | Đích nhảy 0x90A lệch 2 byte, lệnh 32 bit vắt qua 2 word → cv32e40p_aligner.sv trạng thái BRANCH_MISALIGNED, +1 chu kỳ | `.balign 4` trước nhãn vòng lặp (ascon_aead_asm.c) |
