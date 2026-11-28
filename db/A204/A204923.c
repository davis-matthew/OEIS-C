/*
 * A204923  Least k such that n divides A204922(k), the k-th difference of two
 *          distinct Fibonacci numbers.
 * https://oeis.org/A204923
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that n | A204922(k), where A204922(k) =
 *            F(r+2) - F(c+1) with k = r(r-1)/2 + c, 1 <= c <= r; found by
 *            search over rows, tracking Fibonacci residues mod n
 * Range:     u8 n <= 58, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t m = (uint64_t)n;
    uint64_t *first = (uint64_t *)calloc((size_t)m, sizeof(uint64_t));
    if (!first) abort();
    uint64_t fa = 1 % m;        /* F(r+1) mod m, r = 1: F(2) */
    uint64_t fb = 2 % m;        /* F(r+2) mod m: F(3) */
    uint64_t r = 1;
    seq_t result = 0;
    for (;;) {
        if (first[fa] == 0) first[fa] = r;   /* column c = r has F(c+1) = F(r+1) */
        if (first[fb] != 0) {
            result = (seq_t)r * (seq_t)(r - 1) / 2 + (seq_t)first[fb];
            break;
        }
        uint64_t fc = fa + fb;
        if (fc >= m) fc -= m;
        fa = fb;
        fb = fc;
        ++r;
    }
    free(first);
    return result;
}
