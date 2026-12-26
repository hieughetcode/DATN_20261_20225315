# Chạy XSim (dòng lệnh, không mở GUI) testbench hw/tb/tb_bench_aead.sv với một firmware.mem bất kỳ.
# In mã kết thúc (0x600D600D = mọi kiểm tra đúng) và 7 ô kết quả (ý nghĩa: đầu file sw/tests/bench_aead.c).
#
# Chạy (PowerShell, từ thư mục gốc repo):
#   powershell -ExecutionPolicy Bypass -File hw/scripts/sim_bench.ps1 sw/build/firmware.mem
# Phần mở rộng: -Rounds n (E2: số vòng tối đa mỗi lệnh asconp, 1..8) và -Hazard 0/1 (E1: lõi tự dừng khi có xung đột).
# Mặc định -Rounds 2 -Hazard 1 = cấu hình chính N=2 + E1. Bản tái hiện bài (1): -Rounds 1 -Hazard 0.
#   Ví dụ: ... -File hw/scripts/sim_bench.ps1 sw/build/firmware.mem -Rounds 4 -Hazard 1
# Thư mục làm việc: build_sim/ (tạo mới mỗi lần, không commit). Log của Vivado: xvlog.log, xelab.log, xsim.log
# (công cụ tự ghi; script KHÔNG ghi đè các tên này, nếu không sẽ lỗi 'Failed to open handle'). PA1 bản 2 ≈ 20 phút, PA0 ≈ 1 giờ.
param(
    [Parameter(Mandatory)] [string] $Mem,
    [int] $Rounds = 2,
    [int] $Hazard = 1,
    [string] $Vivado = 'F:\2026.1\Vivado\bin'
)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path "$PSScriptRoot\..\..").Path
$work = Join-Path $repo 'build_sim'
$memPath = (Resolve-Path $Mem).Path
if (Test-Path $work) { Remove-Item -Recurse -Force $work }
New-Item -ItemType Directory $work | Out-Null

# Danh sách nguồn: gói trước, rồi lõi (bỏ tập thanh ghi latch và fp_wrapper vì FPU = 0), khối Ascon, SoC, testbench
$core = "$repo\hw\rtl\cv32e40p"
$files = @(
    "$repo\hw\rtl\asconp\ascon_pkg.sv",
    "$core\include\cv32e40p_pkg.sv",
    "$core\include\cv32e40p_apu_core_pkg.sv",
    "$core\include\cv32e40p_fpu_pkg.sv"
)
$files += Get-ChildItem "$core\cv32e40p_*.sv" |
    Where-Object { $_.Name -notin @('cv32e40p_register_file_latch.sv', 'cv32e40p_fp_wrapper.sv') } |
    ForEach-Object { $_.FullName }
$files += (Get-ChildItem "$repo\hw\rtl\asconp\ascon_round*.sv").FullName
$files += (Get-ChildItem "$repo\hw\rtl\soc\*.sv").FullName
$files += "$repo\hw\tb\tb_bench_aead.sv"
# macro cấu hình đặt trong file này vì xvlog.bat tách đối số ở dấu '='
$opts = @("-d ASCON_CFG_ROUNDS=$Rounds", "-d ASCON_CFG_HAZARD=$Hazard")
($opts + ($files | ForEach-Object { $_ -replace '\\', '/' })) | Set-Content -Encoding ascii "$work\files.f"

# dp_ram đọc "firmware.mem" theo đường dẫn tương đối -> chép vào thư mục chạy mô phỏng
Copy-Item $memPath "$work\firmware.mem"

Push-Location $work
try {
    & "$Vivado\xvlog.bat" -sv -i "$core/include" -f files.f | Out-File xvlog_console.txt
    if ($LASTEXITCODE -ne 0) { throw 'xvlog FAILED: see build_sim/xvlog.log' }
    & "$Vivado\xelab.bat" -debug off -timescale 1ns/1ps tb_bench_aead -s bench_sim | Out-File xelab_console.txt
    if ($LASTEXITCODE -ne 0) { throw 'xelab FAILED: see build_sim/xelab.log' }
    & "$Vivado\xsim.bat" bench_sim -R | Tee-Object xsim_console.txt | Select-String -Pattern 'PASS|FAIL|TIMEOUT|^O [0-9]'
}
finally {
    Pop-Location
}
