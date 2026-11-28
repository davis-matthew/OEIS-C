/*
 * A214792  Union of A214790 and A214791.
 * https://oeis.org/A214792
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m such that m is in A214790 or A214791, i.e.
 *            the least k>=1 with F(k) == -8 (mod m) is k=m-7 or k=m+7;
 *            computed by search
 * Range:     u8 n <= 24, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A214792_fibmod(uint64_t k, uint64_t m)
{
    uint64_t a = 0, b = 1 % m;
    int i;
    for (i = 63; i >= 0; --i) {
        uint64_t t = (uint64_t)(((unsigned __int128)2 * b + m - a) % m);
        uint64_t c = (uint64_t)((unsigned __int128)a * t % m);
        uint64_t d = (uint64_t)(((unsigned __int128)a * a + (unsigned __int128)b * b) % m);
        if ((k >> i) & 1) {
            a = d;
            b = (c + d) % m;
        } else {
            a = c;
            b = d;
        }
    }
    return a;
}

/* true if k is the least index >= 1 with F(k)+8 == 0 mod m */
static int A214792_least(uint64_t k, uint64_t m)
{
    uint64_t p, c, r, j;
    if (k < 1) return 0;
    if ((A214792_fibmod(k, m) + 8) % m != 0) return 0;
    p = 0; c = 1 % m;
    for (j = 1; j < k; ++j) {
        if ((c + 8) % m == 0) return 0;
        r = p + c;
        if (r >= m) r -= m;
        p = c;
        c = r;
    }
    return 1;
}

static int A214792_ok(uint64_t m)
{
    if (m < 2) return 0;
    if (m >= 8 && A214792_least(m - 7, m)) return 1;
    if (A214792_least(m + 7, m)) return 1;
    return 0;
}

seq_t a(idx_t n)
{
    static uint64_t *cache = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t next = 2;
    while (cnt < (size_t)n) {
        if (A214792_ok(next)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 256;
                cache = (uint64_t *)realloc(cache, cap * sizeof(uint64_t));
            }
            cache[cnt++] = next;
        }
        ++next;
    }
    return (seq_t)cache[n - 1];
}
