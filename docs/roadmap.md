# Roadmap ĐATN – RISC-V ISE tăng tốc Ascon-AEAD128 trên PYNQ-Z2

Nov 21, 2026 · @Hiếu

## Tổng quan

Còn 41 ngày (21/11 – 31/12/2026), tức khoảng 6 tuần, để làm phần việc mà phiếu giao nhiệm vụ chia cho 17 tuần. Theo phiếu, hôm nay là tuần 9; Nội dung 1–2 (tìm hiểu) lẽ ra đã xong, Nội dung 3–5 (thiết kế, hiện thực, đánh giá) còn nguyên. Ngày 27/12 thầy duyệt bảo vệ: cần demo chạy trên board, thiết kế, số liệu đầy đủ (gồm phần mở rộng) và báo cáo nháp. Quyển báo cáo viết từ 1/1 đến 12/1/2027.

Mục tiêu số một là tái hiện đúng kỹ thuật của bài (1) Steinegger & Primas: một lệnh Ascon-p gắn thẳng vào register file của CV32E40P. Tự mở rộng lệnh chỉ làm sau khi qua mốc MVP. Roadmap vì thế chia đích thành hai mức. Quy định của thầy: mọi mã thêm vào (C, assembly, RTL) phải tự viết; mã của bài (1) và ascon-c chỉ để tham khảo. Lõi CV32E40P được dùng nguyên, nhưng phải hiểu.

| Mức | Sản phẩm phải có | Hạn |
| --- | --- | --- |
| MVP: tái hiện (bắt buộc) | Lệnh Ascon-p của bài (1) chạy trên CV32E40P; Ascon-AEAD128 đúng test vector trên PYNQ-Z2; bảng so sánh PA0 (phần mềm thuần) với PA1 (tái hiện) và đối chiếu số liệu bài (1), (2); nháp báo cáo Ch.1–3 | 21/12 |
| Tự mở rộng (bắt buộc) | Bậc 1: một hướng E1/E2/E3 trong mục Kiến trúc, tự đánh giá, có số đo so với bản tái hiện. Bậc 2 (nếu xong bậc 1): hướng tự nghĩ, so sánh với bài báo | 27/12 |
| Nộp | 27/12: thầy duyệt bảo vệ (demo trên board, thiết kế, số liệu đầy đủ, báo cáo nháp). Quyển báo cáo đủ 5 chương, mã nguồn, slide: 1/1 – 12/1/2027 | 27/12 |

Cường độ cần thiết khoảng 25–30 giờ/tuần, cao hơn mức 12 tiết/tuần trong phiếu vì phải bù phần đã trôi qua. Báo cáo được viết song song từ tuần 1, không dồn vào cuối.

## Bộ công cụ tối thiểu xoay quanh Vivado

Chỉ cần cài thêm đúng một thứ ngoài Vivado: trình biên dịch GCC cho RISC-V dạng bản dựng sẵn, giải nén là dùng. Mọi việc còn lại (viết RTL, mô phỏng, tổng hợp, nạp board, đọc kết quả, đo tài nguyên) đều nằm trong Vivado.

| Công cụ / nguồn | Dùng để | Ghi chú |
| --- | --- | --- |
| Vivado 2026.1 | Viết RTL, mô phỏng XSim, tổng hợp, triển khai, Hardware Manager (nạp bitstream, ILA, VIO), báo cáo utilization/timing/power, script Tcl | Công cụ trung tâm |
| GCC RISC-V dựng sẵn (ví dụ xPack `riscv-none-elf-gcc`) | Biên dịch C bare-metal, `objcopy` ra file nạp BRAM, `size` đo kích thước mã | Không cần vá compiler: lệnh tùy chỉnh viết bằng chỉ thị `.insn` trong inline asm |
| Mã nguồn CV32E40P (GitHub openhwgroup/cv32e40p, tag ổn định dòng v1.8.x) | Lõi xử lý | Không phải ứng dụng, chỉ là file `.sv` |
| Mã tham chiếu ascon-c, thư mục `asconaead128`, file KAT `LWC_AEAD_KAT_128_128.txt` | Tham khảo khi tự viết bản C; test vector chuẩn (KAT) | Không phải ứng dụng |
| Trình soạn thảo bất kỳ (tuỳ chọn) | Sửa C | Editor của Vivado cũng đủ dùng |

