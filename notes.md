\# Nhật ký ĐATN – RISC-V ISE tăng tốc Ascon-AEAD128 trên PYNQ-Z2



\## 1. Nguồn gốc mã nguồn



\### CV32E40P (lõi gốc – KHÔNG sửa trực tiếp)

\- Repo: https://github.com/openhwgroup/cv32e40p

\- Tag: cv32e40p\_v1.8.…

\- Ngày tải: 21/11/2026

\- Đã chép: rtl/ (gồm include/, vendor/) → hw/rtl/cv32e40p/

\- Không chép: bhv/

\- Tham số: COREV\_PULP=0, COREV\_CLUSTER=0, FPU=0, ZFINX=0, NUM\_MHPMCOUNTERS=1

\- Register file: cv32e40p\_register\_file\_ff.sv (đã disable bản latch)

\- Clock gate: hw/rtl/soc/cv32e40p\_fpga\_clock\_gate.sv (cho clock đi thẳng)



\### Bài (1) – riscv\_asconp\_accelerator

\- Repo: https://github.com/Steinegger/riscv\_asconp\_accelerator

\- Ngày tải: …

\- Ghi chú: …



\## 2. Cấu hình project Vivado

\- Project: F:\\DATN\\vivado\\datn\_soc, part xc7z020clg400-1

\- Top tổng hợp: pynq\_z2\_top · Top mô phỏng: tb\_cv32e40p\_system

\- Clock CPU: 25 MHz (clk\_wiz\_0, MMCM, từ 125 MHz chân H16)



\### Lệnh Tcl để dựng lại project

```tcl

\# Clocking Wizard

create\_ip -name clk\_wiz -vendor xilinx.com -library ip -module\_name clk\_wiz\_0

set\_property -dict \[list CONFIG.PRIMITIVE {MMCM} CONFIG.PRIM\_SOURCE {Single\_ended\_clock\_capable\_pin} CONFIG.PRIM\_IN\_FREQ {125.000} CONFIG.CLKOUT1\_REQUESTED\_OUT\_FREQ {25.000} CONFIG.USE\_RESET {true} CONFIG.RESET\_TYPE {ACTIVE\_HIGH} CONFIG.USE\_LOCKED {true}] \[get\_ips clk\_wiz\_0]

generate\_target all \[get\_ips clk\_wiz\_0]



\# Thư mục include (cho cả tổng hợp lẫn mô phỏng)

set\_property include\_dirs {F:/DATN/hw/rtl/cv32e40p/include F:/DATN/hw/rtl/cv32e40p/vendor/pulp\_platform\_common\_cells/include} \[get\_filesets sim\_1]

set\_property include\_dirs {F:/DATN/hw/rtl/cv32e40p/include F:/DATN/hw/rtl/cv32e40p/vendor/pulp\_platform\_common\_cells/include} \[get\_filesets sources\_1]



\# Mô phỏng chạy đến $finish

set\_property -name {xsim.simulate.runtime} -value {all} -objects \[get\_filesets sim\_1]

```



\## 3. Bảng lỗi đã gặp

| Ngày | Triệu chứng | Nguyên nhân | Cách sửa |

|---|---|---|---|

| 21/11 | Synthesis có 480 latch | File latch và file FF cùng tên module, Vivado tự tắt bản FF | Disable register\_file\_latch.sv, bật register\_file\_ff.sv |

| 21/11 | 10 file vendor/ báo Syntax Error | Thiếu include dir cho common\_cells | Khai báo include\_dirs |

| 21/11 | Simulation Sources vẫn báo 10 lỗi | sim\_1 có danh sách include riêng | Khai báo include\_dirs cho sim\_1 |

| 21/11 | Không thấy dòng PASS | Runtime mặc định 1000 ns, testbench cần khoảng 5046 ns | Đặt xsim.simulate.runtime = all |



\## 4. Kết quả đo

| Ngày | Cấu hình | LUT | FF | Latch | BRAM | Tần số | WNS (ns) | Ghi chú |

|---|---|---|---|---|---|---|---|---|

| 18/10 | Project cũ (latch regfile) | 5323 | 8711 | 480 | 0 | 25 MHz | 0.000 | Bộ nhớ bị tổng hợp thành FF |

| 21/11 | Regfile FF | 5353 | 9109 | 0 | 5 | 25 MHz | … | Chương trình cố định, Vivado đã cắt bớt Logic, chưa dung làm mốc - Latch = 0|



\## 5. Ghi chép đọc tài liệu

\### Bài (1) – Steinegger \& Primas, CARDIS 2020

\- Bài toán: …

\- Ý tưởng chính: …

\- Định dạng lệnh: …

\- Ràng buộc / hạn chế: …

\- Số liệu để đối chiếu: …

\- Câu hỏi còn chưa hiểu: …



(Mỗi bài báo một mục như trên)



\## 6. Câu hỏi cho thầy hướng dẫn

\- \[ ] …



\## 7. Nhật ký theo ngày



\### 21/11/2026 (T7)

\- Làm:

&#x20; - Tạo cấu trúc F:\\DATN, tải lõi CV32E40P tag …, tạo project mới datn\_soc

&#x20; - Chuyển register file từ latch sang FF

&#x20; - Tạo lại clk\_wiz\_0, khai báo include dirs, đặt runtime mô phỏng

&#x20; - Mô phỏng PASS: result\_o = 42, $finish tại 5046 ns

\- Lỗi gặp: xem bảng lỗi mục 3

\- Chưa xong: synthesis kiểm tra latch = 0

\- Việc tiếp theo: cài GCC RISC-V (bước I.3), đọc bài (1) lượt 1

\- Thời gian làm: … giờ


NOTE:

* Mục 7: Mỗi ngày them một khối ngày mới
* Mục 3, 4: Ghi ngay khi gặp lỗi hoặc có số đo mới
* Mục 6: Gom dần câu hỏi để mang gặp thầy

