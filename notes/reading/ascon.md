# Ascon / NIST SP 800-232

## Tóm tắt kỹ thuật (mentor ghi sẵn)
- Ascon-AEAD128 (NIST SP 800-232, 8/2025): little-endian, IV 0x00001000808C0001, rate 128 bit, p12 / p8, key/nonce/tag 128 bit.
- KAT: ascon-c, thư mục asconaead128, file LWC_AEAD_KAT_128_128.txt.

## Ý tưởng (Nền 3 – ascon.isec.tugraz.at)

### Trang Home
- Ascon: họ thuật toán mã hoá xác thực + băm, nhẹ, tối ưu, dễ triển khai, chống tấn công kênh kề
- Được NIST chọn làm chuẩn trong cuộc thi Lightweight Cryptography (2019–2023); đặc tả trong NIST SP 800-232 ("Ascon-Based Lightweight Cryptography Standards for Constrained Devices: Authenticated Encryption, Hash, and Extendable Output Functions")
- Tính năng:
  1. Mã hoá xác thực, băm, xác thực thông điệp – tất cả dùng chung MỘT hoán vị nhẹ (single lightweight permutation), theo cấu trúc sponge/duplex
  2. Tối ưu cho cả phần mềm và phần cứng, nhất là thiết bị bị giới hạn tài nguyên
  3. Dễ triển khai, chống tấn công kênh kề, có "misuse resilience"
- Thiết kế và bảo trì: TU Graz, Infineon Technologies (công ty bán dẫn), Intel Labs, Radboud University
- Thuật ngữ:
  | Thuật ngữ              | Nghĩa                                                                            |
  | ---------------------- | -------------------------------------------------------------------------------- |
  | Kênh kề (side-channel) | Đoán khoá bằng cách đo thời gian chạy, điện năng… chứ không bằng toán            |
  | Sponge/duplex          | Hút dữ liệu vào state (XOR) → vắt (chạy hoán vị) → lấy kết quả ra; lặp theo khối |
  | Misuse resilience      | Lỡ dùng lại nonce vẫn không bị phá hoàn toàn                                     |
- 🔑 Liên quan đề tài: mọi chức năng dùng chung 1 hoán vị → tăng tốc hoán vị (như bài 1) là mọi thứ nhanh lên

### Trang Specification
- AEAD = mã hoá + xác thực: giấu nội dung VÀ phát hiện bị sửa
  | Vào                              | Ra                                    |
  | -------------------------------- | ------------------------------------- |
  | K (128 bit)                      | C (bản mã, dài bằng P)                |
  | N (128 bit, dùng 1 lần)          | T (tag, 128 bit) = con dấu niêm phong |
  | A (không giấu nhưng được bảo vệ) |                                       |
  | P (cần giấu)                     |                                       |
- State 320 bit = 5 word S0–S4 × 64 bit → trên CV32E40P cần 10 thanh ghi 32 bit
  - Rate 128 bit (S0‖S1) = "cửa sổ" đổ dữ liệu vào/ra; Capacity 192 bit (S2‖S3‖S4) = phần kín, nguồn an toàn
- Permutation = "máy xay": Ascon-p[12] (12 round, xay kỹ), Ascon-p[8] (8 round)
- 1 round = 3 bước:
  | Bước | Tên                                  | Làm gì                                                                                      |
  | ---- | ------------------------------------ | ------------------------------------------------------------------------------------------- |
  | pC   | Addition of Round Constants          | XOR 1 byte (khác nhau mỗi round) vào S2. Round đầu p[12]: 0xF0                              |
  | pS   | Nonlinear Substitution (S-box 5 bit) | Trộn DỌC: bit i của 5 word → S-box → ghi lại; 64 cột cùng lúc (bit-sliced) bằng xor/and/not |
  | pL   | Linear Diffusion                     | Trộn NGANG: mỗi word ⊕ 2 bản xoay của chính nó (vd S0 ⊕ rot19 ⊕ rot28)                      |

### 4 giai đoạn Ascon-AEAD128 (tóm tắt của mình)
1. Initialization: state = IV‖K‖N → p[12] → XOR K vào 128 bit cuối (S3‖S4)
2. Associated Data: mỗi block Aᵢ XOR vào rate → p[8]; A lẻ thì padding; cuối giai đoạn lật 1 bit (domain separation: hết A, bắt đầu P). Không có A thì bỏ qua nhưng vẫn lật bit
3. Plaintext: mỗi Pᵢ XOR vào rate → rate lúc đó chính là Cᵢ → p[8]; block cuối không xay; block lẻ padding
4. Finalization: XOR K vào S2‖S3 → p[12] → T = (S3‖S4) ⊕ K
- Một câu: Init (p12) → đổ A (p8) → đổ P lấy C (p8) → niêm phong lấy T (p12)
- Giải mã: giống hệt, Pᵢ = rate ⊕ Cᵢ; cuối cùng tính lại T, khác thì từ chối
- Vì sao tăng tốc permutation: 1536 B = 96 block → ~96×8 + 12 + 12 ≈ 792 round; XOR vào/ra rất nhẹ → gần như toàn bộ thời gian nằm ở permutation

### Ví dụ "Ascon tí hon" (KHÔNG phải Ascon thật, chỉ giữ cách vận hành)
- State 8 bit = rate 4 bit ‖ capacity 4 bit; K = 0110, N = 1001; máy xay f(x) = xoay trái 3 bit rồi XOR 0101 1010
- Mã hoá P1 = 1100, P2 = 0101 (bỏ qua A, IV):
  | Bước         | Tính                                                                     | State     |
  | ------------ | ------------------------------------------------------------------------ | --------- |
  | Init         | K‖N = 0110 1001 → f                                                      | 0001 0001 |
  | P1           | 0001 ⊕ 1100 = 1101 → C1 = 1101 → f(1101 0001)                            | 1101 0100 |
  | P2 (cuối)    | 1101 ⊕ 0101 = 1000 → C2 = 1000, không xay                                | 1000 0100 |
  | Finalization | cap ⊕ K: 0100 ⊕ 0110 = 0010 → f(1000 0010) = 0100 1110 → T = 1110 ⊕ 0110 | T = 1000  |
- Giải mã đúng: P1 = 0001 ⊕ 1101 = 1100, P2 = 1101 ⊕ 1000 = 0101, T' = 1000 = T → chấp nhận
- Kẻ xấu sửa C1 = 1111 → state lệch → T' = 0000 ≠ 1000 → từ chối

### Ý tưởng mở rộng bậc 2 (để dành)
- Ascon-Hash256 / XOF dùng CÙNG permutation → lệnh Ascon-p tăng tốc được luôn hashing, gần như không sửa phần cứng → đo speedup Ascon-Hash256, so với bài báo

## SP 800-232 (đầu tuần 2)
- Ascon-p: …
- Ascon-AEAD128: …
- Khác biệt so với Ascon v1.2: …
- Chưa hiểu: …
