# Setup – nguồn mã và cấu hình project

## Lệnh hay dùng (copy, không cần nhớ)
Trước khi gõ: bộ gõ để **E** (tiếng Anh); terminal VS Code mở bằng `` Ctrl + ` ``; luôn đứng ở `F:\DATN` (gõ `cd F:\DATN`).

| Muốn                      | Lệnh                                                                              |
| ------------------------- | --------------------------------------------------------------------------------- |
| Dịch file .S/.c ra mã máy | `riscv-none-elf-gcc -march=rv32imc_zicsr -mabi=ilp32 -c sw/TEN.S -o sw/TEN.o`     |
| Xem mã máy (hex + lệnh)   | `riscv-none-elf-objdump -d sw/TEN.o`                                              |
| Dịch C ra assembly để đọc | `riscv-none-elf-gcc -march=rv32imc_zicsr -mabi=ilp32 -O2 -S sw/TEN.c -o sw/TEN.s` |
| Xem kích thước code       | `riscv-none-elf-size sw/TEN.o`                                                    |
| Xem file trong thư mục    | `ls sw`                                                                           |
| **Build C → firmware.mem** | `powershell -ExecutionPolicy Bypass -File sw/build.ps1 sw/tests/TEN.c` (nhiều file: `a.c,b.c`) |
| Xem ký hiệu và địa chỉ    | `riscv-none-elf-nm sw/build/firmware.elf`                                          |
| Chạy lại mô phỏng sau khi build | Vivado: nút **Relaunch Simulation** (không cần add lại file)                 |
| **Mô phỏng bench không mở GUI** (12/12) | `powershell -ExecutionPolicy Bypass -File hw/scripts/sim_bench.ps1 sw/build/firmware.mem` → build_sim/ |
| **Dựng bitstream không cần project** (12/12) | `F:\2026.1\Vivado\bin\vivado.bat -mode batch -source hw/scripts/build_bitstream.tcl -tclargs sw/build/firmware.mem build_hw` → .bit + .ltx + báo cáo |
| Đáp án thông điệp dài (PC) | `gcc -O2 -std=c99 -o sw/build/long_ref.exe sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/long_ref_pc.c` |

Build PA1 bản 2 (kit): `sw/build.ps1 sw/tests/bench_aead.c sw/asconp/ascon_aead_asm.c` (thứ tự file đổi địa chỉ hàm; từ 12/12 vòng lặp asm có `.balign 4` nên số chu kỳ không phụ thuộc thứ tự).

Luồng build (sw/build.ps1): `crt0.S + *.c` → gcc (`-O2 -nostdlib -ffreestanding -T sw/common/link.ld`) → `firmware.elf` → `objcopy -O verilog --verilog-data-width=4` → `firmware.mem` (+ `firmware.lst` disassembly, bảng `size`). Vivado: sim source `sw/build/firmware.mem` (không copy vào project); `INIT_FILE = "firmware.mem"` trong cv32e40p_system_top.sv.

Đo chu kỳ: `csrw mcountinhibit, zero` trước (reset = tắt đếm) → `csrr x, mcycle` 2 lần rồi trừ; chi phí đo = 4 chu kỳ (xem measurements.md).

GCC cho PC: MinGW.org GCC 6.3.0 (32-bit) – chỉ để test Ascon C với KAT trước khi chạy RISC-V; in số 64 bit bằng 2 nửa `%08lx`, tránh `%llx`.

Đọc output objdump: `địa chỉ:  mã_hex  lệnh`. `li` = addi (lệnh giả); `.insn 4, 0x…` = lệnh lạ objdump không biết tên.

Viết lệnh tự chế bằng `.insn` (thứ tự khác assembly thường!):
```
.insn i  OPCODE, FUNCT3, rd, rs1, IMM      # I-type
.insn r  OPCODE, FUNCT3, FUNCT7, rd, rs1, rs2   # R-type
```
Vd: `addi x5, x0, 42` = `.insn i 0x13, 0, x5, x0, 42`; lệnh Ascon = `.insn i 0x0B, 3, x0, x0, IMM`.

Lỗi hay gặp:
- `No such file` → đang đứng sai thư mục (`cd F:\DATN`) hoặc sai tên file (`ls sw`).
- Ký tự lạ `₫`, chữ bị trùng → bộ gõ đang ở **V**, chuyển sang **E**.

## Nguồn mã

### CV32E40P (lõi gốc – KHÔNG sửa trực tiếp)
- Repo: https://github.com/openhwgroup/cv32e40p
- Tag: cv32e40p_v1.8.3 (git tag trong repo ĐATN: `core_original`)
- Ngày tải: 21/11/2026
- Đã chép: rtl/ (gồm include/, vendor/) → hw/rtl/cv32e40p/
- Không chép: bhv/
- Tham số: COREV_PULP=0, COREV_CLUSTER=0, FPU=0, ZFINX=0, NUM_MHPMCOUNTERS=1
- Register file: cv32e40p_register_file_ff.sv (đã disable bản latch)
- Clock gate: hw/rtl/soc/cv32e40p_fpga_clock_gate.sv (cho clock đi thẳng)

### RISC-V Embedded GCC
- Repo: https://github.com/xpack-dev-tools/riscv-none-elf-gcc-xpack
- Tag: xpack-riscv-none-elf-gcc-15.2.0-1-win32-x64
- Ngày tải: 21/11/2026
- Cài tại: C:\tools\riscv\bin
- Cờ: `-march=rv32imc_zicsr -mabi=ilp32`

### Bài (1) – riscv_asconp_accelerator
- Repo: https://github.com/Steinegger/riscv_asconp_accelerator
- Ngày tải: …
- Ghi chú: …

## Project Vivado
- Project: F:\DATN\vivado\datn_soc, part xc7z020clg400-1
- Top tổng hợp: pynq_z2_top · Top mô phỏng: tb_cv32e40p_system
- Clock CPU: 25 MHz (clk_wiz_0, MMCM, từ 125 MHz chân H16)

### Lệnh Tcl để dựng lại project
```tcl
# Clocking Wizard
create_ip -name clk_wiz -vendor xilinx.com -library ip -module_name clk_wiz_0
set_property -dict [list CONFIG.PRIMITIVE {MMCM} CONFIG.PRIM_SOURCE {Single_ended_clock_capable_pin} CONFIG.PRIM_IN_FREQ {125.000} CONFIG.CLKOUT1_REQUESTED_OUT_FREQ {25.000} CONFIG.USE_RESET {true} CONFIG.RESET_TYPE {ACTIVE_HIGH} CONFIG.USE_LOCKED {true}] [get_ips clk_wiz_0]
generate_target all [get_ips clk_wiz_0]

# Thư mục include (cho cả tổng hợp lẫn mô phỏng)
set_property include_dirs {F:/DATN/hw/rtl/cv32e40p/include F:/DATN/hw/rtl/cv32e40p/vendor/pulp_platform_common_cells/include} [get_filesets sim_1]
set_property include_dirs {F:/DATN/hw/rtl/cv32e40p/include F:/DATN/hw/rtl/cv32e40p/vendor/pulp_platform_common_cells/include} [get_filesets sources_1]

# Mô phỏng chạy đến $finish
set_property -name {xsim.simulate.runtime} -value {all} -objects [get_filesets sim_1]
```
