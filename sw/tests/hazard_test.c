// E1: kiểm tra xung đột dữ liệu quanh lệnh asconp, KHÔNG chèn nop.
// Build: powershell -ExecutionPolicy Bypass -File sw/build.ps1 sw/tests/hazard_test.c sw/baseline/ascon_round.c
// Kết quả: ô 0 = 600D600D nếu mọi ca đúng, 0xBAD0nnnn nếu nnnn ca sai. Ô 1 = mặt nạ ca sai (bit i = ca i).
//   Ô 2..7 = số chu kỳ của các cặp lệnh (đã trừ chi phí đo), xem cuối main().
// Trên lõi PA1 (chưa có E1) các ca nhóm A và B phải SAI: đó là bằng chứng xung đột có thật.
#include <stdint.h>
#define RES(i) (((volatile uint32_t *)0x10000000)[i])
#define ASCONP(rc) ".insn i 0x0B, 3, x0, x0, " #rc "\n\t" // 1 vòng

void ascon_round(uint64_t s[5], uint8_t c); // bản C của PA0, dùng làm đáp án

static struct
{
    uint32_t in[10];  //  0(s0): trạng thái trước khi chạy ca
    uint32_t out[10]; // 40(s0): trạng thái sau khi chạy ca
    uint32_t t0, t1;  // 80(s0), 84(s0)
    uint32_t mem;     // 88(s0)
    uint32_t alt[2];  // 92(s0): dữ liệu cho các lệnh nạp
} d;

static uint32_t fail_mask, want_t0;

// Nạp 10 thanh ghi (kèm 2 nop để phần chuẩn bị không tự gây xung đột) -> thân ca -> cất 10 thanh ghi
#define RUN(body)                                                                       \
    asm volatile(".option push\n\t.option norvc\n\t"                                    \
                 "lw a2,0(%0)\n\tlw a3,4(%0)\n\tlw a4,8(%0)\n\tlw a5,12(%0)\n\t"        \
                 "lw a6,16(%0)\n\tlw a7,20(%0)\n\tlw t3,24(%0)\n\tlw t4,28(%0)\n\t"     \
                 "lw t5,32(%0)\n\tlw t6,36(%0)\n\tli t0,0\n\tnop\n\tnop\n\t" body       \
                 "nop\n\tnop\n\t"                                                       \
                 "sw a2,40(%0)\n\tsw a3,44(%0)\n\tsw a4,48(%0)\n\tsw a5,52(%0)\n\t"     \
                 "sw a6,56(%0)\n\tsw a7,60(%0)\n\tsw t3,64(%0)\n\tsw t4,68(%0)\n\t"     \
                 "sw t5,72(%0)\n\tsw t6,76(%0)\n\tsw t0,80(%0)\n\t.option pop\n\t"      \
                 : : "r"(&d), "r"(want_t0)                                              \
                 : "a2", "a3", "a4", "a5", "a6", "a7", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "memory")

static uint32_t exp_st[10]; // đáp án trạng thái

static void init(void)
{
    for (int i = 0; i < 10; i++)
        d.in[i] = exp_st[i] = 0x01234567u * (i + 3) + 0x89ABCDEFu;
    d.alt[0] = 0xDEADBEEF;
    d.alt[1] = 0x13579BDF;
    d.mem = 0;
}

static void exp_round(uint8_t rc)
{
    uint64_t s[5];
    for (int i = 0; i < 5; i++)
        s[i] = ((uint64_t)exp_st[2 * i + 1] << 32) | exp_st[2 * i];
    ascon_round(s, rc);
    for (int i = 0; i < 5; i++)
    {
        exp_st[2 * i] = (uint32_t)s[i];
        exp_st[2 * i + 1] = (uint32_t)(s[i] >> 32);
    }
}

static void check(int id, int ok)
{
    for (int i = 0; i < 10; i++)
        ok &= d.out[i] == exp_st[i];
    if (!ok)
        fail_mask |= 1u << id;
}

// Số chu kỳ của một đoạn lệnh, trừ 4 chu kỳ chi phí đo (như bench_aead.c)
#define CYC(body) ({ uint32_t a_, b_;                                                        \
    asm volatile(".option push\n\t.option norvc\n\t.balign 4\n\tcsrr %0, mcycle\n\t" "nop\n\t" body \
                 "nop\n\tcsrr %1, mcycle\n\t.option pop" : "=&r"(a_), "=&r"(b_) : "r"(&d)         \
                 : "a2", "a3", "a4", "a5", "a6", "a7", "t0", "t1", "t2", "t3", "t4", "t5", "t6");   \
    b_ - a_; })

