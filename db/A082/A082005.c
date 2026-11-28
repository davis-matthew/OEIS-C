/*
 * A082005  Sum of n-th antidiagonal of array in A082002.
 * https://oeis.org/A082005
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i+j=n+1} T(i,j) where T is the array of A082002
 *            (built by a greedy search, antidiagonals alternating direction)
 * Range:     u8 n <= 6, u16 n <= 39, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t A082005_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t diag = (size_t)n;
    size_t w = diag + 2;
    uint64_t *table = (uint64_t *)calloc(w * w, sizeof(uint64_t));
    size_t cap = 1024;
    uint8_t *used = (uint8_t *)calloc(cap, 1);
    if (!table || !used) { free(table); free(used); return (seq_t)0; }
    table[1 * w + 1] = 1;
    used[1] = 1;
    seq_t sum = 0;

    for (size_t d = 2; d <= diag; ++d) {
        sum = 0;
        for (size_t t = 1; t <= d; ++t) {
            size_t i = (d % 2 == 0) ? t : d - t + 1;
            size_t j = d - i + 1;
            uint64_t cand = 2;
            for (;;) {
                if (cand >= cap) {
                    size_t nc = cap;
                    while (cand >= nc) nc <<= 1;
                    uint8_t *tmp = (uint8_t *)realloc(used, nc);
                    if (!tmp) { free(table); free(used); return (seq_t)0; }
                    memset(tmp + cap, 0, nc - cap);
                    used = tmp;
                    cap = nc;
                }
                if (used[cand]) { ++cand; continue; }
                bool ok = true;
                for (size_t k = 1; k < j && ok; ++k) {
                    uint64_t v = table[i * w + k];
                    if (v > 1 && A082005_gcd(cand, v) == 1) ok = false;
                }
                for (size_t r = 1; r < i && ok; ++r) {
                    uint64_t v = table[r * w + j];
                    if (v > 1 && A082005_gcd(cand, v) == 1) ok = false;
                }
                if (ok) break;
                ++cand;
            }
            table[i * w + j] = cand;
            used[cand] = 1;
            sum += (seq_t)cand;
        }
    }
    free(table);
    free(used);
    return sum;
}
