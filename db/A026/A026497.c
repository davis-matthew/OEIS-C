/*
 * A026497  a(n) = length of n-th run of identical symbols in A026492.
 * https://oeis.org/A026497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of n-th run of equal terms in A026492, where
 *            A026492(k) = 1 + t(3k), t = Thue-Morse; computed by scanning k
 *            upward and counting runs
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A026492_t3(uint64_t k)
{
    unsigned __int128 x = (unsigned __int128)k * 3;
    int p = 0;
    while (x) {
        p ^= 1;
        x &= x - 1;
    }
    return p;
}

seq_t a(idx_t n)
{
    uint64_t i = 0;
    int cur = A026492_t3(0);
    uint64_t len = 0;
    idx_t r;
    for (r = 1; r <= n; r++) {
        len = 0;
        while (A026492_t3(i) == cur) {
            len++;
            i++;
        }
        cur ^= 1;
    }
    return (seq_t)len;
}
