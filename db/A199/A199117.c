/*
 * A199117  Integer values of A048153(n)/n in the order they appear in
 *          A048153.
 * https://oeis.org/A199117
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A048153(m)/m, where m runs over A007310 (numbers 1 or 5
 *            mod 6) for which m divides A048153(m); A048153(m) = Sum_{k=1..m}
 *            (k^2 mod m). Computed by scanning m and caching the results
 * Range:     u8 n <= 173, u16 n <= 1001, u32 n <= 1001, u64 n <= 1001,
 *            u128 n <= 1001, big any n
 * Validated: full, pass, 1001 terms through n = 1001 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *c199117_vals = 0;
static uint64_t c199117_cnt = 0;
static uint64_t c199117_cap = 0;
static uint64_t c199117_j = 1; /* next index into A007310 to test */

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (c199117_cnt < (uint64_t)n) {
        uint64_t j = c199117_j++;
        uint64_t m = 3 * j - 1 - (j & 1);
        uint64_t sum = 0, sq = 0;
        for (uint64_t k = 1; k < m; ++k) {
            sq += 2 * k - 1;
            if (sq >= m) sq %= m;
            sum += sq;
        }
        if (sum % m == 0) {
            if (c199117_cnt == c199117_cap) {
                c199117_cap = c199117_cap ? c199117_cap * 2 : 1024;
                c199117_vals = (uint64_t *)realloc(c199117_vals, c199117_cap * sizeof(uint64_t));
            }
            c199117_vals[c199117_cnt++] = sum / m;
        }
    }
    return (seq_t)c199117_vals[n - 1];
}
