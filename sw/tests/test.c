unsigned int read_cycle(void)
{
    unsigned int c;
    __asm__ volatile("csrr %0, mcycle" : "=r"(c));
    return c;
}
int add42(int x) { return x + 42; }