Không cần: Vitis, Python/PYNQ, Verilator, QEMU/Spike, phần mềm terminal UART hay mạch USB-UART. Kết quả trên board được đọc bằng VIO ngay trong Hardware Manager.

Luồng làm việc mỗi lần sửa firmware:

1. `riscv-none-elf-gcc -march=rv32imc_zicsr -mabi=ilp32 -nostartfiles -T link.ld` biên dịch `crt0.S` + `main.c` ra `.elf`.
2. `riscv-none-elf-objcopy -O verilog` (hoặc `-O binary` rồi đổi bằng một script Tcl nhỏ trong Vivado) ra `firmware.mem` gồm các từ 32-bit. Kiểm tra kỹ địa chỉ `@` và độ rộng từ trước khi dùng.
3. BRAM lệnh/dữ liệu được khởi tạo bằng `$readmemh("firmware.mem")`, nên cùng một file dùng được cho cả XSim và bitstream.
4. Chạy XSim để kiểm tra đúng/sai và số chu kỳ, rồi Generate Bitstream và nạp qua JTAG.
5. Đọc số chu kỳ (CSR `mcycle`) và cờ đúng/sai qua VIO; LED trên board báo nhanh pass/fail.

Cấu hình bắt buộc cho CV32E40P trên FPGA:

- Tham số `COREV_PULP=0`, `FPU=0`, `NUM_MHPMCOUNTERS=1`. Khi tắt PULP thì vùng opcode custom-0 (`0x0B`) và custom-1 (`0x2B`) bỏ trống, dùng cho lệnh Ascon.
- Thay `cv32e40p_sim_clock_gate.sv` bằng một module `cv32e40p_clock_gate` cho FPGA (đơn giản nhất: cho clock đi thẳng, hoặc dùng BUFGCE). File mô phỏng không dùng được để tổng hợp.
- Dùng register file kiểu flip-flop (`cv32e40p_register_file_ff.sv`), không dùng bản latch.
- Thiết kế chỉ nằm trên PL của Zynq-7020 (part `xc7z020clg400-1`), clock 125 MHz từ chân sysclk theo master XDC của PYNQ-Z2, Clocking Wizard hạ xuống 25 MHz (đã chốt; Fmax tính từ WNS để so sánh ở Chương 4). Jumper boot đặt ở JTAG. Không dùng PS nên không cần Vitis.

## Kiến trúc hệ thống và 3 phương án so sánh

Hệ thống là một SoC tối giản trên PL: lõi CV32E40P, một RAM dual-port (BRAM) dùng chung cho lệnh và dữ liệu, vùng thanh ghi kết quả nối ra VIO và LED. Theo bài (1), lệnh Ascon-p chỉ sửa tầng ID (decoder và register file) và thêm một khối hoán vị đọc/ghi thẳng 10 thanh ghi chứa state.

&#91;embedded content: kiến trúc hệ thống trên PYNQ-Z2 · lệnh Ascon-p của bài (1)\]

### PA1 – Tái hiện bài (1): lệnh Ascon-p gắn vào register file

Bảng dưới là đặc tả cần tái hiện, lấy từ bản CARDIS 2020 của bài. Cột phải ghi điểm khác duy nhất: đồ án chạy trên FPGA và dùng Ascon-AEAD128 bản chuẩn.

