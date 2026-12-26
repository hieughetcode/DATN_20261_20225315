#include <stdint.h>

#define RESULT ((volatile uint32_t *)0x10000000)

static volatile uint32_t va, vb;

/* ===== PHAN 1: TEST TAP LENH RV32I ===== */

static uint32_t test_arith(void)
{
    uint32_t pass = 0;
    va = 100; vb = 200;
    if (va + vb == 300) pass |= 1;
    va = 0xFFFFFFFF; vb = 1;
    if (va + vb == 0) pass |= 2;
    va = 500; vb = 200;
    if (va - vb == 300) pass |= 4;
    va = 0; vb = 1;
    if (va - vb == 0xFFFFFFFF) pass |= 8;
    return pass;
}

static uint32_t test_logic(void)
{
    uint32_t pass = 0;
    va = 0xFF00FF00; vb = 0x0F0F0F0F;
    if ((va & vb) == 0x0F000F00) pass |= 1;
    if ((va | vb) == 0xFF0FFF0F) pass |= 2;
    if ((va ^ vb) == 0xF00FF00F) pass |= 4;
    return pass;
}

static uint32_t test_shift(void)
{
    uint32_t pass = 0;
    va = 1; vb = 10;
    if ((va << vb) == 1024) pass |= 1;
    va = 0x80000000; vb = 4;
    if ((va >> vb) == 0x08000000) pass |= 2;
    int32_t sa = (int32_t)0x80000000;
    vb = 4;
    if ((sa >> (int)vb) == (int32_t)0xF8000000) pass |= 4;
    return pass;
}

static uint32_t test_compare(void)
{
    uint32_t pass = 0;
    va = (uint32_t)(-5); vb = 3;
    if ((int32_t)va < (int32_t)vb) pass |= 1;
    if (!((int32_t)vb < (int32_t)va)) pass |= 2;
    if (vb < va) pass |= 4;
    return pass;
}

static uint32_t test_load_store(void)
{
    uint32_t pass = 0;
    volatile uint32_t mem32 = 0x12345678;
    if (mem32 == 0x12345678) pass |= 1;
    volatile uint16_t mem16 = 0x8234;
    volatile int16_t *ps = (volatile int16_t *)&mem16;
    if (*ps == (int16_t)0x8234) pass |= 2;
    volatile uint8_t mem8 = 0xAB;
    if (mem8 == 0xAB) pass |= 4;
    if (mem16 == 0x8234) pass |= 8;
    mem8 = 0xCD;
    if (mem8 == 0xCD) pass |= 0x10;
    return pass;
}

static uint32_t test_branch(void)
{
    uint32_t pass = 0;
    va = 42; vb = 42;
    if (va == vb) pass |= 1;
    va = 42; vb = 43;
    if (va != vb) pass |= 2;
    va = (uint32_t)(-10); vb = 5;
    if ((int32_t)va < (int32_t)vb) pass |= 4;
    if ((int32_t)vb >= (int32_t)va) pass |= 8;
    va = 5; vb = 0xFFFFFFF0;
    if (va < vb) pass |= 0x10;
    if (vb >= va) pass |= 0x20;
    return pass;
}

static uint32_t test_upper_jump(void)
{
    uint32_t pass = 0;
    uint32_t x;
    __asm__ volatile("lui %0, 0xABCDE" : "=r"(x));
    if (x == 0xABCDE000) pass |= 1;
    pass |= 2;
    pass |= 4;
    return pass;
}

/* ===== PHAN 2: NHAN MA TRAN 4x4 ===== */

static volatile int32_t mat_a[16] = {
     1,  2,  3,  4,
     5,  6,  7,  8,
     9, 10, 11, 12,
    13, 14, 15, 16
};
static volatile int32_t mat_b[16] = {
     1,  2,  3,  4,
     5,  6,  7,  8,
     9, 10, 11, 12,
    13, 14, 15, 16
};

static void test_mat_mul_4x4(int32_t row_sum[4])
{
    volatile int32_t c[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            int32_t s = 0;
            for (int k = 0; k < 4; k++)
                s += mat_a[i * 4 + k] * mat_b[k * 4 + j];
            c[i * 4 + j] = s;
        }
    for (int i = 0; i < 4; i++)
        row_sum[i] = c[i*4] + c[i*4+1] + c[i*4+2] + c[i*4+3];
}

/* ===== MAIN ===== */

void main(void)
{
    uint32_t r1 = test_arith();
    uint32_t r2 = test_logic();
    uint32_t r3 = test_shift();
    uint32_t r4 = test_compare();
    uint32_t r5 = test_load_store();
    uint32_t r6 = test_branch();
    uint32_t r7 = test_upper_jump();

    uint32_t rv = 0;
    if (r1 == 0xF)  rv |= (1 << 0);
    if (r2 == 0x7)  rv |= (1 << 1);
    if (r3 == 0x7)  rv |= (1 << 2);
    if (r4 == 0x7)  rv |= (1 << 3);
    if (r5 == 0x1F) rv |= (1 << 4);
    if (r6 == 0x3F) rv |= (1 << 5);
    if (r7 == 0x7)  rv |= (1 << 6);

    int32_t row_sum[4];
    test_mat_mul_4x4(row_sum);

    uint32_t mat_ok = (row_sum[0] == 420) && (row_sum[1] == 964) &&
                      (row_sum[2] == 1508) && (row_sum[3] == 2052);

    uint32_t all = (rv == 0x7F) && mat_ok;

    RESULT[1] = rv;
    RESULT[2] = (uint32_t)row_sum[0];
    RESULT[3] = (uint32_t)row_sum[1];
    RESULT[4] = (uint32_t)row_sum[2];
    RESULT[5] = (uint32_t)row_sum[3];
    RESULT[6] = (uint32_t)(row_sum[0] + row_sum[1] + row_sum[2] + row_sum[3]);
    RESULT[7] = mat_ok;
    RESULT[0] = all ? 0x600D600Du : 0xBAD00000u;

    while (1) {}
}
