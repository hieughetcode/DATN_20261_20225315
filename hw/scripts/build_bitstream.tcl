# Dung bitstream PYNQ-Z2 tu ma nguon trong repo (che do non-project, khong can thu muc vivado/).
#
# Chay (PowerShell, tu thu muc goc repo):
#   F:\2026.1\Vivado\bin\vivado.bat -mode batch -source hw/scripts/build_bitstream.tcl -tclargs <firmware.mem> <thu_muc_ra>
# Phan mo rong (tuy chon): them 2 so <so_vong> <hazard> sau <thu_muc_ra>, mac dinh 2 1 = cau hinh chinh N=2 + E1.
#   Ban tai hien bai (1): ... 1 0
#   so_vong = 1..8 : so vong toi da moi lenh asconp (E2); hazard = 1 : loi tu dung khi co xung dot (E1)
#   vi du: ... -tclargs sw/build/firmware.mem build_hw_e 4 1
# Vi du:
#   F:\2026.1\Vivado\bin\vivado.bat -mode batch -source hw/scripts/build_bitstream.tcl -tclargs sw/build/firmware.mem build_hw
#
# Ket qua trong <thu_muc_ra>:
#   pynq_z2_top.bit / .ltx      nap bang Hardware Manager (.ltx de doc 8 o ket qua qua VIO)
#   util_hier.rpt               tai nguyen theo cap (dong cpu_i = loi CV32E40P)
#   timing.rpt                  WNS/WHS; Fmax = 1 / (40 ns - WNS)
#   methodology.rpt             canh bao phuong phap (TIMING-17/27 ...)
#   (cuoi log in so CRITICAL WARNING, mong doi = 0)
#
# Cau hinh IP lay tu project goc (vivado/datn_soc, 2026.1):
#   clk_wiz_0: vao 125 MHz, ra 25 MHz (MMCM: M = 36,5, D = 5, O = 36,5), co cong reset + locked
#   vio_0    : 8 probe vao x 32 bit, 0 probe ra

if {[llength $argv] < 2} {
    puts "Cach dung: -tclargs <firmware.mem> <thu_muc_ra> \[so_vong hazard\] \[file_xdc_khac\]"
    exit 1
}
set repo [file normalize [file join [file dirname [info script]] .. ..]]
set mem  [file normalize [lindex $argv 0]]
set out  [file normalize [lindex $argv 1]]
set part xc7z020clg400-1
# doi so phu: so nguyen -> so_vong roi hazard; con lai -> file xdc
set cfg {}
set xdc [file join $repo hw constr pynq_z2_top.xdc]
foreach a [lrange $argv 2 end] {
    if {[string is integer -strict $a]} { lappend cfg $a } else { set xdc [file normalize $a] }
}
set rounds [expr {[llength $cfg] > 0 ? [lindex $cfg 0] : 2}]
set hazard [expr {[llength $cfg] > 1 ? [lindex $cfg 1] : 1}]
puts "CAU HINH: so_vong = $rounds, hazard = $hazard"
file mkdir $out

# Chuong trinh RISC-V nap san vao BRAM: dp_ram goi $readmemh("firmware.mem") -> file phai mang dung ten nay
file copy -force $mem [file join $out firmware.mem]

create_project -in_memory -part $part
set_property target_language Verilog [current_project]

# ---- IP Vivado ----
set ipdir [file join $out ip]
file delete -force $ipdir
file mkdir $ipdir

create_ip -name clk_wiz -vendor xilinx.com -library ip -version 6.0 -module_name clk_wiz_0 -dir $ipdir
set_property -dict [list \
    CONFIG.PRIM_IN_FREQ {125.000} \
    CONFIG.CLKOUT1_REQUESTED_OUT_FREQ {25.000} \
] [get_ips clk_wiz_0]

create_ip -name vio -vendor xilinx.com -library ip -version 3.0 -module_name vio_0 -dir $ipdir
set vio_cfg [list CONFIG.C_NUM_PROBE_IN {8} CONFIG.C_NUM_PROBE_OUT {0}]
for {set i 0} {$i < 8} {incr i} {
    lappend vio_cfg CONFIG.C_PROBE_IN${i}_WIDTH {32}
}
set_property -dict $vio_cfg [get_ips vio_0]

generate_target all [get_ips]
synth_ip [get_ips]

# ---- Ma nguon RTL ----
set rtl [file join $repo hw rtl]
set core [file join $rtl cv32e40p]
# goi (package) phai doc truoc
read_verilog -sv [list \
    [file join $core include cv32e40p_pkg.sv] \
    [file join $core include cv32e40p_apu_core_pkg.sv] \
    [file join $core include cv32e40p_fpu_pkg.sv] \
    [file join $rtl asconp ascon_pkg.sv] \
]
# loi CV32E40P: dung tap thanh ghi FF (bo ban latch); FPU = 0 nen khong can fp_wrapper/fpnew
foreach f [lsort [glob [file join $core cv32e40p_*.sv]]] {
    set name [file tail $f]
    if {$name ne "cv32e40p_register_file_latch.sv" && $name ne "cv32e40p_fp_wrapper.sv"} {
        read_verilog -sv $f
    }
}
read_verilog -sv [list [file join $rtl asconp ascon_round.sv] [file join $rtl asconp ascon_rounds.sv]]
read_verilog -sv [glob [file join $rtl soc *.sv]]
read_mem [file join $out firmware.mem]
read_xdc $xdc

# ---- Tong hop -> dat -> di day -> bitstream ----
synth_design -top pynq_z2_top -part $part -include_dirs [list [file join $core include]] \
    -verilog_define ASCON_CFG_ROUNDS=$rounds -verilog_define ASCON_CFG_HAZARD=$hazard
opt_design
place_design
route_design

report_utilization -hierarchical -file [file join $out util_hier.rpt]
report_utilization -file [file join $out util.rpt]
report_timing_summary -file [file join $out timing.rpt]
# duong cham nhat cua khoi asconp: tu thanh ghi hang so vong (ID/EX), qua N vong, toi thanh ghi trang thai
set ap [get_cells -hier -filter {NAME =~ *id_stage_i/ascon_rc_ex_reg*}]
if {[llength $ap]} { report_timing -from $ap -file [file join $out timing_asconp.rpt] }
report_methodology -file [file join $out methodology.rpt]
# cong suat uoc tinh (vectorless, mac dinh toggle 12,5%): chi dung de so tuong doi giua cac cau hinh
report_power -hierarchical_depth 4 -file [file join $out power.rpt]
write_bitstream -force [file join $out pynq_z2_top.bit]
write_debug_probes -force [file join $out pynq_z2_top.ltx]

# Tom tat nhanh
set wns [get_property SLACK [get_timing_paths -delay_type max]]
set whs [get_property SLACK [get_timing_paths -delay_type min]]
puts "KET QUA: WNS = $wns ns, WHS = $whs ns, Fmax ~ [format %.1f [expr {1000.0 / (40.0 - $wns)}]] MHz"
set cw [get_msg_config -severity {CRITICAL WARNING} -count]
puts "KET QUA: so CRITICAL WARNING = $cw"
