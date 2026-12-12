// Đáp án cho kiểm tra thông điệp DÀI trên CV32E40P – chạy trên PC (MinGW), không chạy trên RISC-V.
// KAT chính thức chỉ có PT ≤ 32 byte -> các độ dài đo hiệu năng (64..1536 B) cần đáp án riêng.
// Chương trình mã hoá đúng đầu vào mà bench_aead.c dùng ở phần đo chu kỳ:
//   Key = 00..0F, Nonce = 10..1F, PT[i] = (0x20 + i) mod 256, AD rỗng, độ dài 0/64/256/1024/1536 byte
// rồi in CRC-32 của CT‖tag từng độ dài. Dán 5 giá trị in ra vào bảng LONG_CRC trong bench_aead.c.
//
// Vì sao tin được đáp án: ascon_aead.c (PA0) đã đúng 1089/1089 KAT trên PC (kat_check_pc.c).
//
// Build + chạy (từ thư mục gốc repo):
//   gcc -O2 -std=c99 -o sw/build/long_ref.exe sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/long_ref_pc.c
//   sw/build/long_ref.exe

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

void ascon_aead128_encrypt(uint8_t *c, uint8_t tag[16],
                           const uint8_t *p, size_t plen,
                           const uint8_t *a, size_t alen,
                           const uint8_t n[16], const uint8_t k[16]);

// CRC-32 giống hệt bench_aead.c (đa thức đảo 0xEDB88320, đầu 0xFFFFFFFF, cuối đảo bit)
static uint32_t crc32(const uint8_t *b, unsigned n)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned i = 0; i < n; i++)
    {
        crc ^= b[i];
        for (int k = 0; k < 8; k++)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

int main(void)
{
    static const unsigned lens[5] = {0, 64, 256, 1024, 1536};
    static uint8_t key[16], nonce[16], msg[1536], out[1536 + 16];

    for (int i = 0; i < 16; i++)
    {
        key[i] = (uint8_t)i;
        nonce[i] = (uint8_t)(0x10 + i);
    }
    for (int i = 0; i < 1536; i++)
        msg[i] = (uint8_t)(0x20 + i);

    printf("static const uint32_t LONG_CRC[5] = {");
    for (int t = 0; t < 5; t++)
    {
        ascon_aead128_encrypt(out, out + lens[t], msg, lens[t], 0, 0, nonce, key);
        printf("0x%08lXu%s", (unsigned long)crc32(out, lens[t] + 16), t < 4 ? ", " : "};\n");
    }
    return 0;
}
