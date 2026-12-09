// Kiểm tra lệnh asconp trên CV32E40P: 1 vòng và 12 vòng, so với đáp án round_ref_pc.c
#include <stdint.h>
#define RES0 (*(volatile uint32_t *)0x10000000)
#define ASCONP(rc) ".insn i 0x0B, 3, x0, x0, " #rc "\n\t" // 1 lệnh asconp, hằng số rc

int main(void)
{
    // Gắn biến C vào đúng 10 thanh ghi state. Lane = {thanh ghi lẻ: nửa cao, chẵn: nửa thấp}
    register uint32_t a2 asm("a2") = 0x808C0001, a3 asm("a3") = 0x00001000; // x0 = IV
    register uint32_t a4 asm("a4") = 0x03020100, a5 asm("a5") = 0x07060504; // x1 = K0
    register uint32_t a6 asm("a6") = 0x0B0A0908, a7 asm("a7") = 0x0F0E0D0C; // x2 = K1
    register uint32_t t3 asm("t3") = 0x13121110, t4 asm("t4") = 0x17161514; // x3 = N0
    register uint32_t t5 asm("t5") = 0x1B1A1918, t6 asm("t6") = 0x1F1E1D1C; // x4 = N1
    uint32_t loi = 0;

    // ---- 1 vòng (F0) ----
    asm volatile("nop\n\t" ASCONP(0x0F0) "nop"
                 : "+r"(a2), "+r"(a3), "+r"(a4), "+r"(a5), "+r"(a6),
                   "+r"(a7), "+r"(t3), "+r"(t4), "+r"(t5), "+r"(t6));
    if (a3 != 0x6542B06E || a2 != 0xABD55B52 || a5 != 0x3631A123 || a4 != 0x5DF002C3 ||
        a7 != 0x3FFFFFFF || a6 != 0xFFFFFF74 || t4 != 0x3C389004 || t3 != 0x88A461B3 ||
        t6 != 0x1C1C1C1C || t5 != 0x1C1C1C1C)
        loi |= 1;

    // ---- 11 vòng còn lại (E1 ... 4B) -> tổng 12 vòng = p12 ----
    asm volatile("nop\n\t" ASCONP(0x0E1) ASCONP(0x0D2) ASCONP(0x0C3) ASCONP(0x0B4) ASCONP(0x0A5)
                     ASCONP(0x096) ASCONP(0x087) ASCONP(0x078) ASCONP(0x069) ASCONP(0x05A) ASCONP(0x04B) "nop"
                 : "+r"(a2), "+r"(a3), "+r"(a4), "+r"(a5), "+r"(a6),
                   "+r"(a7), "+r"(t3), "+r"(t4), "+r"(t5), "+r"(t6));
    if (a3 != 0xCDE34900 || a2 != 0xCDFCE2C8 || a5 != 0x948CBA14 || a4 != 0x1A58C1CB ||
        a7 != 0x1FEC9B5D || a6 != 0xAE69B43A || t4 != 0x620599FC || t3 != 0xD928DBAC ||
        t6 != 0x3D3290A9 || t5 != 0x0ED3B02F)
        loi |= 2;

    RES0 = loi ? (0xBAD0 | loi) : 42;
    return 0;
}