# Mở rộng tập lệnh RISC-V (CV32E40P) tăng tốc Ascon-AEAD128 trên PYNQ-Z2

Đồ án tốt nghiệp – Lê Hữu Hiếu (20225315), GVHD: Nguyễn Kim Khánh.

Lõi CV32E40P v1.8.3 được thêm lệnh `asconp` (opcode custom-0 `0x0B`, funct3 = 3, imm[7:0] = hằng số vòng đầu,
imm[10:8] = số vòng − 1). Mỗi lệnh tính tới N vòng hoán vị Ascon-p trên trạng thái 320 bit nằm cố định trong 10 thanh ghi
`{x13,x12} {x15,x14} {x17,x16} {x29,x28} {x31,x30}`. Ascon-AEAD128 theo NIST SP 800-232.

**Cấu hình chính (mặc định, chốt 19/12): N = 2 vòng mỗi lệnh (E2) + lõi tự phát hiện xung đột (E1).**
Bản tái hiện bài báo (1 vòng mỗi lệnh, phần mềm tự tránh xung đột) vẫn build được bằng tham số `1 0` (xem mục Phần mở rộng).

## Thư mục

| Thư mục | Nội dung |
| --- | --- |
| `hw/rtl/cv32e40p/` | Lõi CV32E40P (gốc ở tag git `core_original`; bản tái hiện sửa 3 tệp: decoder, id_stage, register_file_ff; E1 (cấu hình chính) thêm controller – xem `git diff core_original -- hw/rtl/cv32e40p`) |
| `hw/rtl/asconp/` | `ascon_round.sv`: mạch tổ hợp 1 vòng Ascon-p; `ascon_rounds.sv`: N vòng nối tiếp (E2); `ascon_pkg.sv`: cấu hình |
| `hw/rtl/soc/` | SoC: RAM 32 KB, 8 ô kết quả ở `0x1000_0000`, đỉnh `pynq_z2_top.sv` (clk_wiz 125 → 25 MHz, VIO, reset) |
| `hw/tb/` | Testbench XSim (`tb_bench_aead.sv` chạy chương trình đo) |
| `hw/scripts/` | `sim_bench.ps1` (XSim dòng lệnh), `build_bitstream.tcl` (dựng bitstream không cần project Vivado) |
| `sw/baseline/` | PA0: Ascon-AEAD128 viết bằng C |
| `sw/asconp/` | PA1: bản 1 `ascon_aead_isa.c` (thay hoán vị bằng lệnh mới), bản 2 `ascon_aead_asm.c` (vòng lặp khối bằng hợp ngữ) |
| `sw/tests/` | `bench_aead.c` (1089 KAT + thông điệp dài + đo chu kỳ), `hazard_test.c` (E1), `perf_extra.c` (p12/p8, có AD), chương trình đáp án chạy trên PC |
| `notes/` | Nhật ký, số liệu đo (`measurements.md`), lỗi đã gặp |
| `report/` | Nháp quyển LaTeX |

## Công cụ

Vivado 2026.1 (XC7Z020-1CLG400), xPack GCC 15.2.0 `riscv-none-elf-gcc` (`-march=rv32imc_zicsr -mabi=ilp32 -O2`),
MinGW GCC cho các chương trình đáp án trên PC. Các lệnh dưới đây chạy trong PowerShell, từ thư mục gốc repo.

## Tái hiện kết quả

**1. Đáp án trên PC** (Ascon C với 1089 KAT chính thức; CRC-32 của thông điệp dài)

```
gcc -O2 -std=c99 -o sw/build/kat_check.exe sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/kat_check_pc.c
sw/build/kat_check.exe ref/kat/LWC_AEAD_KAT_128_128.txt      # Ma hoa 1089/1089 | Giai ma 1089/1089 | Tu choi 1089/1089
gcc -O2 -std=c99 -o sw/build/long_ref.exe sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/long_ref_pc.c
sw/build/long_ref.exe                                         # bảng LONG_CRC dùng trong bench_aead.c
```

**2. Build chương trình cho CV32E40P** → `sw/build/firmware.mem`

```
# PA1 bản 2, cấu hình chính N = 2 + E1 (mặc định)
powershell -ExecutionPolicy Bypass -File sw/build.ps1 sw/tests/bench_aead.c sw/asconp/ascon_aead_asm.c
# PA1 bản 2, bản tái hiện (1 vòng, có nop) – chạy trên phần cứng 1 0
powershell -ExecutionPolicy Bypass -File sw/build.ps1 -DASCON_RPI=1 -DASCON_HW_HZ=0 sw/tests/bench_aead.c sw/asconp/ascon_aead_asm.c
# PA0 (C thuần)
powershell -ExecutionPolicy Bypass -File sw/build.ps1 sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/bench_aead.c
```

