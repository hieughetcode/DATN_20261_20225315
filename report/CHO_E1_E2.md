# Phần E1, E2 cho quyển: CHƯA đưa vào Overleaf

> Chỉ chuyển sang quyển khi đã có kết quả đúng trên kit. Chỗ `[ĐO]` là số phải đo, không được ước lượng.
> Các đoạn mô tả thiết kế là dự kiến; nếu RTL làm khác thì sửa lại theo RTL.

## 1. E2 và E1 được chèn vào đâu

> **Cập nhật 19/12:** cấu hình chính = N = 2 + E1; mục lục đã thêm 4.4.4 (E2), 4.5.5 (E1), 5.3.3 (bảng N = 1/2/4/8). Dùng 3 mục này thay cho "4.7, 4.8 (mới)" trong bảng dưới. Số liệu lấy từ mục ★ BẢNG CHỐT của `notes/measurements.md`.

Các mục mới dưới đây lấy từ mục lục ban đầu. Mục lục đã khóa, nên cần người học đồng ý trước khi sửa `MUC_LUC.md`.

| Vị trí | Khi xong E2 (nhiều vòng mỗi lệnh) | Khi xong E1 (xử lý xung đột bằng phần cứng) |
| --- | --- | --- |
| 1.2, 1.4 | Thêm một câu vào mục tiêu và một đóng góp | Thêm một câu vào mục tiêu và một đóng góp |
| 4.7 (mới) | Mở rộng lệnh thực hiện nhiều vòng | |
| 4.8 (mới) | | Xử lý xung đột dữ liệu bằng phần cứng |
| 5.2 | Kết quả 1089 KAT của từng cấu hình | Chương trình cố ý gây 2 xung đột, và 1089 KAT |
| 5.3.3 (mới) | Bảng hiệu năng theo số vòng | Số chu kỳ sau khi bỏ `nop` |
| 5.4 | LUT, FF, WNS theo số vòng | LUT, FF, WNS của mạch phát hiện xung đột |
| 6.1 | Kết quả chính | Kết quả chính |
| 6.2 | | Bỏ hạn chế thứ ba (lõi không tự phát hiện xung đột) |
| 6.3 | Bỏ ý "mỗi lệnh thực hiện nhiều vòng" | Bỏ ý "bổ sung mạch phát hiện xung đột" |
| Tóm tắt, Kết chương 4 và 5 | Thêm một câu | Thêm một câu |

## 2. Nháp mục 4.7 (E2)

Lệnh `asconp` ban đầu thực hiện một vòng hoán vị. Phần mở rộng này cho phép một lệnh thực hiện nhiều vòng liên tiếp, nhằm giảm số lệnh cần thiết cho mỗi lần tính hoán vị. Số vòng trừ một được mã hóa trong bit [30:28] của lệnh, vốn bằng 0 ở phiên bản một vòng. Vì vậy, các chương trình đã viết cho phiên bản một vòng vẫn chạy đúng.

Về phần cứng, các khối `ascon_round` được nối tiếp nhau, đầu ra của khối trước là đầu vào của khối sau. Hằng số của vòng kế tiếp được tính bằng cách trừ `0x0F` từ hằng số của vòng trước, nên lệnh chỉ cần mang hằng số của vòng đầu tiên. Cách này làm tăng số LUT và kéo dài đường tổ hợp theo số vòng. Đồ án khảo sát các cấu hình [ĐO: 1, 2, 4] vòng mỗi lệnh.

Kiểm tra trước khi viết: 8 và 12 đều chia hết cho 1, 2, 4. Bộ giải mã đã có sẵn cổng `ascon_rounds_o` (bit [30:28]) nhưng chưa nối.

| Vòng mỗi lệnh | Chu kỳ mỗi khối | 1 536 B (chu kỳ) | LUT cpu_i | FF cpu_i | WNS (ns) | 1089 KAT trên kit |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 25 | 3 418 | 5 014 | 2 073 | 12,302 | Đúng |
| 2 | [ĐO] | [ĐO] | [ĐO] | [ĐO] | [ĐO] | [ĐO] |
| 4 | [ĐO] | [ĐO] | [ĐO] | [ĐO] | [ĐO] | [ĐO] |

## 3. Nháp mục 4.8 (E1)

Ở phiên bản ban đầu, lõi không biết lệnh `asconp` đọc và ghi mười thanh ghi trạng thái, nên lập trình viên phải tự tránh xung đột. Phần mở rộng này bổ sung mạch phát hiện xung đột vào khối điều khiển. Khi phát hiện xung đột, lõi dừng tầng ID một chu kỳ, theo cơ chế đã dùng cho xung đột nạp -- dùng.

Mạch phát hiện hai trường hợp. Trường hợp thứ nhất là lệnh ở tầng ID là `asconp`, trong khi lệnh nạp ở tầng EX ghi vào một trong mười thanh ghi trạng thái. Trường hợp thứ hai là lệnh ở tầng EX là `asconp`, trong khi lệnh ở tầng ID đọc một trong mười thanh ghi đó. Hai lệnh `asconp` liên tiếp không bị dừng, vì trạng thái mới đã được ghi trước khi lệnh sau vào tầng EX.

Cần đo:

- Chương trình cố ý gây từng xung đột: sai trên phiên bản cũ [ĐO], đúng trên phiên bản mới [ĐO].
- 1089 KAT sau khi bỏ các `nop` [ĐO].
- Số chu kỳ 1 536 B [ĐO] so với 3 418; LUT, FF, WNS [ĐO].

## 6. Văn thay thế cho hạn chế thứ ba ở 6.2 (dán khi E1 đạt trên kit và mục 4.8 đã vào quyển)

Thay đoạn "% Đ3: xung đột do phần mềm xử lý" trong `Chuong/6_Ket_luan.tex` bằng:

```latex
% Đ3: xung đột (sau E1)
Thứ ba, ở cấu hình chính, lõi không tự phát hiện xung đột dữ liệu liên quan đến lệnh \texttt{asconp}, nên tính đúng đắn phụ thuộc vào các quy tắc viết mã ở Mục~\ref{sec:ise-hazard}. Phần mở rộng ở Mục~4.8 bổ sung mạch phát hiện xung đột, với chi phí từ 6 đến 30 LUT tùy số vòng mỗi lệnh, nhưng chưa được chọn làm cấu hình chính. Lệnh mới cũng chỉ dùng được qua hợp ngữ nhúng, chưa được trình biên dịch hỗ trợ.
% measurements.md, bảng E1/E2: LUT có E1 − không E1 = +13 (N1), +6 (N2), +16 (N4), +30 (N8).
```

Đồng thời ở 6.3 bỏ câu "có thể bổ sung mạch phát hiện xung đột cho lệnh asconp…". Nếu chọn N=2 + E1 làm cấu hình chính thì bỏ hẳn hạn chế thứ ba, chỉ giữ câu về trình biên dịch (gộp vào hạn chế khác).
