#include <stdint.h>
#include <stddef.h>

// Tùy chọn biên dịch của phần mở rộng. Mặc định = cấu hình CHÍNH N=2 + E1 (chốt 19/12), cần phần cứng mặc định.
//   -DASCON_RPI=n    E2: số vòng mỗi lệnh asconp (1, 2, 4 hoặc 8); phần cứng phải có ASCON_CFG_ROUNDS >= n
//   -DASCON_HW_HZ=1  E1: lõi tự dừng khi có xung đột -> bỏ các nop chèn tay quanh asconp; =0: giữ nop
//   Bản tái hiện bài (1) (phần cứng 1 vòng, không E1): -DASCON_RPI=1 -DASCON_HW_HZ=0
#ifndef ASCON_RPI
#define ASCON_RPI 2
#endif
#ifndef ASCON_HW_HZ
#define ASCON_HW_HZ 1
#endif
#if ASCON_HW_HZ
#define HZ_NOP ""
#else
#define HZ_NOP "nop\n\t"
#endif

// 1 lệnh asconp làm r vòng: opcode 0x0B, funct3 3, imm = {0, r - 1 (3 bit), hằng số vòng đầu (8 bit)}
#define ASCONP(r, rc) ".insn i 0x0B, 3, x0, x0, ((" #r "-1)<<8)|" #rc "\n\t"
// P8 = 8 vòng cuối (B4 ... 4B) dùng chung cho p8 và p12; P4 = 4 vòng đầu của p12 (F0 E1 D2 C3)
#if ASCON_RPI == 1
#define P4 ASCONP(1, 0x0F0) ASCONP(1, 0x0E1) ASCONP(1, 0x0D2) ASCONP(1, 0x0C3)
#define P8 ASCONP(1, 0x0B4) ASCONP(1, 0x0A5) ASCONP(1, 0x096) ASCONP(1, 0x087) \
    ASCONP(1, 0x078) ASCONP(1, 0x069) ASCONP(1, 0x05A) ASCONP(1, 0x04B)
#elif ASCON_RPI == 2
#define P4 ASCONP(2, 0x0F0) ASCONP(2, 0x0D2)
#define P8 ASCONP(2, 0x0B4) ASCONP(2, 0x096) ASCONP(2, 0x078) ASCONP(2, 0x05A)
#elif ASCON_RPI == 4
#define P4 ASCONP(4, 0x0F0)
#define P8 ASCONP(4, 0x0B4) ASCONP(4, 0x078)
#elif ASCON_RPI == 8
#define P4 ASCONP(4, 0x0F0)
#define P8 ASCONP(8, 0x0B4)
#else
#error "ASCON_RPI phai la 1, 2, 4 hoac 8"
#endif

// Ascon-p[nr] bằng lệnh asconp: nạp state vào 10 thanh ghi -> nr lệnh -> cất ra
static void ascon_p(uint64_t s[5], int nr)
{
    // lane i = {thanh ghi lẻ: nửa cao, thanh ghi chẵn: nửa thấp}
    register uint32_t a2 asm("a2") = (uint32_t)s[0], a3 asm("a3") = (uint32_t)(s[0] >> 32);
    register uint32_t a4 asm("a4") = (uint32_t)s[1], a5 asm("a5") = (uint32_t)(s[1] >> 32);
    register uint32_t a6 asm("a6") = (uint32_t)s[2], a7 asm("a7") = (uint32_t)(s[2] >> 32);
    register uint32_t t3 asm("t3") = (uint32_t)s[3], t4 asm("t4") = (uint32_t)(s[3] >> 32);
    register uint32_t t5 asm("t5") = (uint32_t)s[4], t6 asm("t6") = (uint32_t)(s[4] >> 32);

    if (nr == 12) // p12: F0 E1 D2 C3 + 8 vòng cuối
        asm volatile(HZ_NOP P4 P8 HZ_NOP
                     : "+r"(a2), "+r"(a3), "+r"(a4), "+r"(a5), "+r"(a6),
                       "+r"(a7), "+r"(t3), "+r"(t4), "+r"(t5), "+r"(t6));
    else // p8
        asm volatile(HZ_NOP P8 HZ_NOP
                     : "+r"(a2), "+r"(a3), "+r"(a4), "+r"(a5), "+r"(a6),
                       "+r"(a7), "+r"(t3), "+r"(t4), "+r"(t5), "+r"(t6));

    s[0] = ((uint64_t)a3 << 32) | a2;
    s[1] = ((uint64_t)a5 << 32) | a4;
    s[2] = ((uint64_t)a7 << 32) | a6;
    s[3] = ((uint64_t)t4 << 32) | t3;
    s[4] = ((uint64_t)t6 << 32) | t5;
}

