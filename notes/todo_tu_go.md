# Phần mentor viết hộ – cần tự hiểu / tự gõ lại

Thầy yêu cầu mọi mã phải tự viết. Đánh dấu [x] khi: (1) đọc hiểu, (2) tự gõ lại (hoặc giải thích được không nhìn code), (3) chạy lại vẫn PASS.
Lập 09/12/2026. Thứ tự ưu tiên: A4, A5 → A1 → A8 → A3, A2, A6.

| #   | File / phần                                                            | Hiểu | Tự gõ / giải thích | Chạy lại PASS |
| --- | ---------------------------------------------------------------------- | ---- | ------------------ | ------------- |
| A4  | hw/rtl/soc/cv32e40p_system_top.sv – 8 ô KQ, res_idx_q                  | [x]  | [ ]                | [ ]           |
| A5  | hw/rtl/soc/pynq_z2_top.sv – locked_once, VIO                           | [ ]  | [ ]                | [ ]           |
| A1  | sw/baseline/ascon_aead.c – ascon_aead128_decrypt                       | [ ]  | [ ]                | [ ]           |
| A8  | report/Chuong/ (Ch.1, Tóm tắt, Lời cảm ơn), notes/weekly/2026-12-08.md | [ ]  | [ ] (tự sửa giọng) | –             |
| A3  | sw/tests/bench_aead.c – CRC-32, 1089 KAT tự sinh                       | [ ]  | [ ]                | [ ]           |
| A2  | sw/tests/kat_check_pc.c – kiểm 3 chiều                                 | [ ]  | [ ]                | [ ]           |
| A6  | IP VIO + Tcl (create_ip vio_0)                                         | [ ]  | [ ]                | –             |
| A7  | hw/tb/tb_bench_aead.sv – in O1..O7                                     | [ ]  | –                  | –             |
| A9  | sw/asconp/ascon_aead_asm.c – absorb/encrypt/decrypt_blocks (asm)       | [ ]  | [ ]                | [ ]           |
| A10 | sw/tests/long_ref_pc.c + LONG_CRC trong bench_aead.c (12/12)           | [ ]  | [ ]                | [ ]           |
| A11 | `.balign 4` đầu 3 vòng asm trong ascon_aead_asm.c (12/12)              | [ ]  | [ ] (giải thích)   | [ ]           |
| A12 | hw/scripts/build_bitstream.tcl, sim_bench.ps1; create_clock trong xdc  | [ ]  | [ ] (giải thích)   | [ ]           |
| A13 | E2: hw/rtl/asconp/ascon_pkg.sv, ascon_rounds.sv; decoder (kiểm số vòng), id_stage (ascon_rounds_ex) (13/12) | [ ] | [ ] | [ ] |
| A14 | E1: cv32e40p_controller.sv (khối dừng ID + jr_stall), id_stage (ascon_src_a/bc), decoder (ascon_en_dec_o) (13/12) | [ ] | [ ] | [ ] |
| A15 | sw/asconp/ascon_aead_asm.c: ASCON_RPI, ASCON_HW_HZ; sw/tests/hazard_test.c (13/12) | [ ] | [ ] | [ ] |
| A16 | sw/tests/perf_extra.c (p12/p8, 16 B, có AD); report_power trong build_bitstream.tcl (15/12) | [ ] | [ ] | [ ] |

## Kiến thức đi kèm và câu thầy có thể hỏi

**A4 – 8 ô kết quả**
- Giải mã địa chỉ: addr[31:28] = 1 → vùng KQ; addr[4:2] → ô 0..7 (0x1000_0000 + 4i).
- Mảng packed `logic [7:0][31:0]`.
- OBI: rdata về SAU 1 chu kỳ so với req → phải nhớ chỉ số ô vào `res_idx_q` (cùng lý do với `sel_res_q`).
- Hỏi: "Vì sao cần res_idx_q?"

