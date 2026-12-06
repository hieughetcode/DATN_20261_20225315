int main(void)
{
    *(volatile unsigned int *)0x10000000 = 0x2A; // ghi 0x2A vào thanh ghi KQ
    return 0;
}