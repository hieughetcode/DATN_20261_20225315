// Kiểm tra decoder: lõi nhậm lệnh asconp (opcode 0x0B, funct3 = 3) không ?
#define RES0 (*(volatile unsigned int *)0x10000000)

// Lõi gặp lệnh không hợp lệ
__attribute__((aligned(256))) void trap(void)
{
    RES0 = 0xBAD;
    while (1)
        ;
}

int main(void)
{
    asm volatile("csrw mtvec, %0" ::"r"(trap));
    asm volatile(".insn i 0x0B, 3, x0, x0, 0x0F0");
    RES0 = 42;
    return 0;
}