**A5 – reset và VIO trên kit**
- `locked` của clk_wiz = 1 khi clock ra đã ổn định.
- Đồng bộ 2 FF (CDC) khi tín hiệu đi sang miền clock khác.
- Khởi tạo `= '0` khi khai báo: chỉ dùng được trên FPGA (bitstream nạp giá trị đầu), ASIC không có.
- Nguồn 125 MHz chập chờn khi không cắm LAN → clk_wiz mất khoá → CPU reset định kỳ → sửa bằng locked_once.
- Hỏi: "LED nháy do đâu, sửa thế nào?"

**A1 – giải mã Ascon-AEAD128**
- Duplex: P = S ⊕ C, rồi S = C (để trạng thái giống hệt lúc mã hoá).
- Khối cuối: tính P rồi absorb_last (đệm byte 0x01) như mã hoá.
- So sánh tag thời gian hằng: XOR rồi OR, không dừng sớm (chống tấn công đo thời gian).
- Tag sai → xoá P, trả −1 (không trả bản rõ chưa xác thực).
- Đọc: phần giải mã Ascon-AEAD128 trong SP 800-232, đối chiếu từng dòng.
- Hỏi: "Sao gán S = C chứ không phải S = P?", "Sao không dùng memcmp?"

**A8 – văn bản**
- 3 hướng tăng tốc (phần mềm / bộ đồng xử lý / ISE) + ưu nhược; 3 hạn chế của bài (1).
- Mỗi tài liệu đã cite (steinegger2020, cheng2023, gewehr2024, survey): đọc ít nhất Abstract + Kết luận.
- Hỏi: "Bài gewehr2024 nói gì?"

**A3 – bench 1089 KAT trên kit**
- Vì sao CRC-32: đáp án 1089 vector quá lớn cho RAM 32 KB → so 1 số 32 bit (A9EC2C35).
- CRC-32 zlib: đa thức đảo 0xEDB88320, giá trị đầu 0xFFFFFFFF, đảo bit cuối.
- Đầu vào tự sinh: Key 00..0F, Nonce 10..1F, PT 0x20+i, AD 0x30+i; Count = ptlen×33 + adlen + 1.
- `volatile` khi ghi thanh ghi thiết bị (MMIO); RES(0) = 600D600D/BAD…, RES(1) CRC, RES(2..6) chu kỳ mã hoá, RES(7) giải mã.
- Hỏi: "Chỉ nhìn 1 số sao biết 1089 vector đúng?"

**A2 – kiểm 3 chiều trên PC**
- Định dạng file KAT (Count, Key, Nonce, PT, AD, CT).
- Tính toàn vẹn AEAD: lật 1 bit tag / CT / AD → phải từ chối.
- Điền sẵn P = 0xAA để chứng minh hàm đã xoá P khi tag sai.

**A6 – VIO**
- VIO đọc tín hiệu trong FPGA qua JTAG; debug hub; file .ltx để Hardware Manager biết tên probe.
- Tài nguyên VIO là đồ nghề đo → không tính vào % tăng của lõi (mốc cpu_i 4238 LUT / 2062 FF).

**A9 – vòng lặp asm bản 2b (10/12)**
- Amdahl: bản 1 mỗi khối 16 B ≈ 526 chu kỳ, asconp chỉ ≈ 8 → phần C bao quanh mới là chỗ chậm.
- State giữ nguyên trong 10 thanh ghi suốt vòng lặp; lw/sw 4 byte (little-endian, không đảo byte).
- Ràng buộc inline asm: "+r" (đọc và sửa), "=&r" early-clobber (không trùng thanh ghi đầu vào), "memory".
- Nhãn cục bộ `1:` / `1b`; vòng asm chạy ≥ 1 lần nên cần `if (nb)`.
- Hazard: lệnh ngay sau asconp là bne (không đọc state); nop khi thoát khối asm.
- Hỏi: "Sao bản 1 chỉ 3,5×?", "Giải mã sao phải có biến x?"