| Thuộc tính | Bài (1) | Trong đồ án |
| --- | --- | --- |
| Lõi | RI5CY commit 528ddd4 (tiền thân CV32E40P) | Port thay đổi sang CV32E40P v1.8.x, `COREV_PULP=0` |
| Định dạng lệnh | I-type, opcode custom-0 `0x0B`, funct3 = 3; rd, rs1 không dùng | Giữ nguyên |
| Immediate 12 bit | Bit 11: đảo endian; bit 10–8: số vòng; bit 7–0: hằng số vòng | Giữ nguyên; kiểm tra lại bit đảo endian với chuẩn little-endian mới |
| State 320 bit | 10 thanh ghi cố định x12–x17, x28–x31 (a2–a7, t3–t6), mỗi lane 64 bit = 2 thanh ghi | Giữ nguyên |
| Register file | Không thêm cổng; mux trên 10 thanh ghi chuyển giữa cổng ghi thường và bộ tăng tốc | Giữ nguyên, trên register file kiểu flip-flop |
| Thực thi | 1 vòng, mạch tổ hợp, 1 chu kỳ | Giữ nguyên; đo thêm Fmax trên FPGA |
| Hazard | Không forwarding: lệnh ngay trước không được ghi thanh ghi state; load vào state phải cách ít nhất 2 lệnh | Giữ ràng buộc, tuân thủ trong assembly |
| Phần mềm | Mode viết tay bằng assembly, state luôn nằm trong 10 thanh ghi | Tự viết toàn bộ (tham khảo mã của bài), gồm cả mode Ascon-AEAD128 |
| Nền đánh giá | ASIC UMC 65 nm, 50 MHz; lõi 45,6 kGE, thêm 4,7 kGE | FPGA Zynq-7020; so tỉ lệ % tài nguyên tăng thêm, không so kGE |

Số liệu bài (1) dùng để kiểm tra tái hiện đúng (đo trên Ascon-128 v1.2 cũ): mã hóa 15 chu kỳ mỗi khối (6 vòng); khoảng 2,1 cycles/byte với thông điệp 1536 byte; nhanh hơn khoảng 50 lần so với bản C tham chiếu biên dịch -O3.