#define STATE_IN                                                                            \
    register uint32_t a2 asm("a2") = (uint32_t)s[0], a3 asm("a3") = (uint32_t)(s[0] >> 32); \
    register uint32_t a4 asm("a4") = (uint32_t)s[1], a5 asm("a5") = (uint32_t)(s[1] >> 32); \
    register uint32_t a6 asm("a6") = (uint32_t)s[2], a7 asm("a7") = (uint32_t)(s[2] >> 32); \
    register uint32_t t3 asm("t3") = (uint32_t)s[3], t4 asm("t4") = (uint32_t)(s[3] >> 32); \
    register uint32_t t5 asm("t5") = (uint32_t)s[4], t6 asm("t6") = (uint32_t)(s[4] >> 32)
#define STATE_OUT                     \
    s[0] = ((uint64_t)a3 << 32) | a2; \
    s[1] = ((uint64_t)a5 << 32) | a4; \
    s[2] = ((uint64_t)a7 << 32) | a6; \
    s[3] = ((uint64_t)t4 << 32) | t3; \
    s[4] = ((uint64_t)t6 << 32) | t5
#define STATE_OPS "+r"(a2), "+r"(a3), "+r"(a4), "+r"(a5), "+r"(a6), "+r"(a7), "+r"(t3), "+r"(t4), "+r"(t5), "+r"(t6)

// AD: nb khoi 16 B: S0||S1 ^= A -> p8
static void absorb_blocks(uint64_t s[5], const uint8_t *a, size_t nb)
{
    STATE_IN;
    const uint8_t *end = a + 16 * nb;
    uint32_t w0, w1, w2, w3;
    asm volatile(
        ".balign 4\n"   /* đầu vòng thẳng hàng 4 byte: tránh +1 chu kỳ khi nhảy về lệnh 32 bit lệch 2 byte */
        "1:\n\t"
        "lw   %[w0], 0(%[a])\n\t"
        "lw   %[w1], 4(%[a])\n\t"
        "lw   %[w2], 8(%[a])\n\t"
        "lw   %[w3], 12(%[a])\n\t"
        "xor  a2, a2, %[w0]\n\t"
        "xor  a3, a3, %[w1]\n\t"
        "xor  a4, a4, %[w2]\n\t"
        "xor  a5, a5, %[w3]\n\t"
        "addi %[a], %[a], 16\n\t"
        P8
        "bne  %[a], %[end], 1b\n\t"
        HZ_NOP
        : STATE_OPS, [a] "+r"(a), [w0] "=&r"(w0), [w1] "=&r"(w1), [w2] "=&r"(w2), [w3] "=&r"(w3)
        : [end] "r"(end)
        : "memory");
    STATE_OUT;
}

// Ma hoa: nb khoi 16 B: S0||S1 ^= P, C = S0||S1 -> p8
static void encrypt_blocks(uint64_t s[5], uint8_t *c, const uint8_t *p, size_t nb)
{
    STATE_IN;
    const uint8_t *end = p + 16 * nb;
    uint32_t w0, w1, w2, w3;
    asm volatile(
        ".balign 4\n"   /* đầu vòng thẳng hàng 4 byte: tránh +1 chu kỳ khi nhảy về lệnh 32 bit lệch 2 byte */
        "1:\n\t"
        "lw   %[w0], 0(%[p])\n\t"
        "lw   %[w1], 4(%[p])\n\t"
        "lw   %[w2], 8(%[p])\n\t"
        "lw   %[w3], 12(%[p])\n\t"
        "xor  a2, a2, %[w0]\n\t"
        "xor  a3, a3, %[w1]\n\t"
        "xor  a4, a4, %[w2]\n\t"
        "xor  a5, a5, %[w3]\n\t"
        "sw   a2, 0(%[c])\n\t"
        "sw   a3, 4(%[c])\n\t"
        "sw   a4, 8(%[c])\n\t"
        "sw   a5, 12(%[c])\n\t"
        "addi %[p], %[p], 16\n\t"
        "addi %[c], %[c], 16\n\t"
        P8
        "bne  %[p], %[end], 1b\n\t"
        HZ_NOP
        : STATE_OPS, [p] "+r"(p), [c] "+r"(c), [w0] "=&r"(w0), [w1] "=&r"(w1), [w2] "=&r"(w2), [w3] "=&r"(w3)
        : [end] "r"(end)
        : "memory");
    STATE_OUT;
}

