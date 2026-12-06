unsigned int a = 45; // Giá trị đầu -> .data
unsigned int b;      // Không gán giá trị -> .bss, crt0 phải xóa về 0

int main(void)
{
    b = b + 2;
    *(volatile unsigned int *)0x10000000 = a + b;
    return 0;
}