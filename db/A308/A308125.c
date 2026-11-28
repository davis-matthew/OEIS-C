/*
 * A308125  Numbers k that are a multiple of the DENEAT operator applied to k
 *          (A073053).
 * https://oeis.org/A308125
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = n-th k (increasing, from 0) with k == 0 (mod DENEAT(k));
 *            DENEAT(k) = decimal concatenation of the nonzero counts (#even
 *            digits, #odd digits, #digits) of k. Computed by incremental
 *            search with a cache
 * Range:     u8 n <= 5, u16 n <= 366, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A308125_deneat(uint64_t k)
{
    uint64_t e = 0, o = 0, t = 0;
    if (k == 0) { e = 1; t = 1; }
    else {
        uint64_t m = k;
        while (m > 0) {
            if (((m % 10) & 1) == 0) e++; else o++;
            t++; m /= 10;
        }
    }
    uint64_t c[3];
    c[0] = e; c[1] = o; c[2] = t;
    uint64_t r = 0;
    for (int i = 0; i < 3; i++) {
        if (c[i] == 0) continue;
        uint64_t mult = (c[i] < 10) ? 10 : 100;
        r = r * mult + c[i];
    }
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t next = 0;
    while (cnt <= (size_t)n) {
        uint64_t k = next++;
        uint64_t d = A308125_deneat(k);
        if (k % d == 0) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[cnt++] = k;
        }
    }
    return (seq_t)terms[n];
}
