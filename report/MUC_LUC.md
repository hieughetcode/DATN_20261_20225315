# Mục lục quyển đồ án (ĐÃ CHỐT 13/12/2026, KHÔNG ĐƯỢC SỬA)

> Claude không tự sửa, đổi tên, thêm hay bớt mục trong file này. Chỉ thay đổi khi người học yêu cầu rõ ràng.
>
> Lịch sử thay đổi:
> - 19/12/2026: người học đồng ý thêm 3 mục con 4.4.4, 4.5.5, 5.3.3 (cấu hình chính đổi sang N = 2 + E1). Không đổi tên/xóa mục nào.

## Mục lục lớn

**Phần đầu quyển**

- Lời cảm ơn
- Tóm tắt nội dung đồ án
- Mục lục
- Danh mục hình vẽ
- Danh mục bảng biểu
- Danh mục thuật ngữ và viết tắt

**Chương 1: Giới thiệu đề tài**

- 1.1. Đặt vấn đề
- 1.2. Mục tiêu và phạm vi đề tài
- 1.3. Định hướng giải pháp
- 1.4. Đóng góp của đồ án
- 1.5. Bố cục đồ án

**Chương 2: Cơ sở lý thuyết và các công trình liên quan**

- 2.1. Kiến trúc tập lệnh RISC-V
- 2.2. Các mức sử dụng lệnh tùy biến trong phần mềm
- 2.3. Thuật toán Ascon-AEAD128 và nhu cầu tăng tốc
- 2.4. Các công trình liên quan

**Chương 3: Công nghệ sử dụng**

- 3.1. Ngôn ngữ mô tả phần cứng SystemVerilog
- 3.2. Lõi xử lý CV32E40P
- 3.3. Giao thức bus OBI
- 3.4. Công nghệ FPGA và kit PYNQ-Z2
- 3.5. Bộ công cụ biên dịch GCC cho RISC-V
- 3.6. Môi trường phát triển Vivado

**Chương 4: Thiết kế và triển khai hệ thống**

- 4.1. Tổng quan kiến trúc hệ thống
- 4.2. Hệ thống trên chip thử nghiệm
- 4.3. Phiên bản phần mềm thuần PA0
- 4.4. Thiết kế lệnh mở rộng asconp
- 4.5. Tích hợp lệnh vào lõi CV32E40P
- 4.6. Phần mềm sử dụng lệnh mở rộng

**Chương 5: Kết quả thực nghiệm và đánh giá**

- 5.1. Môi trường và phương pháp thực nghiệm
- 5.2. Kiểm chứng tính đúng đắn
- 5.3. Kết quả hiệu năng
- 5.4. Tài nguyên phần cứng và tần số hoạt động
- 5.5. So sánh với các công trình liên quan

**Chương 6: Kết luận và hướng phát triển**

- 6.1. Kết luận
- 6.2. Hạn chế
- 6.3. Hướng phát triển

**Phần cuối quyển**

- Tài liệu tham khảo
- Phụ lục

## Mục con

**2.1**

- 2.1.1. Tập lệnh cơ sở RV32I
- 2.1.2. Cơ chế mở rộng và vùng mã lệnh tùy biến

**2.2**

- 2.2.1. Mức 1: Sử dụng hợp ngữ nhúng (Inline Assembly)
- 2.2.2. Mức 2: Sử dụng hàm nội tại
- 2.2.3. Mức 3: Tự động thay thế lệnh trong quá trình biên dịch

**2.3**

- 2.3.1. Thuật toán Ascon-AEAD128
- 2.3.2. Nhu cầu tăng tốc trên bộ xử lý 32 bit

**2.4**

- 2.4.1. Phần cứng chuyên dụng
- 2.4.2. Lệnh thực hiện trọn vòng hoán vị
- 2.4.3. Lệnh thực hiện một phần vòng hoán vị
- 2.4.4. Nhận xét

**3.2**

- 3.2.1. Đường ống bốn tầng
- 3.2.2. Bộ giải mã, tập thanh ghi và khối điều khiển
- 3.2.3. Bộ đếm hiệu năng

**4.2**

- 4.2.1. Bản đồ địa chỉ và bộ nhớ
- 4.2.2. Thanh ghi kết quả và khối VIO
- 4.2.3. Xung nhịp và tín hiệu reset

**4.4**

- 4.4.1. Định dạng và mã hóa lệnh
- 4.4.2. Ánh xạ trạng thái vào tập thanh ghi
- 4.4.3. Khối tính một vòng hoán vị
- 4.4.4. Mở rộng nhiều vòng mỗi lệnh

**4.5**

- 4.5.1. Bộ giải mã
- 4.5.2. Tập thanh ghi
- 4.5.3. Thanh ghi ID/EX và ghi kết quả
- 4.5.4. Xung đột dữ liệu và quy tắc lập trình
- 4.5.5. Phát hiện xung đột bằng phần cứng

**4.6**

- 4.6.1. Bản 1: thay hàm hoán vị
- 4.6.2. Bản 2: vòng lặp xử lý khối bằng hợp ngữ

**5.2**

- 5.2.1. Khối tính một vòng hoán vị
- 5.2.2. Lệnh asconp trên lõi
- 5.2.3. Ascon-AEAD128 trên mô phỏng và trên kit

**5.3**

- 5.3.1. Phiên bản phần mềm thuần PA0
- 5.3.2. Phiên bản dùng lệnh mở rộng PA1
- 5.3.3. Ảnh hưởng của số vòng mỗi lệnh và mạch phát hiện xung đột