// Giai ma: nb khoi 16 B: P = S0||S1 ^ C, S0||S1 = C -> p8
static void decrypt_blocks(uint64_t s[5], uint8_t *p, const uint8_t *c, size_t nb)
{
    STATE_IN;
    const uint8_t *end = c + 16 * nb;
    uint32_t w0, w1, w2, w3, x;
    asm volatile(
        ".balign 4\n"   /* đầu vòng thẳng hàng 4 byte: tránh +1 chu kỳ khi nhảy về lệnh 32 bit lệch 2 byte */
        "1:\n\t"
        "lw   %[w0], 0(%[c])\n\t"
        "lw   %[w1], 4(%[c])\n\t"
        "lw   %[w2], 8(%[c])\n\t"
        "lw   %[w3], 12(%[c])\n\t"
        "xor  %[x], a2, %[w0]\n\t"
        "sw   %[x], 0(%[p])\n\t"
        "mv   a2, %[w0]\n\t"
        "xor  %[x], a3, %[w1]\n\t"
        "sw   %[x], 4(%[p])\n\t"
        "mv   a3, %[w1]\n\t"
        "xor  %[x], a4, %[w2]\n\t"
        "sw   %[x], 8(%[p])\n\t"
        "mv   a4, %[w2]\n\t"
        "xor  %[x], a5, %[w3]\n\t"
        "sw   %[x], 12(%[p])\n\t"
        "mv   a5, %[w3]\n\t"
        "addi %[c], %[c], 16\n\t"
        "addi %[p], %[p], 16\n\t"
        P8
        "bne  %[c], %[end], 1b\n\t"
        HZ_NOP
        : STATE_OPS, [p] "+r"(p), [c] "+r"(c), [w0] "=&r"(w0), [w1] "=&r"(w1), [w2] "=&r"(w2), [w3] "=&r"(w3), [x] "=&r"(x)
        : [end] "r"(end)
        : "memory");
    STATE_OUT;
}

#define ASCON_IV 0x00001000808C0001ULL       // IV của Ascon-AEAD128 (SP 800-232)
#define DSEP 0x8000000000000000ULL           // bit "hết phần AD, đến phần P"
#define PAD(i) ((uint64_t)0x01 << (8 * (i))) // byte 0x01 đặt ở vị trí byte i

// Đọc n byte thành 1 word 64 bit theo little-endian (byte thấp nhất là byte 0)
static uint64_t load_le(const uint8_t *b, size_t n)
{
    uint64_t x = 0;
    for (size_t i = 0; i < n; i++)
    {
        x |= (uint64_t)b[i] << (8 * i);
    }
    return x;
}

// Ghi n byte thấp của word ra mảng, little-endian
static void store_le(uint8_t *b, uint64_t x, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        b[i] = (uint8_t)(x >> (8 * i));
    }
}

// Đổ khối cuối vào rate S0||S1 kèm padding
static void absorb_last(uint64_t s[5], const uint8_t *x, size_t len)
{
    if (len >= 8)
    {
        s[0] ^= load_le(x, 8);
        s[1] ^= load_le(x + 8, len - 8) ^ PAD(len - 8);
    }
    else
    {
        s[0] ^= load_le(x, len) ^ PAD(len);
    }
}

