# Bài (1) – Steinegger & Primas, CARDIS 2020

"A Fast and Compact RISC-V Accelerator for Ascon and Friends" (ePrint 2020/1083).
Repo: github.com/Steinegger/riscv_asconp_accelerator (hw_core, sw).

## Tóm tắt kỹ thuật (mentor ghi sẵn – đối chiếu khi đọc)
- Lệnh I-type, opcode custom-0 0x0B, funct3 = 3; rd, rs1 không dùng.
- Immediate: bit 11 đảo endian, bit 10–8 số vòng, bit 7–0 hằng số vòng.
- State 320 bit nằm cố định ở x12–x17, x28–x31 (a2–a7, t3–t6). Không thêm cổng regfile, mux 10 thanh ghi.
- 1 vòng/chu kỳ, tổ hợp.
- Hazard: lệnh ngay trước không được ghi thanh ghi state; load vào state phải cách ≥ 2 lệnh.
- Lõi gốc RI5CY commit 528ddd4. ASIC 65 nm, 50 MHz: lõi 45,6 kGE, thêm 4,7 kGE.
- Ascon-128 v1.2: 15 chu kỳ/khối mã hóa, ~2,1 cycles/byte @1536 B, ~50× so với C -O3.

## Ghi chép của mình
- Bài toán: …
- Ý tưởng chính: …
- Định dạng lệnh: …
- Ràng buộc / hạn chế: …
- Số liệu để đối chiếu: …
- Câu hỏi còn chưa hiểu: …
