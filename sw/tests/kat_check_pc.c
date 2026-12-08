// Kiểm tra Ascon-AEAD128 với TOÀN BỘ KAT chính thức (1089 vector) – chạy trên PC, không chạy trên RISC-V.
// Nguồn KAT: ascon-c, crypto_aead/asconaead128/LWC_AEAD_KAT_128_128.txt (đã tải về ref/kat/).
//
// Với mỗi vector kiểm tra 3 điều:
//   (1) Mã hoá:  encrypt(PT) == CT ‖ tag
//   (2) Giải mã: decrypt(CT, tag) trả 0 và ra đúng PT
//   (3) Từ chối: lật 1 bit (lần lượt ở tag, ở CT nếu có, ở AD nếu có) -> decrypt phải trả -1 và xoá P về 0
//
// Build + chạy (MinGW, từ thư mục gốc repo):
//   gcc -O2 -std=c99 -o sw/build/kat_check.exe sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/kat_check_pc.c
//   sw/build/kat_check.exe ref/kat/LWC_AEAD_KAT_128_128.txt
// Mong đợi: "Ma hoa 1089/1089 | Giai ma 1089/1089 | Tu choi 1089/1089" và mã thoát 0

#include <stdio.h>
#include <stdint.h>
#include <string.h>

void ascon_aead128_encrypt(uint8_t *c, uint8_t tag[16],
                           const uint8_t *p, size_t plen,
                           const uint8_t *a, size_t alen,
                           const uint8_t n[16], const uint8_t k[16]);

int ascon_aead128_decrypt(uint8_t *p, const uint8_t *c, size_t clen,
                          const uint8_t tag[16],
                          const uint8_t *a, size_t alen,
                          const uint8_t n[16], const uint8_t k[16]);

// Đổi chuỗi hex "0A1B..." thành mảng byte, trả về số byte
static size_t hex_to_bytes(const char *s, uint8_t *out)
{
    size_t n = 0;
    unsigned v;
    while (*s && *s != '\n' && *s != '\r' && sscanf(s, "%2x", &v) == 1)
    {
        out[n++] = (uint8_t)v;
        s += 2;
    }
    return n;
}

// Mảng toàn 0?
static int all_zero(const uint8_t *x, size_t n)
{
    for (size_t i = 0; i < n; i++)
        if (x[i])
            return 0;
    return 1;
}

// Giải mã bản đã bị sửa: phải trả -1 và P bị xoá về 0
static int rejected(uint8_t *back, const uint8_t *ct, size_t ptlen,
                    const uint8_t *ad, size_t adlen, const uint8_t *nonce, const uint8_t *key)
{
    memset(back, 0xAA, 64); // rác, để chắc chắn hàm thật sự xoá
    return ascon_aead128_decrypt(back, ct, ptlen, ct + ptlen, ad, adlen, nonce, key) == -1 &&
           all_zero(back, ptlen);
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Dung: %s <file KAT>\n", argv[0]);
        return 2;
    }
    FILE *f = fopen(argv[1], "r");
    if (!f)
    {
        printf("Khong mo duoc %s\n", argv[1]);
        return 2;
    }

    char line[1024];
    uint8_t key[16], nonce[16], pt[64], ad[64], ct[96], out[96], back[64];
    size_t ptlen = 0, adlen = 0, ctlen;
    int count = 0, enc_pass = 0, dec_pass = 0, rej_pass = 0, fails = 0;

    while (fgets(line, sizeof line, f))
    {
        if (!strncmp(line, "Key = ", 6))
            hex_to_bytes(line + 6, key);
        else if (!strncmp(line, "Nonce = ", 8))
            hex_to_bytes(line + 8, nonce);
        else if (!strncmp(line, "PT = ", 5))
            ptlen = hex_to_bytes(line + 5, pt);
        else if (!strncmp(line, "AD = ", 5))
            adlen = hex_to_bytes(line + 5, ad);
        else if (!strncmp(line, "CT = ", 5))
        { // CT trong file = bản mã ‖ tag
            ctlen = hex_to_bytes(line + 5, ct);
            count++;
            int ok_enc, ok_dec, ok_rej;

            // (1) Mã hoá
            ascon_aead128_encrypt(out, out + ptlen, pt, ptlen, ad, adlen, nonce, key);
            ok_enc = (ctlen == ptlen + 16 && memcmp(out, ct, ctlen) == 0);

            // (2) Giải mã CT chuẩn
            memset(back, 0xAA, sizeof back);
            ok_dec = (ascon_aead128_decrypt(back, ct, ptlen, ct + ptlen, ad, adlen, nonce, key) == 0 &&
                      memcmp(back, pt, ptlen) == 0);

            // (3) Lật 1 bit ở tag / CT / AD -> phải bị từ chối; lật lại sau mỗi lần thử
            ct[ptlen] ^= 0x01;
            ok_rej = rejected(back, ct, ptlen, ad, adlen, nonce, key);
            ct[ptlen] ^= 0x01;
            if (ptlen > 0)
            {
                ct[0] ^= 0x80;
                ok_rej &= rejected(back, ct, ptlen, ad, adlen, nonce, key);
                ct[0] ^= 0x80;
            }
            if (adlen > 0)
            {
                ad[adlen - 1] ^= 0x01;
                ok_rej &= rejected(back, ct, ptlen, ad, adlen, nonce, key);
                ad[adlen - 1] ^= 0x01;
            }

            enc_pass += ok_enc;
            dec_pass += ok_dec;
            rej_pass += ok_rej;
            if (!(ok_enc && ok_dec && ok_rej) && ++fails <= 5) // in tối đa 5 lỗi đầu
                printf("FAIL Count = %d (PT %u byte, AD %u byte): ma hoa %s, giai ma %s, tu choi %s\n",
                       count, (unsigned)ptlen, (unsigned)adlen,
                       ok_enc ? "ok" : "SAI", ok_dec ? "ok" : "SAI", ok_rej ? "ok" : "SAI");
        }
    }
    fclose(f);
    printf("Ma hoa %d/%d | Giai ma %d/%d | Tu choi %d/%d\n",
           enc_pass, count, dec_pass, count, rej_pass, count);
    return (enc_pass == count && dec_pass == count && rej_pass == count) ? 0 : 1;
}