int main(void)
{
    // ---- Nhóm A: nạp vào thanh ghi trạng thái rồi tới asconp ngay ----
    init(); exp_st[0] = 0xDEADBEEF; exp_round(0xF0);
    RUN("lw a2,92(%0)\n\t" ASCONP(0xF0)); check(0, 1);

    init(); exp_st[9] = 0x13579BDF; exp_round(0xE1);
    RUN("lw t6,96(%0)\n\t" ASCONP(0xE1)); check(1, 1);

    init(); exp_st[4] = 0xEF; exp_round(0xD2);
    RUN("lbu a6,92(%0)\n\t" ASCONP(0xD2)); check(2, 1);

    init(); exp_st[1] = 0xDFDEADBE; exp_round(0xC3); // nạp lệch địa chỉ: 2 lần truy cập bộ nhớ
    RUN("lw a3,93(%0)\n\t" ASCONP(0xC3)); check(3, 1);

    // ---- Nhóm B: asconp rồi tới lệnh đọc thanh ghi trạng thái ngay ----
    init(); exp_round(0xF0); // cổng A
    RUN(ASCONP(0xF0) "add t0,a2,x0\n\t"); check(4, d.t0 == exp_st[0]);

    init(); exp_round(0xF0); // cổng B
    RUN(ASCONP(0xF0) "xor t0,x0,a5\n\t"); check(5, d.t0 == exp_st[3]);

    init(); exp_round(0xF0); // lệnh nén 16 bit
    RUN(ASCONP(0xF0) ".option rvc\n\tc.mv t0,a3\n\t.option norvc\n\t"); check(6, d.t0 == exp_st[1]);

    init(); exp_round(0xF0); // lệnh ghi bộ nhớ
    RUN(ASCONP(0xF0) "sw t5,88(%0)\n\t"); check(7, d.mem == exp_st[8]);

    init(); exp_round(0xF0); want_t0 = exp_st[0]; // rẽ nhánh so với giá trị đúng
    RUN(ASCONP(0xF0) "beq a2,%1,1f\n\tli t0,1\n\t1:\n\t"); check(8, d.t0 == 0);

    init(); exp_round(0xF0); exp_st[2] += 1; // vừa đọc vừa ghi
    RUN(ASCONP(0xF0) "addi a4,a4,1\n\t"); check(9, 1);

    init(); exp_round(0xF0); // lệnh CSR
    RUN(ASCONP(0xF0) "csrw mscratch,a7\n\tcsrr t0,mscratch\n\t"); check(10, d.t0 == exp_st[5]);

    // jalr đọc rs1 ngay ở tầng ID. Trạng thái dưới đây được chọn để a2 = ...7020 trước vòng và ...7000 sau vòng
    // (bộ nhớ lệnh chỉ giải mã 15 bit địa chỉ). Đoạn mã ở 0x7000 đặt t0 = 1, ở 0x7020 đặt t0 = 2, rồi nhảy về t1.
    {
        static const uint32_t js[10] = {0x00007020, 0xB401995D, 0xAC88486D, 0xDF9747D9, 0xED95C43E,
                                        0x5BEEEE6E, 0x624B0389, 0x066B970D, 0xD4E46D7C, 0x5A59C894};
        volatile uint32_t *good = (uint32_t *)0x7000, *bad = (uint32_t *)0x7020;
        good[0] = 0x00100293; bad[0] = 0x00200293; // li t0,1 / li t0,2
        good[1] = bad[1] = 0x00030067;             // jr t1
        init();
        for (int i = 0; i < 10; i++)
            d.in[i] = exp_st[i] = js[i];
        exp_round(0xF0);
        RUN("la t1,1f\n\t" ASCONP(0xF0) "jalr x0,0(a2)\n\t1:\n\t"); check(11, d.t0 == 1);
    }

    // ---- Nhóm C: kết hợp ----
    init(); exp_st[0] = 0xDEADBEEF; exp_round(0xF0); exp_round(0xE1);
    RUN("lw a2,92(%0)\n\t" ASCONP(0xF0) ASCONP(0xE1) "add t0,t6,x0\n\t"); check(12, d.t0 == exp_st[9]);

    init(); exp_round(0xF0); exp_st[3] = 0xDEADBEEF; // nạp SAU asconp: giá trị nạp phải thắng
    RUN(ASCONP(0xF0) "lw a5,92(%0)\n\t"); check(13, 1);

    // ---- Nhóm D: không có xung đột, phải đúng trên mọi phiên bản ----
    init(); exp_st[3] += 1; exp_round(0xF0);
    RUN("addi a5,a5,1\n\t" ASCONP(0xF0)); check(14, 1);

    init(); exp_st[2] = (uint32_t)(((uint64_t)exp_st[0] * exp_st[1]) >> 32); exp_round(0xF0); // nhân nhiều chu kỳ
    RUN("mulhu a4,a2,a3\n\t" ASCONP(0xF0)); check(15, 1);

    init(); exp_st[7] = exp_st[0] / 1000; exp_round(0xF0);
    RUN("li t2,1000\n\tdivu t4,a2,t2\n\t" ASCONP(0xF0)); check(16, 1);

    init(); exp_round(0xF0); exp_round(0xE1); exp_round(0xD2);
    RUN(ASCONP(0xF0) ASCONP(0xE1) ASCONP(0xD2)); check(17, 1);

    RES(1) = fail_mask;

    // ---- Số chu kỳ: mạch chỉ được dừng khi thật sự có xung đột ----
    asm volatile("csrw mcountinhibit, zero");
    uint32_t base = CYC("");
    RES(2) = CYC(ASCONP(0xF0) ASCONP(0xE1) ASCONP(0xD2) ASCONP(0xC3)) - base; // 4 asconp liền nhau: 4
    RES(3) = CYC(ASCONP(0xF0) "add t0,t1,t1\n\t") - base;                     // không đọc trạng thái: 2
    RES(4) = CYC("lw t0,92(%2)\n\t" ASCONP(0xF0)) - base;                     // nạp vào thanh ghi khác: 2
    RES(5) = CYC(ASCONP(0xF0) "add t0,a2,x0\n\t") - base;                     // xung đột B: 3 (PA1: 2)
    RES(6) = CYC("lw a2,92(%2)\n\t" ASCONP(0xF0)) - base;                     // xung đột A: 3 (PA1: 2)
    RES(7) = CYC("lw a2,92(%2)\n\t" ASCONP(0xF0) "add t0,a2,x0\n\t") - base;  // cả hai: 5 (PA1: 3)

    uint32_t n = 0;
    for (uint32_t m = fail_mask; m; m &= m - 1)
        n++;
    RES(0) = n ? 0xBAD00000u + n : 0x600D600Du;
    return 0;
}
