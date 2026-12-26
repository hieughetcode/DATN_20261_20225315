// Đo bổ sung (15/12): chu kỳ của riêng hoán vị p12, p8; mã hoá 16 byte; mã hoá CÓ dữ liệu liên kết (AD).
// Dùng chung cho PA0 và PA1, chọn bằng cờ biên dịch:
//   PA0: sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/perf_extra.c
//   PA1: -DASCON_ISE [-DASCON_RPI=n] [-DASCON_HW_HZ=0|1] sw/baseline/ascon_round.c sw/asconp/ascon_aead_asm.c sw/tests/perf_extra.c
//        (ascon_round.c ở đây chỉ làm đáp án để kiểm tra kết quả hoán vị bằng lệnh asconp)
//
// Ô kết quả (0x1000_0000 + 4*i), số chu kỳ đã trừ 4 chu kỳ chi phí đo:
//   ô 1: p12      ô 2: p8      ô 3: mã hoá PT 16 B, AD 0
//   ô 4: mã hoá PT 0 B, AD 32 B    ô 5: mã hoá PT 32 B, AD 32 B (vector KAT số 1089)
//   ô 6: mã hoá PT 1536 B, AD 32 B ô 7: kích thước trạng thái cần lưu (luôn 40 byte, để kiểm tra đọc VIO)
//   ô 0: 0x600D600D nếu p12/p8 cho cùng kết quả với mô hình C; 0xBAD0nnnn nếu sai
// Với PA1, p12/p8 đo ngay trên 10 thanh ghi trạng thái (không tính nạp/cất state).
#include <stdint.h>
#include <stddef.h>

#define RES(i) (((volatile uint32_t *)0x10000000)[i])

void ascon_round(uint64_t s[5], uint8_t c);
void ascon_aead128_encrypt(uint8_t *c, uint8_t tag[16], const uint8_t *p, size_t plen,
                           const uint8_t *a, size_t alen, const uint8_t n[16], const uint8_t k[16]);

static inline uint32_t read_mcycle(void)
{
    uint32_t c;
    __asm__ volatile("csrr %0, mcycle" : "=r"(c));
    return c;
}

// Đáp án: nr vòng cuối bằng C (giống ascon_p của PA0)
static void perm_ref(uint64_t s[5], int nr)
{
    for (int i = 12 - nr; i < 12; i++)
        ascon_round(s, (uint8_t)(0xF0 - i * 0x0F));
}

#ifdef ASCON_ISE
// Cùng quy ước với sw/asconp/ascon_aead_asm.c (mặc định N=2 + E1)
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
#define ASCONP(r, rc) ".insn i 0x0B, 3, x0, x0, ((" #r "-1)<<8)|" #rc "\n\t"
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

// Hoán vị bằng lệnh asconp; trả về số chu kỳ của riêng chuỗi lệnh asconp
static uint32_t perm_test(uint64_t s[5], int nr)
{
    register uint32_t a2 asm("a2") = (uint32_t)s[0], a3 asm("a3") = (uint32_t)(s[0] >> 32);
    register uint32_t a4 asm("a4") = (uint32_t)s[1], a5 asm("a5") = (uint32_t)(s[1] >> 32);
    register uint32_t a6 asm("a6") = (uint32_t)s[2], a7 asm("a7") = (uint32_t)(s[2] >> 32);
    register uint32_t t3 asm("t3") = (uint32_t)s[3], t4 asm("t4") = (uint32_t)(s[3] >> 32);
    register uint32_t t5 asm("t5") = (uint32_t)s[4], t6 asm("t6") = (uint32_t)(s[4] >> 32);
    uint32_t c0, c1;
    if (nr == 12)
        asm volatile(HZ_NOP "csrr %[c0], mcycle\n\t" P4 P8 "csrr %[c1], mcycle\n\t" HZ_NOP
                     : "+r"(a2), "+r"(a3), "+r"(a4), "+r"(a5), "+r"(a6), "+r"(a7), "+r"(t3), "+r"(t4),
                       "+r"(t5), "+r"(t6), [c0] "=&r"(c0), [c1] "=&r"(c1));
    else
        asm volatile(HZ_NOP "csrr %[c0], mcycle\n\t" P8 "csrr %[c1], mcycle\n\t" HZ_NOP
                     : "+r"(a2), "+r"(a3), "+r"(a4), "+r"(a5), "+r"(a6), "+r"(a7), "+r"(t3), "+r"(t4),
                       "+r"(t5), "+r"(t6), [c0] "=&r"(c0), [c1] "=&r"(c1));
    s[0] = (uint64_t)a3 << 32 | a2;
    s[1] = (uint64_t)a5 << 32 | a4;
    s[2] = (uint64_t)a7 << 32 | a6;
    s[3] = (uint64_t)t4 << 32 | t3;
    s[4] = (uint64_t)t6 << 32 | t5;
    return c1 - c0 - 4;
}
#else
// PA0: hoán vị bằng C
static uint32_t perm_test(uint64_t s[5], int nr)
{
    uint32_t c0 = read_mcycle();
    perm_ref(s, nr);
    uint32_t c1 = read_mcycle();
    return c1 - c0 - 4;
}
#endif

static uint8_t key[16], nonce[16], ad[32], msg[1536], out[1536 + 16];

int main(void)
{
    uint32_t fail = 0;
    for (int i = 0; i < 16; i++)
    {
        key[i] = i;
        nonce[i] = 0x10 + i;
    }
    for (int i = 0; i < 32; i++)
        ad[i] = 0x30 + i;
    for (int i = 0; i < 1536; i++)
        msg[i] = (uint8_t)(0x20 + i);

    __asm__ volatile("csrw mcountinhibit, zero");

    // 1) p12, p8: đo và so với mô hình C (trạng thái đầu bất kỳ)
    static const int nrs[2] = {12, 8};
    for (int t = 0; t < 2; t++)
    {
        uint64_t s[5], r[5];
        for (int i = 0; i < 5; i++)
            s[i] = r[i] = 0x0123456789ABCDEFULL * (uint64_t)(i + 1) + (uint64_t)t;
        RES(t + 1) = perm_test(s, nrs[t]);
        perm_ref(r, nrs[t]);
        for (int i = 0; i < 5; i++)
            if (s[i] != r[i])
                fail++;
    }

    // 2) Mã hoá: (PT, AD) = (16, 0), (0, 32), (32, 32), (1536, 32)
    static const uint16_t pl[4] = {16, 0, 32, 1536};
    static const uint8_t al[4] = {0, 32, 32, 32};
    for (int t = 0; t < 4; t++)
    {
        uint32_t c0 = read_mcycle();
        ascon_aead128_encrypt(out, out + pl[t], msg, pl[t], ad, al[t], nonce, key);
        uint32_t c1 = read_mcycle();
        RES(t + 3) = c1 - c0 - 4;
    }

    RES(7) = 40;
    RES(0) = fail ? 0xBAD00000u + fail : 0x600D600Du;
    return 0;
}
