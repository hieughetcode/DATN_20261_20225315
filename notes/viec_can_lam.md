# Việc cần làm (lập 15/12/2026)

Danh sách việc mentor đã đề xuất, xếp theo thứ tự nên làm. Làm xong việc nào thì đánh dấu [x] và ghi ngày.
Mã mentor viết hộ cần tự gõ lại: xem `notes/todo_tu_go.md`.

## 1. Đọc hiểu lại sản phẩm (ưu tiên số 1, trước E1/E2)

| Hạn | Việc | Đọc ở đâu | Xong khi tự trả lời được |
| --- | --- | --- | --- |
| [ ] T4 16/12 | Ascon: 4 giai đoạn, một vòng gồm 3 bước | notes/reading/ascon.md, sw/baseline/ascon_round.c, ascon_aead.c | Trạng thái 320 bit là gì? Giải mã khác mã hoá ở đâu? |
| [ ] T5 17/12 | Đường đi của lệnh `addi` qua IF → ID → EX → WB | notes/reading/cv32e40p.md, Lớp 1 | Lệnh làm gì ở từng tầng? |
| [ ] T6 18/12 | Lệnh `asconp` trong lõi (3 file đã sửa + ascon_round.sv) | `git diff core_original -- hw/rtl/cv32e40p` | Một lệnh `asconp` đi từ giải mã tới cất kết quả thế nào? |
| [ ] T7 19/12 | Vòng lặp hợp ngữ: tự gõ lại vòng mã hoá, chạy lại ra PASS | sw/asconp/ascon_aead_asm.c (todo_tu_go A9, A11) | Vì sao 25 chu kỳ/khối? Khi nào phải chèn `nop`? |
| [ ] CN 20/12 | Cách đo và kiểm tra | notes/on_tap_quyen.md, Chương 5 | Nhìn một số CRC sao biết 1089 bài đúng? |

## 2. Phần mở rộng (sau mục 1)

- [ ] Đọc hiểu bản thử E1/E2: `vivado/e1e2/src/` (mentor viết hộ → thêm vào todo_tu_go.md khi đưa vào repo).
- [ ] Duyệt cho đưa 3 file lõi đã sửa (decoder, id_stage, controller) + file mới vào `hw/`, `sw/`.
- [ ] E2 trên kit (hạn 21/12): nạp `vivado/e1e2/N2_E1/` và `N4_E1/`, đọc VIO, so với `xsim_ky_vong.txt` cùng thư mục.
- [ ] E1 (22–25/12): giải thích được 2 trường hợp lõi phải dừng 1 chu kỳ.
- [ ] Ghi số liệu E1/E2 vào notes/measurements.md sau khi đo trên kit.

## 3. Bổ sung số liệu còn thiếu (mỗi việc ≤ 30 phút)

- [ ] Công suất ước tính: `report_power` cho bản lõi gốc và bản có `asconp`.
- [ ] Chu kỳ riêng của p12 và p8 bằng lệnh `asconp`; mã hoá thông điệp 16 byte cho PA1.
- [ ] Kích thước mã (`.text`) riêng phần Ascon của PA1 (`riscv-none-elf-size`).
- [ ] Throughput: 25 MHz × 8 / (chu kỳ/byte); ví dụ 1 536 B: 25 × 8 / 2,23 ≈ 90 Mbps.
- [x] 15/12: mốc lõi gốc cùng hệ thống → +706 LUT (+16,4%), +11 FF (measurements.md).

## 4. Quyển

- [ ] **19/12:** làm theo `notes/cai_thien_quyen.md` (ảnh chụp, hình vẽ, bảng, công cụ). Chụp VIO + ảnh kit NGAY khi đo kit.

- [ ] Đổi toàn bộ số trong Ch.1–6 theo mục ★ BẢNG CHỐT của measurements.md (kết quả chính N2+E1; tái hiện +709 LUT / 16,5%, 52,50×; bỏ 704, 16,6%, 18,3%, 52,72) và bỏ hạn chế "mốc đo ở hệ thống khác".
- [ ] Mục 2.1: gửi hình RV32I.png để đưa đoạn viết lại vào 2_Tong_quan.tex.
- [ ] Bìa: điền email trường, tên chương trình đào tạo, học hàm/học vị thầy. Lời cảm ơn rút còn ≤ 150 từ.
- [ ] Tải `report/DoAn_overleaf.zip` lên Overleaf thành project MỚI, giữ project cũ.
- [ ] Viết phần E1/E2 (report/CHO_E1_E2.md) sau khi có số trên kit; hỏi trước khi thêm mục vào MUC_LUC.md.
- [ ] Tự viết lại quyển trên Overleaf (bản nháp mentor chỉ để tham khảo).

## 5. Hành chính

- [ ] Sau buổi 15/12: ghi ý kiến thầy vào notes/questions.md (câu -O2/-O3, E2/E1).
- [ ] Nói "cập nhật CONTEXT" để mentor viết lại CONTEXT.md (đang dừng ở 09/12).
- [ ] Báo giờ làm 12/12, 14/12, 15/12 và giờ kết thúc 10/12, 13/12.
- [ ] Tự commit (mentor không commit): notes/, report/, build script.
