/*
 * A178063  Partial sums of A007464.
 * https://oeis.org/A178063
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{i=0..n} A007464(i); A007464(0) = 1, A007464(m+1) =
 *            Sum_{i=0..m} gcd(A007464(i), A007464(m-i))
 * Range:     u8 n <= 16, u16 n <= 137, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/gcd_u64.h"

seq_t a(idx_t n) {
    static uint64_t *c = NULL;   /* A007464 terms */
    static uint64_t *ps = NULL;  /* partial sums */
    static idx_t len = 0;
    static idx_t cap = 0;

    if (n >= cap) {
        idx_t nc = (n + 1) * 2;
        if (nc < 256) nc = 256;
        uint64_t *p = (uint64_t *)realloc(c, (size_t)nc * sizeof(uint64_t));
        if (!p) return (seq_t)0;
        c = p;
        uint64_t *q = (uint64_t *)realloc(ps, (size_t)nc * sizeof(uint64_t));
        if (!q) return (seq_t)0;
        ps = q;
        cap = nc;
    }
    if (len == 0) {
        c[0] = 1;
        ps[0] = 1;
        len = 1;
    }
    while (len <= n) {
        idx_t k = len;
        idx_t m = k - 1;
        uint64_t s = 0;
        idx_t i;
        for (i = 0; i < m - i; i++)
            s += gcd_u64(c[i], c[m - i]);
        s *= 2;
        if (i == m - i) s += c[i];
        c[k] = s;
        ps[k] = ps[k - 1] + s;
        len++;
    }
    return (seq_t)ps[n];
}
