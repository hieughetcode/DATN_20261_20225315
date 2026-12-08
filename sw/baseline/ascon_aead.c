#include <stdint.h>
#include <stddef.h>

void ascon_round(uint64_t s[5], uint8_t c);

#define ASCON_IV 0x00001000808C0001ULL       // IV của Ascon-AEAD128 (SP 800-232)
#define DSEP 0x8000000000000000ULL           // bit "hết phần AD, đến phần P"
#define PAD(i) ((uint64_t)0x01 << (8 * (i))) // byte 0x01 đặt ở vị trí byte i

// Ascon-p[nr]: chạy nr vòng cuối trong 12 hằng số F0, E1, D2, ..., 4B
static void ascon_p(uint64_t s[5], int nr)
{
    for (int i = 12 - nr; i < 12; i++)
    {
        ascon_round(s, (uint8_t)(0xF0 - i * 0x0F));
    }
}

// Đọc n byte thành 1 word 64 bit theo little-endian (byte thấp nhất là byte 0)
static uint64_t load_le(const uint8_t *b, size_t n)
{
    uint64_t x = 0;
    for (size_t i = 0; i < n; i++)
    {
        x |= (uint64_t)b[i] << (8 * i);
    }
    return x;
}

// Ghi n byte thấp của word ra mảng, little-endian
static void store_le(uint8_t *b, uint64_t x, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        b[i] = (uint8_t)(x >> (8 * i));
    }
}

// Đổ khối cuối vào rate S0||S1 kèm padding
static void absorb_last(uint64_t s[5], const uint8_t *x, size_t len)
{
    if (len >= 8)
    {
        s[0] ^= load_le(x, 8);
        s[1] ^= load_le(x + 8, len - 8) ^ PAD(len - 8);
    }
    else
    {
        s[0] ^= load_le(x, len) ^ PAD(len);
    }
}

void ascon_aead128_encrypt(uint8_t *c, uint8_t tag[16],
                           const uint8_t *p, size_t plen,
                           const uint8_t *a, size_t alen,
                           const uint8_t n[16], const uint8_t k[16])
{
    uint64_t s[5];
    uint64_t k0 = load_le(k, 8), k1 = load_le(k + 8, 8);

    /* Khởi tạo: S = IV || K || N -> p12 -> S3||S4 ^= K */
    s[0] = ASCON_IV;
    s[1] = k0;
    s[2] = k1;
    s[3] = load_le(n, 8);
    s[4] = load_le(n + 8, 8);
    ascon_p(s, 12);
    s[3] ^= k0;
    s[4] ^= k1;

    /* Kết tập dữ liệu: mỗi khối 16 byte -> p8, khối cuối có padding */
    if (alen > 0)
    {
        while (alen >= 16)
        {
            s[0] ^= load_le(a, 8);
            s[1] ^= load_le(a + 8, 8);
            ascon_p(s, 8);
            a += 16;
            alen -= 16;
        }
        absorb_last(s, a, alen);
        ascon_p(s, 8);
    }
    // Note: Khối 4 luôn lật ngay cả khi không có AD
    s[4] ^= DSEP;

    /* Plaintext: rate ^= P với rate chính là C -> p8, khối cuối không xay nha -.- */
    while (plen >= 16)
    {
        s[0] ^= load_le(p, 8);
        s[1] ^= load_le(p + 8, 8);
        store_le(c, s[0], 8);
        store_le(c + 8, s[1], 8);
        ascon_p(s, 8);
        p += 16;
        c += 16;
        plen -= 16;
    }
    absorb_last(s, p, plen);
    if (plen >= 8)
    {
        store_le(c, s[0], 8);
        store_le(c + 8, s[1], plen - 8);
    }
    else
    {
        store_le(c, s[0], plen);
    }

    /* Kết thúc: S2||S3 ^= K -> p12 -> T = (S3||S4) ^ K */
    s[2] ^= k0;
    s[3] ^= k1;
    ascon_p(s, 12);
    store_le(tag, s[3] ^ k0, 8);
    store_le(tag + 8, s[4] ^ k1, 8);
}

// Giải mã + kiểm tra tag. Trả về 0 nếu tag đúng, -1 nếu sai.
// Khi tag sai: xoá toàn bộ P (không được trả bản rõ chưa xác thực).
int ascon_aead128_decrypt(uint8_t *p, const uint8_t *c, size_t clen,
                          const uint8_t tag[16],
                          const uint8_t *a, size_t alen,
                          const uint8_t n[16], const uint8_t k[16])
{
    uint64_t s[5];
    uint64_t k0 = load_le(k, 8), k1 = load_le(k + 8, 8);
    uint8_t *p_start = p; // nhớ đầu mảng để xoá nếu tag sai
    size_t len = clen;

    /* Khởi tạo + AD: giống hệt mã hoá */
    s[0] = ASCON_IV;
    s[1] = k0;
    s[2] = k1;
    s[3] = load_le(n, 8);
    s[4] = load_le(n + 8, 8);
    ascon_p(s, 12);
    s[3] ^= k0;
    s[4] ^= k1;

    if (alen > 0)
    {
        while (alen >= 16)
        {
            s[0] ^= load_le(a, 8);
            s[1] ^= load_le(a + 8, 8);
            ascon_p(s, 8);
            a += 16;
            alen -= 16;
        }
        absorb_last(s, a, alen);
        ascon_p(s, 8);
    }
    s[4] ^= DSEP;

    /* Ciphertext: P = S ^ C, sau đó rate = C -> p8 */
    while (clen >= 16)
    {
        uint64_t c0 = load_le(c, 8), c1 = load_le(c + 8, 8);
        store_le(p, s[0] ^ c0, 8);
        store_le(p + 8, s[1] ^ c1, 8);
        s[0] = c0;
        s[1] = c1;
        ascon_p(s, 8);
        p += 16;
        c += 16;
        clen -= 16;
    }

    /* Khối cuối (0..15 byte, không xay): P = S ^ C,
       rồi S ^= P -> các byte đó của S thành đúng C, absorb_last thêm luôn padding */
    if (clen >= 8)
    {
        store_le(p, s[0] ^ load_le(c, 8), 8);
        store_le(p + 8, s[1] ^ load_le(c + 8, clen - 8), clen - 8);
    }
    else
    {
        store_le(p, s[0] ^ load_le(c, clen), clen);
    }
    absorb_last(s, p, clen);

    /* Kết thúc: giống mã hoá, nhưng SO tag thay vì xuất.
       Dùng XOR + OR thay vì memcmp: luôn so đủ 16 byte (thời gian không lộ vị trí sai), và -nostdlib không có memcmp */
    s[2] ^= k0;
    s[3] ^= k1;
    ascon_p(s, 12);
    uint64_t diff = (s[3] ^ k0 ^ load_le(tag, 8)) | (s[4] ^ k1 ^ load_le(tag + 8, 8));

    if (diff != 0)
    {
        for (size_t i = 0; i < len; i++)
            p_start[i] = 0;
        return -1;
    }
    return 0;
}
