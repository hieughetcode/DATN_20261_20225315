#include <stdint.h>

// Macro xoay phải 64 bit: bit rơi ra bên phải quay vòng sang bên trái
#define ROTR(x, n) (((x) >> (n)) | ((x) << (64 - (n))))

// s[5] : state 320bit chia thành 5 lane 64 bit
// c: hằng số round
void ascon_round(uint64_t s[5], uint8_t c)
{
    uint64_t x0 = s[0], x1 = s[1], x2 = s[2], x3 = s[3], x4 = s[4];
    uint64_t t0, t1, t2, t3, t4;

    /* pC: xor hằng số vào S2 */
    x2 ^= c;

    /* pS: S-box 5 bit, chặt bit chiều dọc thu được 64 cột */
    // Trộn đầu vào (chỉ xor thôi)
    x0 ^= x4;
    x4 ^= x3;
    x2 ^= x1;
    // Tính giá trị tạm thời (lấy not x kế and với x kế nữa)
    t0 = ~x0 & x1;
    t1 = ~x1 & x2;
    t2 = ~x2 & x3;
    t3 = ~x3 & x4;
    t4 = ~x4 & x0;
    // Trộn phi tuyến (x xor ((not x kế) and (x kế nữa))
    x0 ^= t1;
    x1 ^= t2;
    x2 ^= t3;
    x3 ^= t4;
    x4 ^= t0;
    // Trộn đầu ra (trộn nhẹ đầu ra + not)
    x1 ^= x0;
    x0 ^= x4;
    x3 ^= x2;
    x2 = ~x2;
    /* pL: mỗi Lane xor với 2 bản xoay chính nó */
    // Hằng số xoay cho từng lane
    // Lane 0: 19 - 28
    // Lane 1: 61 - 39
    // Lane 2: 1 - 6
    // Lane 3: 10 - 17
    // Lane 4: 7 - 41
    x0 ^= ROTR(x0, 19) ^ ROTR(x0, 28);
    x1 ^= ROTR(x1, 61) ^ ROTR(x1, 39);
    x2 ^= ROTR(x2, 1) ^ ROTR(x2, 6);
    x3 ^= ROTR(x3, 10) ^ ROTR(x3, 17);
    x4 ^= ROTR(x4, 7) ^ ROTR(x4, 41);

    // Result
    s[0] = x0;
    s[1] = x1;
    s[2] = x2;
    s[3] = x3;
    s[4] = x4;
}