# sw/common – mã dùng chung

- crt0.S: khởi động (đặt sp, xoá .bss, gọi main)
- link.ld: bản đồ bộ nhớ (RAM 0x0000_0000–0x0000_7FFF, thanh ghi KQ 0x1000_0000)
- (sẽ thêm) script build: C/S → .elf → firmware.mem
