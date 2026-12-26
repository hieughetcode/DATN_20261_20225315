# Nấc 1 – Kịch bản kiểm tra lõi CV32E40P gốc

## 1. Mục đích

Kiểm tra lõi CV32E40P chưa sửa (tag git `core_original`) thực thi đúng tập lệnh cơ sở RV32I và một bài tính có dùng phép nhân. Đây là nền cho các nấc sau: nếu lõi gốc sai thì mọi số đo sau đó đều không dùng được.

## 2. Cấu hình

| Mục       | Giá trị                                                                   |
| --------- | ------------------------------------------------------------------------- |
| Lõi       | CV32E40P v1.8.3, `git diff core_original -- hw/rtl/cv32e40p` rỗng         |
| Firmware  | `sw/tests/rv32i_test.c`, GCC 15.2, `-march=rv32imc_zicsr -mabi=ilp32 -O2` |
| Mô phỏng  | XSim, testbench `hw/tb/tb_rv32i_test.sv`                                  |
| Phần cứng | PYNQ-Z2, 25 MHz, đọc 8 ô kết quả bằng VIO                                 |

## 3. Cách chương trình báo kết quả

Chương trình ghi 8 ô ở địa chỉ `0x1000_0000 + 4*i`. Ô 0 được ghi **sau cùng**, làm tín hiệu "đã chạy xong". Testbench và VIO cùng đọc 8 ô này.

## 4. Phần 1 – Bảy nhóm lệnh RV32I (ô 1)

Mỗi nhóm có nhiều ca thử. Nhóm chỉ được tính đúng khi **mọi ca** đều đúng. Khi đó bit tương ứng trong ô 1 được bật, nên đúng cả 7 nhóm thì ô 1 = `0x7F`.

| Bit | Nhóm            | Ca thử (đầu vào → kết quả đúng)                                                                           |
| --- | --------------- | --------------------------------------------------------------------------------------------------------- |
| 0   | Số học          | 100 + 200 = 300; 0xFFFFFFFF + 1 = 0 (tràn); 500 − 200 = 300; 0 − 1 = 0xFFFFFFFF                           |
| 1   | Logic           | 0xFF00FF00 AND 0x0F0F0F0F = 0x0F000F00; OR = 0xFF0FFF0F; XOR = 0xF00FF00F                                 |
| 2   | Dịch bit        | 1 << 10 = 1024; 0x80000000 >> 4 (logic) = 0x08000000; 0x80000000 >> 4 (số học) = 0xF8000000               |
| 3   | So sánh         | −5 < 3 (có dấu) đúng; 3 < −5 sai; 3 < 0xFFFFFFFB (không dấu) đúng                                         |
| 4   | Load/Store      | ghi/đọc word 0x12345678; halfword 0x8234; byte 0xAB, 0xCD                                                 |
| 5   | Rẽ nhánh        | 42 = 42; 42 ≠ 43; −10 < 5; 5 ≥ −10; 5 < 0xFFFFFFF0 (không dấu); 0xFFFFFFF0 ≥ 5 (không dấu)                |
| 6   | Nạp hằng / nhảy | `lui 0xABCDE` → 0xABCDE000; nhảy và gọi hàm kiểm tra gián tiếp (sai thì chương trình không chạy tới cuối) |

Các ca biên được chọn có chủ đích: tràn số, bit dấu (0x80000000), cùng một mẫu bit nhưng hiểu có dấu hoặc không dấu cho kết quả ngược nhau.

**Lệnh có thật trong mã máy** (đối chiếu `firmware_rv32i.lst`):
`add, sub, and, or, xor, ori, sll, srl, sra, slt, lw, sw, sh, sb, lhu, lbu, beq, bne, blt, bge, bltu, bgeu, lui, auipc, jal`.
Bốn lệnh `sltu, lh, lb, jalr` **không xuất hiện**, vì compiler `-O2` đã thay bằng lệnh khác hoặc gộp hàm.

