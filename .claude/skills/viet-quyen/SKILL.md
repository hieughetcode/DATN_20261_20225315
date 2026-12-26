---
name: viet-quyen
description: Viết quyển ĐATN (LaTeX, template SOICT) theo lộ trình M1–M5. Dùng khi người học nhờ viết, sửa, rà soát một mục/chương của quyển, tóm tắt, slide bảo vệ, hoặc hỏi "giờ viết phần nào".
---

# Viết quyển đồ án theo lộ trình

Đề tài: mở rộng tập lệnh CV32E40P tăng tốc Ascon-AEAD128 (NIST SP 800-232) trên PYNQ-Z2.
Quyển viết LaTeX trên Overleaf (template SOICT), nháp trong `report/Chuong/`, tài liệu tham khảo trong `report/Danh_sach_tai_lieu_tham_khao.bib`; file chính `report/DoAn.tex` (theo template gốc `report/SOICT_DATN_Research_VIE_Template/`).

## 0. Trước khi viết bất kỳ mục nào

1. Đọc `CONTEXT.md` (mục 4: đã xong gì). Chỉ viết mục có kết quả thật. Nội dung chưa làm: KHÔNG viết gì (không mục trống, không comment `% DỰ KIẾN`, không placeholder) – bỏ hẳn mục đó, thêm vào khi đã có kết quả.
2. Lấy số liệu DUY NHẤT từ `notes/measurements.md`. Không tự tính lại, không làm tròn khác bảng gốc.
3. Lấy kiến thức nền từ `notes/reading/*.md` và PDF trong `ref/papers/`. Số liệu của bài báo phải mở đúng bảng/trang trong PDF để đối chiếu.
4. Hỏi người học (nếu chưa rõ): tự viết từ dàn ý hay nhờ viết nháp. Thầy yêu cầu tự viết → mặc định đưa dàn ý + câu mở đoạn; chỉ viết nháp đầy đủ khi được nhờ rõ ràng, đánh dấu `% NHÁP mentor dd/mm`.

## 1. Bố cục quyển và thời điểm viết (bám lộ trình)

| Chương                   | Nội dung                                                                                                                                                                             | Viết khi                                                 | Nguồn                                       |
| ------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | -------------------------------------------------------- | ------------------------------------------- |
| 1 Giới thiệu             | Đặt vấn đề, giải pháp hiện tại + hạn chế, mục tiêu, đóng góp, bố cục. KHÔNG số liệu đo                                                                                               | Đã có nháp; sửa đóng góp sau M4/mở rộng                  | Ch.1 hiện tại                               |
| 2 Tổng quan              | RISC-V + cơ chế mở rộng (custom-0..3); Ascon-AEAD128 + Ascon-p; công trình liên quan (bài 1, 2, 3, p4, p6, p7, survey)                                                               | Ngay (sau M2), song song M3                              | reading/ascon.md, paper1.md, paper2.md, PDF |
| 3 Công nghệ nền tảng     | SystemVerilog; CV32E40P (pipeline 4 tầng, khối con, OBI); PYNQ-Z2, Vivado, clk_wiz, VIO; GCC xPack, crt0/link.ld                                                                     | Ngay (sau M2)                                            | reading/cv32e40p.md, setup.md               |
| 4 Thiết kế và triển khai | SoC (bản đồ địa chỉ, 8 ô KQ, VIO, reset); PA0 (cấu trúc C, giải mã); PA1 (định dạng lệnh, khối Ascon-p, regfile 320 bit, EX); xung đột dữ liệu; mở rộng                              | SoC + PA0: ngay. PA1: sau M3 (16/12). Mở rộng: sau 25/12 | RTL trong hw/, sw/, paper1.md               |
| 5 Thực nghiệm            | Môi trường đo; kiểm tra đúng (1089 KAT, CRC-32, từ chối tag sai); hiệu năng (chu kỳ, c/B, speedup); tài nguyên (LUT/FF % riêng cpu_i); timing (WNS, Fmax); so sánh bài (1)/(2)/p4/p7 | PA0: ngay. PA1: sau M4 (21/12)                           | measurements.md                             |
| 6 Kết luận               | Kết quả, đóng góp so với công trình tham khảo, hạn chế, hướng phát triển                                                                                                             | 1/1–12/1/2027                                            | Ch.4–5                                      |
| Tóm tắt, Lời cảm ơn      | Viết lại lần cuối khi xong Ch.6                                                                                                                                                      | 1/1–12/1                                                 | report/Chuong/0\_\*                         |

Mỗi chương 2–5 có **Tổng quan** (nối chương trước, nêu các mục) và **Kết chương** (tóm tắt + câu nối chương sau), định dạng chữ thường, không viết giống hệt nhau.

## 2. Văn phong

- Câu ngắn (≤ 30 tiếng), một đoạn một ý, câu đầu đoạn nêu ý chính.
- Ngôi khách quan: "Đồ án…", "Thiết kế…", câu bị động. Không xưng "em/tôi" (trừ Lời cảm ơn).
- Không dùng từ cảm tính/quảng cáo: rất, vô cùng, cực kỳ, tuyệt vời, hoàn hảo, vượt trội, đáng kinh ngạc, rõ ràng là. Thay bằng số: "nhanh hơn 42 lần", "tăng 9,6% LUT".
- Không dùng câu rỗng kiểu văn máy: "Trong bối cảnh hiện nay…", "đóng vai trò then chốt", "không thể phủ nhận", "nhìn chung", "có thể thấy rằng", "điều này cho thấy tầm quan trọng của…". Mỗi câu phải mang một thông tin kiểm chứng được.
- Thuật ngữ: lần đầu viết "tiếng Việt (tiếng Anh – VIẾT TẮT)", sau đó dùng một cách gọi thống nhất (ví dụ "tập thanh ghi", không lúc "register file" lúc "tệp thanh ghi").
- Số: dấu phẩy thập phân (91,0), dấu cách nghìn (139 812), luôn có đơn vị và điều kiện đo.
- Không gạch đầu dòng trong phần Bố cục, Tóm tắt; hạn chế gạch đầu dòng trong thân chương (ưu tiên đoạn văn, bảng).