Mã nguồn của bài: [github.com/Steinegger/riscv\_asconp\_accelerator](https://github.com/Steinegger/riscv_asconp_accelerator), gồm `hw_core` (lõi đã sửa), `sw` (Ascon, ISAP, benchmark) và `riscv-isa-sim` (không cần). Xem lịch sử commit của `hw_core` ngay trên trình duyệt GitHub để lấy danh sách thay đổi RTL (chỉ để tham khảo; RTL tự viết lại), không cần cài git.

Gọi lệnh không cần sửa compiler, dùng chỉ thị `.insn` trong file `.S`:

```asm
# IMM 12 bit ghep theo bang tren: [11] dao endian, [10:8] so vong, [7:0] hang so vong
# .insn i nhan so co dau 12 bit: khi bit 11 = 1, viet IMM duoi dang so am
.insn i 0x0B, 3, x0, x0, IMM
```

File dự kiến phải sửa (đối chiếu lại với commit của `hw_core`): `cv32e40p_decoder.sv` (nhận lệnh, bật bộ tăng tốc), `cv32e40p_register_file_ff.sv` (mux 10 thanh ghi state), `cv32e40p_id_stage.sv` (nối tín hiệu), cộng một module mới cho 1 vòng Ascon-p.

### Đối chiếu với bài (2)

Bài (2) đại diện trường phái ngược lại: lệnh stateless, state nằm trong thanh ghi đa dụng do compiler quản lý. Hai lệnh sigma (nửa cao, nửa thấp của từ 64 bit) làm lớp khuếch tán tuyến tính; S-box vẫn chạy bằng 17 lệnh cơ sở. Bài đo trên lõi Rocket, FPGA Kintex-7, Vivado 2019.1, 50 MHz: thêm khoảng 470 LUT; Ascon-p 6 vòng giảm từ 700 xuống 280 chu kỳ; AEAD 1024 byte giảm từ 228119 xuống 118500 chu kỳ. Mã nguồn: [github.com/scarv/lwise](https://github.com/scarv/lwise). Khác lõi nên chỉ so tỉ lệ speedup và % tài nguyên tăng thêm.

### Hướng tự mở rộng (bắt buộc, sau MVP)

| Hướng | Nội dung | Công sức | Vì sao đáng làm |
| --- | --- | --- | --- |
| E2 – Quét số vòng mỗi lệnh trên FPGA | 1, 2, 3, 6 vòng/lệnh; đo LUT, Fmax, cycles/byte | \~2 ngày | Bài (1) chỉ đánh giá đánh đổi này trên ASIC; ít rủi ro nhất |
| E1 – Xử lý hazard bằng phần cứng | Thêm stall tối đa 2 chu kỳ (hoặc forwarding) trước lệnh Ascon-p, bỏ ràng buộc lập trình | \~3–4 ngày | Bài (1) nêu hai cách này nhưng chưa làm; đóng góp vi kiến trúc rõ ràng |
| E3 – Lệnh sigma của bài (2) trên cùng CV32E40P | So stateless với stateful trên cùng lõi, cùng board | \~4–5 ngày | So sánh công bằng hai trường phái |

Mặc định chọn E2 (ít rủi ro, khoảng 2 ngày); nếu MVP xong trước 18/12 thì có thể chọn E1. Phần mở rộng bắt buộc, gồm 2 bậc: bậc 1 là một hướng ở bảng trên, tự đánh giá lại; bậc 2 (nếu xong bậc 1) là hướng tự nghĩ, so sánh với bài báo.

**Chốt 09/12: nhắm mức cao = MVP + E2 + E1** (≈ 120 h; mức tối đa thêm E3 + hướng tự nghĩ ≈ 160 h, không kịp). Điểm rẽ T6 18/12: PA1 đúng 1089 KAT TRÊN KIT → làm E2 (19–20/12) rồi E1 (21–25/12); chưa đạt → 19–20/12 sửa PA1, 21–23/12 E2, bỏ E1. Đến 26/12 dồn giờ cho sản phẩm (đóng băng code); quyển chỉ ghi mục ngắn sau mỗi mốc, viết hoàn chỉnh 27/12 – 12/1.

## Lịch theo giai đoạn và các mốc kiểm tra

Mỗi tuần có một mốc đo được bằng mắt (mô phỏng chạy, KAT đúng, có số liệu). Trượt mốc nào thì xử lý ngay theo bảng rủi ro, không để dồn sang tuần sau. Lịch dưới đây đã chỉnh ngày 26/11 theo tốc độ thực tế: khoảng 5 ngày làm việc mỗi tuần, mỗi chủ đề học nền mất khoảng 1 ngày. Mốc 27/12 giữ nguyên, 26/12 là ngày dự phòng.

&#91;embedded content: lịch theo giai đoạn · 21/11/2026 – 12/1/2027\]

M4 (21/12) là mốc MVP: tái hiện xong bài (1) trên board. Trễ M4 thì chọn hướng ít rủi ro nhất (E2) để vẫn có phần mở rộng trước 27/12, vì phần này bắt buộc.

### Giai đoạn 1 (21/11 – 3/12): học nền, hiểu bài (1), dựng RAM và chạy C

Bạn đã chạy được CV32E40P trên PYNQ-Z2 (đọc/ghi giá trị 42, hiển thị ra LED). Giữ lõi này nếu nó qua được bảng kiểm tra dưới đây. Phần thời gian tiết kiệm được ưu tiên cho việc dựng lại bộ nhớ và luồng C; RTL lệnh Ascon-p chỉ bắt đầu sớm nếu còn dư thời gian (không tính vào M1).

| Tiêu chí giữ lõi hiện có | Cách kiểm tra | Nếu không đạt |
| --- | --- | --- |
| Là mã gốc của openhwgroup, biết tag hoặc commit | Xem nguồn tải về, CHANGELOG, phần header của file | Ghi rõ nguồn; nếu là bản người khác đã sửa nhiều thì tải lại tag v1.8.x, giữ wrapper và XDC của bạn |
| `COREV_PULP=0`, `FPU=0` | Tham số khi khởi tạo `cv32e40p_top` hoặc `cv32e40p_core` | Đặt về 0. Khi bật PULP, vùng custom-0 bị các lệnh `cv.*` chiếm, trùng opcode của bài (1) |
| Register file kiểu flip-flop | Project dùng `cv32e40p_register_file_ff.sv`, không dùng bản latch | Thay bằng bản FF; bài (1) sửa chính file này |
| Clock gate dành cho FPGA | File mô phỏng `cv32e40p_sim_clock_gate.sv` không nằm trong tập tổng hợp | Thay bằng module FPGA |
| Chương trình thử là C biên dịch bằng GCC (có stack, biến toàn cục) | Có `crt0.S`, `link.ld`, biến trong `.data`/`.bss` chạy đúng | Dựng luồng GCC → `.mem` |
| Đọc được `mcycle` | `csrr` trong chương trình thử, hiển thị ra LED hoặc VIO | Kiểm tra cấu hình CSR |
| Chạy được cùng thiết kế trong XSim | Testbench dùng đúng top và file `.mem` của board | Viết testbench; tuần 3 sẽ debug lệnh mới chủ yếu bằng mô phỏng |

Quy tắc tick: chỉ tick một việc khi đã có bằng chứng ghi trong notes/ (số đo, log, file). Việc mới xong một phần thì ghi tiến độ ở cuối dòng, ví dụ (4/7).

- [ ] Đọc kỹ bài (1); tải zip repo `riscv_asconp_accelerator` (các phần `hw_core`, `sw`) – (bài: đã đọc xong 29/11; repo: chưa tải)
- [ ] Xem lịch sử commit của `hw_core` trên GitHub, lập danh sách file và đoạn RTL bị sửa so với RI5CY gốc
- [ ] Đọc SP 800-232 phần Ascon-p và Ascon-AEAD128; ghi các khác biệt so với Ascon v1.2 (bài 5)
- [ ] Kiểm tra lõi đang có theo bảng trên; ghi lại tag, tham số, danh sách file để đưa vào báo cáo (5/7 tiêu chí: nguồn/tag, tham số, regfile FF, clock gate, testbench XSim dùng đúng top + .mem; còn: chương trình C có crt0, đọc mcycle)
- [x] Dựng lại bộ nhớ: một RAM dual-port khoảng 32 KB dùng chung cho lệnh và dữ liệu, có byte-enable, khởi tạo bằng `$readmemh("firmware.mem")`; thanh ghi kết quả tách riêng (vd `0x1000_0000`) nối ra LED và VIO. Làm trước khi chạy chương trình C đầu tiên
- [ ] Bổ sung phần còn thiếu (testbench XSim, luồng C, `mcycle`) – (testbench XSim: xong; luồng C, mcycle: chưa)
- [ ] Bắt đầu RTL khối 1 vòng Ascon-p và unit testbench (làm thêm nếu dư thời gian, hợp nhất ngay sau buổi đọc SP 800-232; hạn cứng tuần 3, không tính vào M1)
- [ ] Viết nháp Chương 1

**M1 (3/12):** lõi hiện có đạt bảng kiểm tra, chạy chương trình C cả trong XSim lẫn trên board; có danh sách thay đổi RTL của bài (1).

### Giai đoạn 2 (4/12 – 10/12): PA0 tự viết và đưa hệ thống lên board

- [ ] PA0: `asconaead128` tự viết bằng C (tham khảo ascon-c, thêm ~2–3 ngày), chạy bare-metal, tối thiểu 5 vector KAT, đo `mcycle` với 16/64/256/1024/1536 byte
- [ ] Từ bản C tự viết, làm thêm biến thể Ascon-128 v1.2; biên dịch với -O3 và -Os, giống mốc so sánh của bài (1)
- [ ] Thêm VIO (số chu kỳ, cờ pass) vào thiết kế board đang có; chạy PA0 trên PYNQ-Z2
- [ ] Đọc bài (2), (3), survey; viết Chương 2

**M2 (10/12):** PA0 đúng KAT trên board, có bảng số chu kỳ PA0.

### Giai đoạn 3 (11/12 – 16/12): tự xây lệnh Ascon-p của bài (1)

- [ ] Hiện thực (hoặc hoàn thiện, nếu đã bắt đầu sớm) khối 1 vòng Ascon-p (hằng số vòng, đảo endian); unit testbench so với kết quả C
- [ ] Sửa decoder (custom-0, funct3 = 3), register file (mux 10 thanh ghi x12–x17, x28–x31), nối tín hiệu trong id\_stage
- [ ] Testbench chạy chuỗi lệnh Ascon-p, so state sau p12 với C
- [ ] Chạy assembly Ascon-128 v1.2 tự viết (theo cách tổ chức của bài (1)) trong XSim, so số chu kỳ mỗi khối với bài (15 chu kỳ/khối mã hóa)
- [ ] Viết Chương 3 phần đặc tả PA1

**M3 (16/12):** lệnh Ascon-p đúng trong XSim, số chu kỳ khớp hoặc giải thích được chênh lệch so với bài (1).

### Giai đoạn 4 (17/12 – 21/12): Ascon-AEAD128 bằng lệnh mới, lên board

- [ ] Viết mode Ascon-AEAD128 bằng assembly tự viết (tham khảo cách tổ chức mã của bài (1)): rate 128 bit, p12/p8, IV mới, little-endian
- [ ] Chạy KAT trong XSim rồi trên board
- [ ] Đo cycles/byte, LUT/FF, WNS/Fmax cho PA0 và PA1; điền bảng đối chiếu bài (1), (2)
- [ ] Hoàn thiện nháp Ch.1–3 và gửi thầy xem

**M4 (21/12), MVP:** tái hiện hoàn chỉnh trên board, có số liệu.

### Giai đoạn 5 (22/12 – 27/12): mở rộng bậc 1 (mặc định E2) và đo toàn bộ; 26/12 dự phòng

- [ ] Chọn E1, E2 hoặc E3 (mục Kiến trúc); hiện thực, chạy KAT, đo
- [ ] Đo lại toàn bộ các phương án cùng cấu hình; đọc bài (4), (6), (7) để viết phần thảo luận
- [ ] Điền đủ bảng số liệu, chụp hình; đóng băng code (nén zip có ghi ngày)

**M5 (27/12):** thầy duyệt bảo vệ – demo trên board, thiết kế, số liệu đầy đủ (gồm phần mở rộng), báo cáo nháp; code đã đóng băng.

### Sau 27/12: viết quyển báo cáo (1/1 – 12/1/2027)

- [ ] Viết Chương 4 (kết quả, thảo luận) và Chương 5
- [ ] Tóm tắt, mục lục, tài liệu tham khảo; đối chiếu mẫu trình bày của Trường
- [ ] Đọc soát, gửi thầy; làm slide nếu còn thời gian

**M6 (12/1/2027):** nộp báo cáo.

## Dùng tài liệu hiện có

Đọc theo thứ tự ưu tiên dưới đây. Bài (1) đọc kỹ toàn bộ, song song với mã nguồn; các tài liệu khác chỉ đọc phần phục vụ một việc cụ thể. Tổng thời gian đọc khoảng 10–12 giờ, dồn vào tuần 1–2.

| Thứ tự | Tài liệu | Đọc phần nào | Dùng cho | Chương | Tuần |
| --- | --- | --- | --- | --- | --- |
| 1 | (1) Steinegger & Primas, A Fast and Compact RISC-V Accelerator for Ascon and Friends (CARDIS 2020, ePrint 2020/1083) | Toàn bài + repo mã nguồn | Đặc tả PA1, số liệu để kiểm tra tái hiện | 2, 3, 4 | 1 |
| 2 | NIST SP 800-232, kèm (5) Ascon v1.2 để biết khác biệt | Ascon-p, Ascon-AEAD128, thứ tự byte, padding | Mode Ascon-AEAD128, KAT | 2 | 1 |
| 3 | (2) Cheng et al., RISC-V ISE for Lightweight Symmetric Cryptography (TCHES 2023) | Mục Ascon, các bảng kết quả, cách đo | Đối chiếu kết quả; hướng E3 | 2, 4 | 2 |
| 4 | (3) LASCAS 2024, AEAD acceleration via RISC-V ISE | Bảng benchmark, cách cân hiệu năng với diện tích | Mẫu bảng và biểu đồ Ch.4 | 4 | 2 |
| 5 | Survey RISC-V ISA extensions | Phân loại cách mở rộng tập lệnh | Tổng quan Ch.2 | 2 | 2 |
| 6 | (4) Scientific Reports 2026, serialized Ascon | Kiến trúc tuần tự, bảng kết quả FPGA | So sánh với bộ tăng tốc độc lập (không phải ISE) | 2, 4 | 4 |
| 7 | (6) ARVIS, IEEE Access 2026 | Cách đánh giá lệnh theo workload | Lập luận speedup so với tài nguyên | 2, 4 | 4 |
| 8 | (7) Runtime-reconfigurable ISE, ScienceDirect 2026 | Kiến trúc, chi phí gọi bộ tăng tốc | Thảo luận, hướng phát triển | 2, 5 | 5 |
| Khi cần | Digital Design and Computer Architecture (Harris & Harris) | Ch.6 định dạng lệnh; Ch.7 pipeline, hazard, forwarding; Ch.3 timing | Hiểu ràng buộc hazard của bài (1), đọc báo cáo timing | 2, 3 | 1–3 |
| Khi cần | Tài liệu System on Chip | Cách gắn bộ tăng tốc (tightly vs loosely coupled), bản đồ bộ nhớ | Lập luận chọn ISE thay vì coprocessor; thiết kế hệ thống | 2, 3 | 2 |

Với 7 bài báo, ghi mỗi bài thành một dòng trong bảng ghi chép: lõi xử lý, thuật toán, kiểu lệnh (stateless/stateful), số lệnh mới, nền tảng (ASIC/FPGA), speedup, tài nguyên thêm. Bảng này dùng thẳng cho mục các nghiên cứu liên quan và phần so sánh.

Tài liệu cần tải thêm (đều miễn phí, là nguồn trích dẫn chính):

- [NIST SP 800-232](https://csrc.nist.gov/pubs/sp/800/232/final): đặc tả Ascon-AEAD128, ban hành tháng 8/2025. Cần phần Ascon-p, Ascon-AEAD128, phụ lục về thứ tự bit little-endian.
- [CV32E40P User Manual](https://docs.openhwfoundation.org/projects/cv32e40p-user-manual/en/latest/integration.html): mục Integration, Pipeline, Performance Counters.
- Đặc tả RISC-V Unprivileged: bảng opcode (vùng custom-0/1).
- PYNQ-Z2 reference manual và master XDC.
- Hướng dẫn AMD: UG901 (tổng hợp, hỗ trợ SystemVerilog), UG900 (mô phỏng XSim), UG908 (nạp board, ILA/VIO).

## Cấu trúc báo cáo và số liệu cần thu

Báo cáo đi theo 5 chương bám sát 5 nội dung trong phiếu. Đối chiếu với mẫu ĐATN của Trường và ý kiến thầy Khánh trước khi chốt.

1. **Giới thiệu đề tài**: bài toán mật mã trên thiết bị IoT hạn chế tài nguyên, mục tiêu, phạm vi, đóng góp. Viết tuần 1.
2. **Cơ sở lý thuyết và khảo sát**: RISC-V và cơ chế mở rộng tập lệnh, CV32E40P, Ascon-AEAD128, các nghiên cứu liên quan (từ 7 bài báo), phương pháp đánh giá trên FPGA. Viết tuần 1–2.
3. **Phân tích và thiết kế**: kết quả profiling bản cơ sở, lý do chọn phép toán, bảng mã hóa lệnh, đặc tả lệnh Ascon-p tái hiện từ bài (1), hướng tự mở rộng, kiến trúc hệ thống trên FPGA. Viết tuần 3–4.
4. **Hiện thực, thử nghiệm và đánh giá**: RTL, firmware, testbench, kết quả KAT, các bảng số liệu bên dưới, thảo luận. Viết tuần 5–6.
5. **Kết luận và hướng phát triển**. Viết tuần 6.

Các bảng số liệu phải có trong Chương 4 (thu cho PA0, PA1 và hướng mở rộng đã chọn (E1/E2/E3)):

| Bảng | Cột cần đo | Lấy từ đâu |
| --- | --- | --- |
| Tính đúng đắn | Số KAT đúng / tổng, trên XSim và trên board; cả mã hóa và giải mã | Firmware tự so sánh với KAT, cờ pass/fail qua VIO |
| Hiệu năng | Chu kỳ cho p12 và p8; chu kỳ mã hóa 16, 64, 256, 1024, 1536 byte; cycles/byte; speedup so với PA0 | CSR `mcycle` đọc trước/sau, kiểm tra chéo bằng dạng sóng XSim |
| Tài nguyên và tần số | LUT, FF, BRAM, DSP; % tăng so với lõi gốc; WNS; Fmax; công suất ước tính | `report_utilization -hierarchical`, `report_timing_summary`, `report_power` |
| Đối chiếu tái hiện | Chu kỳ/khối và cycles/byte (1536 byte) của Ascon-128 v1.2; speedup so với C -O3; % diện tích tăng, đặt cạnh số của bài (1) và bài (2) | Số đo của bạn + bảng trong bài, ghi rõ khác nền tảng |
| Kích thước mã | `.text` của hàm Ascon (byte) | `riscv-none-elf-size` |

Chỉ số suy ra: Fmax ≈ 1 / (T − WNS); throughput (Mbps) = f (MHz) × 8 / cycles-per-byte; hiệu suất = throughput / LUT. Chụp sẵn hình: sơ đồ khối, dạng sóng XSim của lệnh mới, cửa sổ VIO, ảnh board.

## Rủi ro và phương án dự phòng

Rủi ro lớn nhất là mất nhiều ngày để CV32E40P chạy được trong Vivado. Vì vậy tuần 1 dồn toàn lực vào việc này. Quy tắc chung: kẹt quá 1 ngày thì hỏi thầy hoặc bạn cùng nhóm, không ôm một mình.

| Rủi ro | Dấu hiệu sớm | Xử lý |
| --- | --- | --- |
| CV32E40P không elaborate được trong XSim hoặc không tổng hợp được | Lỗi package, `include`, clock gate vào ngày 2–3 | Thêm file đúng thứ tự theo manifest `.flist` (package trước), khai báo include dir, thay clock gate; dùng một tag phát hành |
| Tự thiết kế lại thay đổi RTL của bài (1) trên CV32E40P v1.8 khó hơn dự kiến | Sau 3 ngày tuần 3 vẫn chưa ghép được decoder và register file | Dùng thẳng `hw_core` (KHÔNG được, theo quy định tự viết) → thu hẹp về phạm vi tối thiểu (decoder + mux 10 thanh ghi + khối 1 vòng), debug từng phần bằng unit testbench, báo thầy sớm |
| Mã `sw` của bài không biên dịch được bằng GCC dựng sẵn | Lỗi assembler ở lệnh tùy chỉnh | Viết lại lệnh bằng `.insn i 0x0B, 3, ...` hoặc `.word` |
| Vi phạm ràng buộc hazard của bài (1) | State sai ngẫu nhiên, chỉ sai ở một số độ dài thông điệp | Kiểm tra 2 lệnh ngay trước mỗi Ascon-p, chèn `nop` nếu cần; đây cũng là lý do cho hướng E1 |
| Nhầm Ascon v1.2 với Ascon-AEAD128 | KAT không khớp dù hoán vị đúng | Ascon-AEAD128 (SP 800-232) dùng little-endian, IV `0x00001000808C0001`, rate 128 bit, p12/p8. Dùng KAT v1.2 để đối chiếu bài (1), KAT `asconaead128` cho đề tài; kiểm tra riêng hoán vị trước |
| Timing không đạt | WNS âm sau implementation | Giữ 25 MHz; tìm đường găng bằng report_timing, thêm pipeline hoặc giảm số vòng/lệnh nếu cần; ghi nhận đây là kết quả đánh giá trên FPGA |
| Không xem được kết quả trên board | VIO không hiện, LED không sáng | Kiểm tra jumper JTAG, file `.ltx`, reset; thêm ILA bắt PC và bus dữ liệu |
| Trễ tiến độ | Chưa qua M2 vào 10/12 | Không được bỏ phần mở rộng (bắt buộc): thu hẹp về E2, ít rủi ro nhất; báo cáo để 1/1 – 12/1 |