void ascon_aead128_encrypt(uint8_t *c, uint8_t tag[16],
                           const uint8_t *p, size_t plen,
                           const uint8_t *a, size_t alen,
                           const uint8_t n[16], const uint8_t k[16])
{
    uint64_t s[5];
    uint64_t k0 = load_le(k, 8), k1 = load_le(k + 8, 8);

    /* Khởi tạo: S = IV || K || N -> p12 -> S3||S4 ^= K */
    s[0] = ASCON_IV;
    s[1] = k0;
    s[2] = k1;
    s[3] = load_le(n, 8);
    s[4] = load_le(n + 8, 8);
    ascon_p(s, 12);
    s[3] ^= k0;
    s[4] ^= k1;

    /* Kết tập dữ liệu: mỗi khối 16 byte -> p8, khối cuối có padding */
    if (alen > 0)
    {
        size_t nb = alen / 16; // số khối AD đủ 16 byte
        if (nb)
        {
            absorb_blocks(s, a, nb);
            a += 16 * nb;
            alen -= 16 * nb;
        }
        absorb_last(s, a, alen);
        ascon_p(s, 8);
    }
    // Note: Khối 4 luôn lật ngay cả khi không có AD
    s[4] ^= DSEP;

    /* Plaintext: rate ^= P với rate chính là C -> p8, khối cuối không xay nha -.- */
    size_t nb = plen / 16; // số khối P đủ 16 byte
    if (nb)
    {
        encrypt_blocks(s, c, p, nb);
        p += 16 * nb;
        c += 16 * nb;
        plen -= 16 * nb;
    }
    absorb_last(s, p, plen);
    if (plen >= 8)
    {
        store_le(c, s[0], 8);
        store_le(c + 8, s[1], plen - 8);
    }
    else
    {
        store_le(c, s[0], plen);
    }

    /* Kết thúc: S2||S3 ^= K -> p12 -> T = (S3||S4) ^ K */
    s[2] ^= k0;
    s[3] ^= k1;
    ascon_p(s, 12);
    store_le(tag, s[3] ^ k0, 8);
    store_le(tag + 8, s[4] ^ k1, 8);
}

// Giải mã + kiểm tra tag. Trả về 0 nếu tag đúng, -1 nếu sai.
// Khi tag sai: xoá toàn bộ P (không được trả bản rõ chưa xác thực).
int ascon_aead128_decrypt(uint8_t *p, const uint8_t *c, size_t clen,
                          const uint8_t tag[16],
                          const uint8_t *a, size_t alen,
                          const uint8_t n[16], const uint8_t k[16])
{
    uint64_t s[5];
    uint64_t k0 = load_le(k, 8), k1 = load_le(k + 8, 8);
    uint8_t *p_start = p; // nhớ đầu mảng để xoá nếu tag sai
    size_t len = clen;

    /* Khởi tạo + AD: giống hệt mã hoá */
    s[0] = ASCON_IV;
    s[1] = k0;
    s[2] = k1;
    s[3] = load_le(n, 8);
    s[4] = load_le(n + 8, 8);
    ascon_p(s, 12);
    s[3] ^= k0;
    s[4] ^= k1;

    if (alen > 0)
    {
        size_t nb = alen / 16; // số khối AD đủ 16 byte
        if (nb)
        {
            absorb_blocks(s, a, nb);
            a += 16 * nb;
            alen -= 16 * nb;
        }
        absorb_last(s, a, alen);
        ascon_p(s, 8);
    }
    s[4] ^= DSEP;

    /* Ciphertext: P = S ^ C, sau đó rate = C -> p8 */
    size_t nb = clen / 16; // số khối C đủ 16 byte
    if (nb)
    {
        decrypt_blocks(s, p, c, nb);
        p += 16 * nb;
        c += 16 * nb;
        clen -= 16 * nb;
    }

    /* Khối cuối (0..15 byte, không xay): P = S ^ C,
       rồi S ^= P -> các byte đó của S thành đúng C, absorb_last thêm luôn padding */
    if (clen >= 8)
    {
        store_le(p, s[0] ^ load_le(c, 8), 8);
        store_le(p + 8, s[1] ^ load_le(c + 8, clen - 8), clen - 8);
    }
    else
    {
        store_le(p, s[0] ^ load_le(c, clen), clen);
    }
    absorb_last(s, p, clen);

    /* Kết thúc: giống mã hoá, nhưng SO tag thay vì xuất.
       Dùng XOR + OR thay vì memcmp: luôn so đủ 16 byte (thời gian không lộ vị trí sai), và -nostdlib không có memcmp */
    s[2] ^= k0;
    s[3] ^= k1;
    ascon_p(s, 12);
    uint64_t diff = (s[3] ^ k0 ^ load_le(tag, 8)) | (s[4] ^ k1 ^ load_le(tag + 8, 8));

    if (diff != 0)
    {
        for (size_t i = 0; i < len; i++)
            p_start[i] = 0;
        return -1;
    }
    return 0;
}
