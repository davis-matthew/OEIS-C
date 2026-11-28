/*
 * A280504  a(n) = A280500(n,A280503(n)).
 * https://oeis.org/A280504
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A280500(n, A280503(n)) = n / g in GF(2)[X], where g =
 *            gcd_GF2[X](n, A056539(n))
 * Range:     u8 n <= 260, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A280504_deg(uint64_t p)
{
    return 63 - __builtin_clzll(p);
}

static uint64_t A280504_pmod(uint64_t a, uint64_t b)
{
    int db = A280504_deg(b);
    while (a != 0 && A280504_deg(a) >= db)
        a ^= b << (A280504_deg(a) - db);
    return a;
}

static uint64_t A280504_pgcd(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t r = A280504_pmod(a, b);
        a = b;
        b = r;
    }
    return a;
}

static uint64_t A280504_perm(uint64_t m)
{
    if (m == 0)
        return 0;
    int bitlen = 64 - __builtin_clzll(m);
    int runs = 1;
    int prev = (int)((m >> (bitlen - 1)) & 1);
    for (int i = bitlen - 2; i >= 0; --i) {
        int bit = (int)((m >> i) & 1);
        if (bit != prev) {
            ++runs;
            prev = bit;
        }
    }
    uint64_t rev = 0;
    for (int i = 0; i < bitlen; ++i)
        rev = (rev << 1) | ((m >> i) & 1);
    if ((runs & 1) == 0) {
        uint64_t mask = (bitlen == 64) ? ~(uint64_t)0 : (((uint64_t)1 << bitlen) - 1);
        rev ^= mask;
    }
    return rev;
}

/* polynomial quotient R / C over GF(2), assuming C divides R */
static uint64_t A280504_pdiv(uint64_t R, uint64_t C)
{
    uint64_t q = 0;
    int dc = A280504_deg(C);
    while (R != 0 && A280504_deg(R) >= dc) {
        int s = A280504_deg(R) - dc;
        R ^= C << s;
        q ^= (uint64_t)1 << s;
    }
    return q;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t g = A280504_pgcd(m, A280504_perm(m));
    return (seq_t)A280504_pdiv(m, g);
}