**3. Mô phỏng** (PA1 bản 2 ≈ 20 phút, PA0 ≈ 1 giờ). Mặc định phần cứng N = 2 + E1; bản tái hiện thêm `-Rounds 1 -Hazard 0`.

```
powershell -ExecutionPolicy Bypass -File hw/scripts/sim_bench.ps1 sw/build/firmware.mem
```

**4. Bitstream** (≈ 20 phút) → `build_hw/pynq_z2_top.bit`, `.ltx`, báo cáo tài nguyên/định thời. Mặc định N = 2 + E1; bản tái hiện thêm `1 0` ở cuối.

```
F:\2026.1\Vivado\bin\vivado.bat -mode batch -source hw/scripts/build_bitstream.tcl -tclargs sw/build/firmware.mem build_hw
```

Phần mềm và phần cứng phải cùng cấu hình: firmware mặc định (2 vòng/lệnh) chạy trên phần cứng 1 vòng sẽ gặp lệnh không hợp lệ.
Firmware bản tái hiện chạy được trên mọi phần cứng.

**5. Chạy trên kit:** Hardware Manager → Program Device (chọn `.bit` và `.ltx`) → nhấn BTN0 → đọc 8 ô trong cửa sổ VIO
(cắm dây mạng cho kit để nguồn 125 MHz ổn định).

## Kết quả mong đợi (XSim)

| Ô | N = 2 + E1 (chính) | Tái hiện (1 0) | Ý nghĩa |
| --- | --- | --- | --- |
| 0 | `600D600D` | `600D600D` | Mọi kiểm tra đúng (1089 KAT mã hoá/giải mã/từ chối + 5 thông điệp dài); sai → `BAD0nnnn` |
| 1 | `A9EC2C35` | `A9EC2C35` | CRC-32 bản mã ‖ thẻ của 1089 KAT |
| 2–6 | `3E6` `445` `541` `931` `BD1` | `3EF` `45E` `58A` `A3A` `D5A` | Chu kỳ mã hoá 0 / 64 / 256 / 1024 / 1536 B (AD rỗng, đã trừ 4 chu kỳ đo) |
| 7 | `D5E` | `EFC` | Chu kỳ giải mã 1536 B |

1536 B, cấu hình chính: 3 025 chu kỳ (1,97 chu kỳ/byte), nhanh hơn PA0 `-O2` 59,32 lần; 21 chu kỳ mỗi khối 16 B.
Bản tái hiện: 3 418 chu kỳ (2,23 chu kỳ/byte), 52,50 lần; 25 chu kỳ mỗi khối.
Số liệu đầy đủ (PA0, PA1 bản 1, tài nguyên, định thời): `notes/measurements.md`.

## Phần mở rộng E1, E2 (chọn khi build, mặc định N = 2 + E1)

| Tham số | Phần cứng (`sim_bench.ps1` / `build_bitstream.tcl`) | Phần mềm (cờ GCC) |
| --- | --- | --- |
| E2: số vòng tối đa mỗi lệnh N = 1, 2, 4, 8 (mặc định 2) | `-Rounds N` / tham số thứ 3 | `-DASCON_RPI=N` (≤ N phần cứng, mặc định 2) |
| E1: lõi tự dừng khi xung đột (mặc định bật) | `-Hazard 0/1` / tham số thứ 4 | `-DASCON_HW_HZ=0/1` (1 = bỏ `nop` chèn tay, mặc định 1) |

```
# ví dụ N = 4 + E1
powershell -ExecutionPolicy Bypass -File sw/build.ps1 -DASCON_RPI=4 -DASCON_HW_HZ sw/tests/bench_aead.c sw/asconp/ascon_aead_asm.c
powershell -ExecutionPolicy Bypass -File hw/scripts/sim_bench.ps1 sw/build/firmware.mem -Rounds 4 -Hazard 1
F:\2026.1\Vivado\bin\vivado.bat -mode batch -source hw/scripts/build_bitstream.tcl -tclargs sw/build/firmware.mem build_hw_n4 4 1
```

Mã hoá 1536 B (XSim): N = 1: 3 418; N = 2 + E1: 3 025; N = 4 + E1: 2 827; N = 8 + E1: 2 729 chu kỳ (`notes/measurements.md`).

## Quy tắc khi viết mã dùng `asconp` (bản tái hiện, không có E1)

Lõi không tự phát hiện xung đột dữ liệu với lệnh `asconp`. Mỗi khối hợp ngữ có `nop` ở đầu và cuối;
trong vòng lặp, dữ liệu nạp vào thanh ghi tạm rồi mới XOR vào trạng thái; lệnh liền trước/sau chuỗi `asconp`
không đọc/ghi 10 thanh ghi trạng thái.
