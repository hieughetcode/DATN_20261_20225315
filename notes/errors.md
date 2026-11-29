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
