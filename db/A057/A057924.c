/*
 * A057924  Sequence b(n) mentioned in A057923.
 * https://oeis.org/A057924
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   b(n) = a(n-1) OR a(n), where A057923: a(0)=0, a(1)=2, a(n) =
 *            ((a(n-2)|a(n-1))+1) & ~a(n-1)
 * Range:     u8 n <= 50, u16 n <= 1706, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t p = 0, c = 2;
    seq_t b = c | p;
    for (idx_t i = 2; i <= n; ++i) {
        seq_t t = (p | c) + 1;
        seq_t cand = t ^ (t & c);
        b = c | cand;
        p = c;
        c = cand;
    }
    return b;
}