## 3. Trích dẫn và chống đạo văn

- Mọi thông tin không do đồ án tự làm ra (định nghĩa, số liệu bài báo, đặc tả chuẩn, mô tả lõi) phải có `\cite{}`. Số liệu bài báo ghi rõ vị trí trong comment: `% bài (1), Bảng 2`.
- Số liệu tự đo: dẫn tới bảng/hình của Chương 5 (`\ref{}`), không cite.
- Diễn đạt lại: đọc nguồn → đóng nguồn → viết từ ghi chú của mình → mở lại để đối chiếu đúng nghĩa. Không giữ nguyên ≥ 8 từ liên tiếp của nguồn; nếu bắt buộc giữ (định nghĩa chuẩn) thì đặt trong ngoặc kép kèm cite.
- Không dịch nguyên đoạn bài báo; tóm ý và sắp xếp lại theo mạch của đồ án.
- Hình: ưu tiên tự vẽ (draw.io). Hình lấy/vẽ lại từ nguồn ghi chú thích "Nguồn: \cite{x}" hoặc "Vẽ lại theo \cite{x}".
- Quyển của sinh viên khác (kể cả cùng GVHD): chỉ tham khảo cách trình bày, KHÔNG dùng lại câu, hình, bảng. Nếu dùng ý/kết quả thì cite như tài liệu (luận văn chưa xuất bản).
- Mục bib phải lấy từ trang 1 PDF / trang nhà xuất bản; thiếu trường thì để `% TODO`, không bịa.

## 4. Quy tắc trình bày số liệu (học từ slide bảo vệ khóa trước, tránh lỗi của nó)

Nên làm:

- Bảng "gốc → đã thêm lệnh → thay đổi (%)" cho tài nguyên; bảng "phiên bản → kết quả → số chu kỳ → speedup" cho hiệu năng.
- Danh sách kịch bản kiểm tra đúng đắn kèm kết quả PASS và mã trạng thái phần cứng (ở đồ án này: 0x600D600D, CRC-32 A9EC2C35).
- Nêu hạn chế trung thực và đóng góp so với công trình tham khảo.

Không làm:

- Khẳng định không nguồn ("hướng X tốn diện tích") → phải cite hoặc có số.
- Chỉ ghi % khi cơ số nhỏ (DSP 4 → 7 = +75%) → ghi cả số tuyệt đối.
- Thiếu điều kiện đo → mỗi bảng ghi: GCC 15.2, cờ tối ưu, rv32imc_zicsr, AD = 0, độ dài thông điệp, 25 MHz, đo bằng mcycle đã trừ 4 chu kỳ.
- Tài nguyên tổng hệ thống lẫn với lõi → % tăng chỉ tính trên cpu_i (mốc 4 238 LUT / 2 062 FF); VIO/debug hub là đồ nghề đo, nêu riêng.

## 5. Quy trình mỗi lần viết một mục

1. Xác định mục, chương, kết quả đã có (theo bảng mục 1).
2. Dựng dàn ý bằng comment `%`: ý từng đoạn, số liệu + nguồn, chỗ cite, hình/bảng cần.
3. Viết (người học tự viết, hoặc mentor viết nháp khi được nhờ).
4. Rà theo checklist dưới đây, báo các chỗ vi phạm theo dòng.
5. Ghi 1 dòng vào `notes/log/YYYY-MM.md` ("Ch.X mục Y: nháp/hoàn thiện").

### Checklist rà soát

- [ ] Mỗi đoạn một ý; câu ≤ 30 tiếng; không từ cảm tính/câu rỗng (mục 2).
- [ ] Mọi số có đơn vị, điều kiện đo, khớp `notes/measurements.md`.
- [ ] Mọi ý từ nguồn ngoài có `\cite{}`; khoá cite có trong file .bib.
- [ ] Không đoạn nào giống nguồn ≥ 8 từ liên tiếp.
- [ ] Bảng/hình có caption, `\label`, được nhắc trong văn bản trước khi xuất hiện.
- [ ] Thuật ngữ thống nhất với các chương trước.
- [ ] Không có nội dung/mục nào về việc chưa làm (kể cả comment, chữ đỏ giữ chỗ).
- [ ] Chương có Tổng quan và Kết chương (Ch.2–5).

## 6. Việc viết theo tuần (gợi ý, mỗi tối ≤ 30 phút)

- Tuần 9–14/12 (sau M2): Ch.3 mục CV32E40P + công cụ; Ch.5 mục "Môi trường đo" + "Kiểm tra đúng đắn PA0".
- Tuần 15–21/12 (M3–M4): Ch.2 mục Ascon + RISC-V; Ch.4 mục SoC + PA0; dàn ý Ch.4 PA1.
- 22–27/12: Ch.4 PA1 + mở rộng; Ch.5 bảng hiệu năng/tài nguyên PA1 (bản nháp cho buổi duyệt 27/12).
- 1–12/1/2027: hoàn thiện Ch.2–6, Tóm tắt, rà toàn quyển, kiểm tra đạo văn.