## 5. Phần 2 – Nhân ma trận 4×4 (ô 2–7)

A = B = ma trận các số 1..16 xếp theo hàng. Chương trình tính C = A × B bằng 3 vòng lặp lồng nhau (64 phép nhân, lệnh `mul`).

```
A = B = |  1  2  3  4 |       C = A × B = |  90 100 110 120 |  tổng hàng = 420
        |  5  6  7  8 |                   | 202 228 254 280 |              964
        |  9 10 11 12 |                   | 314 356 398 440 |             1508
        | 13 14 15 16 |                   | 426 484 542 600 |             2052
                                                             tổng toàn bộ = 4944
```

Ví dụ tính tay: C[0][0] = 1·1 + 2·5 + 3·9 + 4·13 = 1 + 10 + 27 + 52 = 90.

Lệnh `mul` thuộc mở rộng M, không thuộc RV32I. Phần này kiểm tra thêm bộ nhân của lõi.

## 6. Bảng giá trị VIO

| Ô   | Hex đúng   | Thập phân | Ý nghĩa                                                  | Kit 25/12/2026 |
| --- | ---------- | --------- | -------------------------------------------------------- | -------------- |
| 0   | `600D600D` |           | Ô 1 = 0x7F **và** 4 tổng hàng đúng; ngược lại `BAD00000` | `600D_600D`    |
| 1   | `0000007F` | 127       | 7 bit = 7 nhóm lệnh đúng                                 | `0000_007F`    |
| 2   | `000001A4` | 420       | Tổng hàng 0 của C                                        | `0000_01A4`    |
| 3   | `000003C4` | 964       | Tổng hàng 1                                              | `0000_03C4`    |
| 4   | `000005E4` | 1 508     | Tổng hàng 2                                              | `0000_05E4`    |
| 5   | `00000804` | 2 052     | Tổng hàng 3                                              | `0000_0804`    |
| 6   | `00001350` | 4 944     | Tổng toàn bộ C                                           | `0000_1350`    |
| 7   | `00000001` | 1         | Cờ ma trận đúng                                          | `0000_0001`    |

## 7. Kết quả

| Kiểm tra           | Kết quả                                                           |
| ------------------ | ----------------------------------------------------------------- |
| XSim               | `So luong PASS: 12/12`, mã kết thúc 0x600D600D                    |
| Kit (VIO)          | 8 ô trùng bảng trên, trùng XSim                                   |
| Tài nguyên `cpu_i` | 4 308 LUT, 2 062 FF, 5 DSP                                        |
| Tổng hệ thống      | 5 648 LUT, 4 608 FF                                               |
| Timing             | WNS 17,473 ns, WHS 0,054 ns → Fmax = 1 / (40 − 17,473) ≈ 44,4 MHz |

Tài nguyên lõi trùng với lần build bằng chương trình Ascon: firmware chỉ nằm trong BRAM, không làm thay đổi mạch của lõi.

## 8. Tái hiện

```powershell
git diff core_original --stat -- hw/rtl/cv32e40p          # phải rỗng
powershell -ExecutionPolicy Bypass -File sw/build.ps1 sw/tests/rv32i_test.c
powershell -ExecutionPolicy Bypass -File hw/scripts/sim_bench.ps1 -Mem sw/build/firmware.mem
cd build_sim
F:\2026.1\Vivado\bin\xvlog.bat -sv F:\DATN\hw\tb\tb_rv32i_test.sv
F:\2026.1\Vivado\bin\xelab.bat -debug off -timescale 1ns/1ps tb_rv32i_test -s rv32i_sim
F:\2026.1\Vivado\bin\xsim.bat rv32i_sim -R
```

Vivado: Reset Runs → Generate Bitstream → Report Utilization (Hierarchy, dòng `cpu_i`) và Report Timing Summary → nạp kit, đọc `hw_vio_1`.
