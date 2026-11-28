/*
 * A155016  Integer part of square root of A010801.
 * https://oeis.org/A155016
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(sqrt(n^13)); computed exactly with a small internal
 *            bignum (16-bit limbs) and bitwise integer square root
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 30, u64 n <= 920, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A155016_L 64

static void A155016_mul(const uint32_t *a, const uint32_t *b, uint32_t *r)
{
    uint64_t acc[A155016_L];
    int i, j;
    for (i = 0; i < A155016_L; ++i) acc[i] = 0;
    for (i = 0; i < A155016_L; ++i) {
        if (a[i] == 0) continue;
        for (j = 0; i + j < A155016_L; ++j)
            acc[i + j] += (uint64_t)a[i] * b[j];
        /* normalize periodically to avoid overflow */
        {
            uint64_t c = 0;
            int k;
            for (k = i; k < A155016_L; ++k) {
                uint64_t v = acc[k] + c;
                acc[k] = v & 0xFFFF;
                c = v >> 16;
            }
        }
    }
    for (i = 0; i < A155016_L; ++i) r[i] = (uint32_t)(acc[i] & 0xFFFF);
}

static int A155016_cmp(const uint32_t *a, const uint32_t *b)
{
    int i;
    for (i = A155016_L - 1; i >= 0; --i) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint32_t nl[A155016_L], P[A155016_L], T[A155016_L], x[A155016_L], sq[A155016_L];
    int i, bl = 0, bit, top;
    uint64_t m = (uint64_t)n;
    seq_t res = 0;

    for (i = 0; i < A155016_L; ++i) { nl[i] = 0; P[i] = 0; x[i] = 0; }
    for (i = 0; i < 4; ++i) nl[i] = (uint32_t)((m >> (16 * i)) & 0xFFFF);
    P[0] = 1;
    for (i = 0; i < 13; ++i) {
        A155016_mul(P, nl, T);
        {
            int k;
            for (k = 0; k < A155016_L; ++k) P[k] = T[k];
        }
    }
    {
        uint64_t t = m;
        while (t) { bl++; t >>= 1; }
    }
    if (bl == 0) return 0;
    top = 7 * bl;
    for (bit = top; bit >= 0; --bit) {
        x[bit / 16] |= (uint32_t)1 << (bit % 16);
        A155016_mul(x, x, sq);
        if (A155016_cmp(sq, P) > 0)
            x[bit / 16] &= ~((uint32_t)1 << (bit % 16));
    }
    for (i = 31; i >= 0; --i) {
        res = (res << 8) << 8;
        res = res | (seq_t)x[i];
    }
    return res;
}
