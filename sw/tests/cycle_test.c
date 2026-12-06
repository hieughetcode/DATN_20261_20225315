// Read CSR mcycle by inline assembly
static inline unsigned int read_mcycle(void)
{
    unsigned int c;
    __asm__ volatile("csrr %0, mcycle" : "=r"(c));
    return c;
}

int main(void)
{
    __asm__ volatile("csrw mcountinhibit, zero");
    unsigned int t0 = read_mcycle();
    unsigned int t1 = read_mcycle();

    *(volatile unsigned int *)0x10000000 = t1 - t0;
    return 0;
}