**A10 – kiểm tra thông điệp dài**
- KAT chỉ có PT ≤ 32 B → 5 độ dài đo hiệu năng (0…1536 B) chưa có đáp án chuẩn.
- Đáp án = CRC-32 của CT‖tag do PA0 (đã đúng 1089 KAT) tính trên PC; mentor đối chiếu thêm bằng một bản Python viết lại từ SP 800-232 → trùng 5/5.
- CRC tính SAU khi đọc mcycle → không lẫn vào số chu kỳ.
- Hỏi: "Bản mã 1536 B đúng hay chỉ giải mã ngược lại được?"

**A11 – căn lề vòng lặp**
- Lõi nạp lệnh theo word 4 B; lệnh 32 bit bắt đầu ở địa chỉ lẻ 2 B nằm vắt qua 2 word.
- Nhảy tới lệnh như vậy: cv32e40p_aligner.sv vào trạng thái BRANCH_MISALIGNED, chờ word thứ 2 → +1 chu kỳ.
- Bản kit 10/12: đích vòng mã hoá 0x90A (lệch) → 26 chu kỳ/khối; giải mã 0xED0 (thẳng) → không mất.
- `.balign 4` chèn nop (nếu cần) trước nhãn 1: → vòng luôn thẳng hàng, số chu kỳ không phụ thuộc thứ tự link.
- Hỏi: "Vì sao 23 lệnh lại tốn 26 chu kỳ?"

**A12 – dựng lại phần cứng không cần project Vivado**
- Non-project flow: create_ip → synth_ip → read_verilog → synth/opt/place/route → write_bitstream + .ltx (cho VIO).
- create_clock 125 MHz ở cổng vào: lock_sync/locked_once chạy bằng clock này, ngoài clk_wiz → thiếu thì TIMING-17/27.
- Hỏi: "Không có thư mục vivado/ thì dựng lại bitstream thế nào?"

**A13 – E2: một lệnh nhiều vòng**
- instr[30:28] = số vòng − 1 (3 bit → tối đa 8). N khối ascon_round nối tiếp; vòng k dùng hằng số rc − 15k (F0, E1, D2…); mạch chọn lấy kết quả sau đúng số vòng lệnh yêu cầu.
- Lệnh đòi nhiều vòng hơn phần cứng có (N) → illegal instruction. p12 = 4 + 8 nên N = 8 cũng chỉ cần 2 lệnh.
- Chu kỳ/khối = 17 + 8/N: tăng N chỉ giảm phần 8/N → lợi ích giảm dần, LUT tăng gần tuyến tính, N = 8 thành đường găng.
- Hỏi: "Sao chọn N = 2/4 mà không 8?", "Hằng số vòng thứ hai lấy đâu ra?"

**A14 – E1: lõi tự dừng khi xung đột**
- asconp đọc 10 thanh ghi ở EX, ghi ở cuối EX, không có forwarding → 2 trường hợp ID phải chờ 1 chu kỳ: (1) lw ở EX ghi vào thanh ghi trạng thái, asconp ở ID; (2) asconp ở EX, lệnh ở ID đọc thanh ghi trạng thái.
- Chỉ tính cổng mà lệnh thật sự dùng (rega/regb/regc_used) để không dừng thừa.
- jalr đọc rs1 ngay ở ID → phải bật cả jr_stall (cấy lỗi bỏ dòng này → ca 11 của hazard_test sai).
- ascon_en_dec_o: tín hiệu chưa bị deassert_we chặn, tránh vòng tổ hợp (stall → deassert_we → hết asconp → hết stall).
- Hỏi: "Ví dụ một xung đột?", "Sao không forwarding?"

**A16 – đo bổ sung**
- p12 bằng lệnh: 12 chu kỳ (N = 1) so với 2 011 bằng C; AD 32 B tốn thêm ≈ 187 chu kỳ.
- report_power vectorless: chỉ so tương đối giữa các cấu hình, không phải công suất thật.
