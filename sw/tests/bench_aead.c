// PA0: kiểm tra ĐỦ 1089 KAT (mã hoá + giải mã + từ chối tag sai) và đo chu kỳ Ascon-AEAD128 (C thuần) trên CV32E40P.
// Chạy trên kit (đọc 8 ô bằng VIO). Phần 1089 KAT mất ~40 triệu chu kỳ (~1,6 s @ 25 MHz) -> XSim rất lâu (~1 giờ).
//
// Build (từ thư mục gốc repo):
//   powershell -ExecutionPolicy Bypass -File sw/build.ps1 sw/baseline/ascon_round.c sw/baseline/ascon_aead.c sw/tests/bench_aead.c
//
// Vì sao không nhúng file KAT: CT‖tag của 1089 vector ~34 KB > RAM 32 KB.
// Mọi vector trong ref/kat/LWC_AEAD_KAT_128_128.txt theo cùng quy luật (đã kiểm tra bằng script trên PC):
//   Key = 00 01 .. 0F, Nonce = 10 11 .. 1F, PT = 20 21 .. (0..32 byte), AD = 30 31 .. (0..32 byte),
//   thứ tự: Count = ptlen*33 + adlen + 1
// -> chương trình tự sinh lại đầu vào theo đúng thứ tự, mã hoá, cộng dồn CT‖tag vào CRC-32,
//    rồi so với CRC-32 tính trên PC từ toàn bộ cột CT của file KAT: KAT_CRC32 = 0xA9EC2C35.
//
// Kết quả ghi vào 8 thanh ghi KQ, ô i ở địa chỉ 0x1000_0000 + 4*i:
//   ô 1   : CRC-32 tính được trên CV32E40P (phải = A9EC2C35)
//   ô 2..6: số chu kỳ MÃ HOÁ PT = 0, 64, 256, 1024, 1536 byte (AD = 0), đã trừ 4 chu kỳ chi phí đo
//   ô 7   : số chu kỳ GIẢI MÃ 1536 byte (AD = 0)
//   ô 0   : ghi CUỐI CÙNG: 0x600D600D = mọi kiểm tra đúng; 0xBAD0nnnn = nnnn kiểm tra sai (hex)
//           (mỗi vector: giải mã sai +1, không từ chối tag sai +1; CRC lệch +1; giải mã 1536 B sai +1;
//            mỗi độ dài đo hiệu năng có CT‖tag lệch đáp án LONG_CRC +1)
//
// Thông điệp dài (12/12): KAT chỉ có PT ≤ 32 byte, nên CT‖tag của 5 độ dài đo hiệu năng được so với
// CRC-32 tính trên PC (sw/tests/long_ref_pc.c). CRC tính SAU khi đọc mcycle -> không đổi số chu kỳ.

#include <stdint.h>
#include <stddef.h>

void ascon_aead128_encrypt(uint8_t *c, uint8_t tag[16],
                           const uint8_t *p, size_t plen,
                           const uint8_t *a, size_t alen,
                           const uint8_t n[16], const uint8_t k[16]);

int ascon_aead128_decrypt(uint8_t *p, const uint8_t *c, size_t clen,
                          const uint8_t tag[16],
                          const uint8_t *a, size_t alen,
                          const uint8_t n[16], const uint8_t k[16]);

#define RES(i) (((volatile uint32_t *)0x10000000)[i]) // ô i ở địa chỉ 0x1000_0000 + 4*i
#define KAT_CRC32 0xA9EC2C35u                         // CRC-32 của toàn bộ cột CT trong file KAT (tính trên PC)

static inline uint32_t read_mcycle(void)
{
    uint32_t c;
    __asm__ volatile("csrr %0, mcycle" : "=r"(c));
    return c;
}

