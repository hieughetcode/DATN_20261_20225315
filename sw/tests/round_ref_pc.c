#include <stdio.h>
#include <stdint.h>

void ascon_round(uint64_t s[5], uint8_t c);

int main(void)
{
    // State khởi tạo: IV, Key, Nonce, đọc little-endian
    uint64_t s[5] = {0x00001000808C0001ULL, 0x0706050403020100ULL, 0x0F0E0D0C0B0A0908ULL,
                     0x1716151413121110ULL, 0x1F1E1D1C1B1A1918ULL};

    ascon_round(s, 0xF0);
    for (int i = 0; i < 5; i++)
    {
        printf("1 vong: x%d = %016llX\n", i, (unsigned long long)s[i]);
    }
    for (int r = 1; r < 12; r++)
    {
        ascon_round(s, (uint8_t)(0xF0 - r * 0x0F));
    }
    for (int i = 0; i < 5; i++)
    {
        printf("p12:    x%d = %016llX\n", i, (unsigned long long)s[i]);
    }
    return 0;
}