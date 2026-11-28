/*
 * A192362  a(n) = smallest m such that A131644(m) = n, or -1 if n does not
 *          appear in A131644.
 * https://oeis.org/A192362
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A131644(m) = n, where A131644(k) =
 *            2^A131644(k-1) mod k, A131644(1) = 0; computed by incremental
 *            search (-1 if not found within the search limit)
 * Range:     u8 n <= 5, u16 n <= 26, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: full, pass, 87 terms through n = 86 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A192362_TAB 100000u
#define A192362_LIMIT 60000000ULL

static uint64_t A192362_pm(uint64_t e, uint64_t mod)
{
    uint64_t r = 1 % mod, b = 2 % mod;
    while (e) {
        if (e & 1u) r = (r * b) % mod;
        b = (b * b) % mod;
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t first[A192362_TAB];
    static uint64_t m = 1, v = 0;
    static int init = 0;
    if (!init) {
        init = 1;
        first[0] = 1;
    }
    if (n >= A192362_TAB) return (seq_t)0 - (seq_t)1;
    while (first[n] == 0 && m < A192362_LIMIT) {
        m++;
        v = A192362_pm(v, m);
        if (v < A192362_TAB && first[v] == 0) first[v] = m;
    }
    if (first[n] == 0) return (seq_t)0 - (seq_t)1;
    return (seq_t)first[n];
}
