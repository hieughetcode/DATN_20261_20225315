# Câu hỏi cho thầy hướng dẫn

Gom dần, mang theo khi gặp thầy. Hỏi xong thì tick và ghi câu trả lời ngay dưới.

- [ ] Test vector chuẩn (KAT, vd `LWC_AEAD_KAT_128_128.txt`) là dữ liệu để kiểm tra đúng/sai – em có được dùng nguyên không?
- [ ] Công cụ và IP có sẵn (GCC xPack, Clocking Wizard, VIO của Vivado) – em có được dùng không?
- [ ] Bài (1) đo trên ASIC 65 nm (kGE, 50 MHz), em làm trên FPGA (LUT, 25 MHz). Em so sánh bằng chỉ số độc lập nền tảng (chu kỳ, cycles/byte, speedup, % tài nguyên tăng so với lõi gốc), không so kGE ↔ LUT – thầy có chấp nhận cách so này không?

## Đã trả lời
- [x] Hạn nộp quyển chính thức? → 12/01/2027.
- [x] Lõi CV32E40P có được dùng nguyên không? → Được, nhưng phải hiểu.
- [x] Code (Ascon C, assembly, RTL) có được dùng lại không? → Không, tự viết; mã có sẵn chỉ tham khảo.
- [x] Ngày 27/12 thầy cần xem gì? → Demo chạy trên board, thiết kế, số liệu bản đầy đủ. Báo cáo nháp là đủ; quyển báo cáo viết 1/1–15/1.
- [x] Phần mở rộng có bắt buộc không? → Bắt buộc. Bậc 1: mở rộng theo bài báo, tự đánh giá lại. Bậc 2 (nếu xong bậc 1): tự nghĩ hướng mở rộng riêng, so sánh với bài báo.