// CRC-32 chuẩn (giống zlib/PNG): đa thức đảo 0xEDB88320, giá trị đầu 0xFFFFFFFF, cuối cùng đảo bit.
// Tính từng bit, không dùng bảng -> code nhỏ. Cộng dồn qua nhiều lần gọi = CRC của cả chuỗi nối lại.
static uint32_t crc32_update(uint32_t crc, const uint8_t *b, unsigned n)
{
    for (unsigned i = 0; i < n; i++)
    {
        crc ^= b[i];
        for (int k = 0; k < 8; k++)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return crc;
}

// So sánh n byte (không có memcmp vì -nostdlib)
static int same(const uint8_t *x, const uint8_t *y, unsigned n)
{
    for (unsigned i = 0; i < n; i++)
        if (x[i] != y[i])
            return 0;
    return 1;
}

static const uint16_t lens[5] = {0, 64, 256, 1024, 1536};

// CRC-32 của CT‖tag ứng với lens[t] (AD rỗng), in ra bởi sw/tests/long_ref_pc.c
static const uint32_t LONG_CRC[5] = {0x5CBA4F04u, 0xC9DF98A2u, 0x92D1CFFCu, 0x18A815DBu, 0x9A576FEAu};

static uint8_t key[16], nonce[16], ad[32], msg[1536], out[1536 + 16], back[1536];

int main(void)
{
    uint32_t fail = 0;

    for (int i = 0; i < 16; i++)
    {
        key[i] = i;
        nonce[i] = 0x10 + i;
    }
    for (int i = 0; i < 32; i++)
        ad[i] = 0x30 + i;
    for (int i = 0; i < 1536; i++)
        msg[i] = (uint8_t)(0x20 + i); // 32 byte đầu = PT của KAT

    // 1) Đủ 1089 KAT, đúng thứ tự trong file: ptlen 0..32 (vòng ngoài), adlen 0..32 (vòng trong)
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned pl = 0; pl <= 32; pl++)
    {
        for (unsigned al = 0; al <= 32; al++)
        {
            // (a) Mã hoá, cộng CT‖tag vào CRC
            ascon_aead128_encrypt(out, out + pl, msg, pl, ad, al, nonce, key);
            crc = crc32_update(crc, out, pl + 16);

            // (b) Giải mã CT vừa tạo: tag hợp lệ và ra đúng PT
            if (ascon_aead128_decrypt(back, out, pl, out + pl, ad, al, nonce, key) != 0 || !same(back, msg, pl))
                fail++;

            // (c) Lật 1 bit của tag -> phải trả -1
            out[pl] ^= 0x01;
            if (ascon_aead128_decrypt(back, out, pl, out + pl, ad, al, nonce, key) != -1)
                fail++;
        }
    }
    crc = ~crc;
    RES(1) = crc;
    if (crc != KAT_CRC32)
        fail++;

    // 2) Đo chu kỳ (mcycle tắt sau reset -> phải bật trước)
    __asm__ volatile("csrw mcountinhibit, zero");
    for (int t = 0; t < 5; t++)
    {
        uint32_t c0 = read_mcycle();
        ascon_aead128_encrypt(out, out + lens[t], msg, lens[t], 0, 0, nonce, key);
        uint32_t c1 = read_mcycle();
        RES(t + 2) = c1 - c0 - 4;
        if (~crc32_update(0xFFFFFFFFu, out, lens[t] + 16) != LONG_CRC[t])
            fail++;
    }

    // Giải mã 1536 byte (out đang chứa CT ‖ tag của lần mã hoá 1536 byte cuối cùng)
    {
        uint32_t c0 = read_mcycle();
        int r = ascon_aead128_decrypt(back, out, 1536, out + 1536, 0, 0, nonce, key);
        uint32_t c1 = read_mcycle();
        RES(7) = c1 - c0 - 4;
        if (r != 0 || !same(back, msg, 1536))
            fail++;
    }

    RES(0) = fail ? 0xBAD00000u + fail : 0x600D600Du;
    return 0;
}
