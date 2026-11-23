# Setup – nguồn mã và cấu hình project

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
