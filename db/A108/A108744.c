/*
 * A108744  Decimal expansion of B = Sum_{k>0} 1/A007559(k).
 * https://oeis.org/A108744
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th digit of B = Sum_{k>=1} 1/A007559(k) = 1 + 1/4 +
 *            1/(4*7) + ...; computed by fixed-point big-number summation of
 *            t(1)=1, t(m+1)=t(m)/(3m+1)
 * Range:     u8 n <= 20000, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A108744_dig = 0;
static idx_t A108744_have = 0;

static void A108744_compute(idx_t nd) {
    size_t L = (size_t)((nd + 30) / 9 + 3);
    uint32_t *s = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    const uint64_t B = 1000000000ULL;
    t[0] = 1;
    size_t first = 0;
    uint64_t m = 1;
    while (first < L) {
        /* s += t */
        uint32_t carry = 0;
        for (size_t i = L; i-- > first;) {
            uint64_t v = (uint64_t)s[i] + t[i] + carry;
            if (v >= B) { v -= B; carry = 1; } else carry = 0;
            s[i] = (uint32_t)v;
        }
        size_t j = first;
        while (j > 0 && carry) {
            j--;
            uint64_t v = (uint64_t)s[j] + carry;
            if (v >= B) { v -= B; carry = 1; } else carry = 0;
            s[j] = (uint32_t)v;
        }
        /* t /= (3m+1) */
        uint64_t d = 3 * m + 1;
        uint64_t rem = 0;
        for (size_t i = first; i < L; i++) {
            uint64_t cur = rem * B + t[i];
            t[i] = (uint32_t)(cur / d);
            rem = cur % d;
        }
        while (first < L && t[first] == 0) first++;
        m++;
    }
    unsigned char *dg = (unsigned char *)malloc((size_t)nd + 1);
    dg[0] = 0;
    dg[1 > nd ? 0 : 1] = (unsigned char)(s[0] % 10);
    for (idx_t k = 2; k <= nd; k++) {
        idx_t jj = k - 1; /* decimal position */
        size_t limb = (size_t)(1 + (jj - 1) / 9);
        int r = (int)((jj - 1) % 9);
        uint32_t p = 1;
        for (int e = 0; e < 8 - r; e++) p *= 10;
        dg[k] = (unsigned char)((s[limb] / p) % 10);
    }
    free(s);
    free(t);
    if (A108744_dig) free(A108744_dig);
    A108744_dig = dg;
    A108744_have = nd;
}

seq_t a(idx_t n) {
    if (n > A108744_have) {
        idx_t nd = n < 64 ? 64 : n;
        if (nd < 2 * A108744_have) nd = 2 * A108744_have;
        A108744_compute(nd);
    }
    return (seq_t)A108744_dig[n];
}
