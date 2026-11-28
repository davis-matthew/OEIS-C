/*
 * A173522  Zero together with the partial sums of A105321.
 * https://oeis.org/A173522
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; a(n) = S(n) + S(n-1) for n >= 1, where S(m) =
 *            Sum_{k=0..m-1} 2^popcount(k) (partial sums of A105321(k) =
 *            2^popcount(k) + 2^popcount(k-1), A105321(0) = 1)
 * Range:     u8 n <= 24, u16 n <= 768, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A173522_S(idx_t m)
{
    seq_t p3[64];
    p3[0] = (seq_t)1;
    for (int i = 1; i < 64; i++) p3[i] = p3[i - 1] * (seq_t)3;
    seq_t res = (seq_t)0;
    seq_t p2 = (seq_t)1;
    for (int i = 63; i >= 0; i--) {
        if ((m >> i) & 1) {
            res += p2 * p3[i];
            p2 *= (seq_t)2;
        }
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    return A173522_S(n) + A173522_S(n - 1);
}
