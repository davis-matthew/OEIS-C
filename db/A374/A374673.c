/*
 * A374673  a(n) is the start of the least run of exactly n consecutive
 *          positive numbers with an equal value of A177329, or -1 if no such
 *          run exists.
 * https://oeis.org/A374673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(n) = least k>=2 starting a maximal run of exactly n equal
 *            consecutive values A177329(k..k+n-1), A177329(m)=Sum_{p<=m
 *            prime} popcount(v_p(m!)); computed by incremental scan with an
 *            smallest-prime-factor sieve, or -1 if not found within the
 *            search cap
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int a374673_pc(uint32_t x)
{
    int c = 0;
    while (x) { x &= x - 1; ++c; }
    return c;
}

/* Returns start, or 0 if not found up to limit */
static uint64_t a374673_scan(uint64_t n, uint32_t limit)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)limit + 1, sizeof(uint32_t));
    uint32_t *e = (uint32_t *)calloc((size_t)limit + 1, sizeof(uint32_t));
    if (!spf || !e) { free(spf); free(e); return 0; }
    for (uint64_t i = 2; i <= limit; ++i) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            for (uint64_t j = i * i; j <= limit; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    long long cur = 0, prev = -1;
    uint64_t start = 2, len = 0, res = 0;
    for (uint32_t k = 2; k <= limit; ++k) {
        uint32_t m = k;
        while (m > 1) {
            uint32_t p = spf[m];
            uint32_t ex = 0;
            while (m % p == 0) { m /= p; ++ex; }
            uint32_t old = e[p];
            e[p] = old + ex;
            cur += a374673_pc(e[p]) - a374673_pc(old);
        }
        if (k == 2) {
            prev = cur; start = 2; len = 1;
        } else if (cur == prev) {
            ++len;
        } else {
            if (len == n) { res = start; break; }
            prev = cur; start = k; len = 1;
        }
    }
    free(spf);
    free(e);
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0 - 1;
    uint32_t limit = 1u << 21;
    const uint32_t cap = 1u << 25;
    for (;;) {
        uint64_t r = a374673_scan((uint64_t)n, limit);
        if (r) return (seq_t)r;
        if (limit >= cap) break;
        limit <<= 1;
    }
    return (seq_t)0 - 1;
}
