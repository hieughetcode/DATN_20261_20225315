# Using powershell -ExecutionPolicy Bypass -File sw/build.ps1 sw/tests/main42.c
param([Parameter(Mandatory, ValueFromRemainingArguments)] [string[]] $Src) 

$flags = '-march=rv32imc_zicsr', '-mabi=ilp32', '-O2', '-nostdlib', '-ffreestanding'
New-Item -ItemType Directory -Force sw/build | Out-Null

riscv-none-elf-gcc @flags -T sw/common/link.ld sw/common/crt0.S @Src -lgcc -o sw/build/firmware.elf
if ($LASTEXITCODE -ne 0) { Write-Host "BUILD FAILED"; exit 1 }

riscv-none-elf-objcopy -O verilog --verilog-data-width=4 sw/build/firmware.elf sw/build/firmware.mem
riscv-none-elf-objdump -d sw/build/firmware.elf > sw/build/firmware.lst
riscv-none-elf-size sw/build/firmware.elf
Write-Host "Ok" -> sw/build/firmware.mem
