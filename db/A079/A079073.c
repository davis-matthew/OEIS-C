/*
 * A079073  Sum of numbers < n having in binary representation the same number
 *          of 1's as n.
 * https://oeis.org/A079073
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = Sum_{m<n, popcount(m)=popcount(n)} m, summed in closed form
 *            over the set bits of n
 * Range:     u8 n <= 37, u16 n <= 683, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* For each set bit i of n (prefix H = n with bits <= i cleared, c = ones of n
   above bit i), the m < n agreeing with n above bit i and having 0 at bit i
   carry r = k - c ones (k = popcount n) in bits 0..i-1: there are C(i, r) of
   them, summing to C(i, r)*H + C(i-1, r-1)*(2^i - 1).  Only products are
   used, so fixed widths are exact mod 2^w. */
seq_t a(idx_t n)
{
    static uint64_t C[65][65];
    static int ready = 0;
    if (!ready) {
        for (int i = 0; i <= 64; i++) {
            C[i][0] = 1;
            for (int j = 1; j <= i; j++) C[i][j] = C[i - 1][j - 1] + (j < i ? C[i - 1][j] : 0);
        }
        ready = 1;
    }
    uint64_t m = (uint64_t)n;
    int k = __builtin_popcountll(m), c = 0;
    seq_t s = 0;
    for (int i = 63; i >= 0; i--) {
        if (!((m >> i) & 1)) continue;
        int r = k - c;
        if (r >= 0 && r <= i) {
            seq_t H = (seq_t)(i == 63 ? 0 : (m >> (i + 1)) << (i + 1));
            s += (seq_t)C[i][r] * H;
            if (r >= 1) s += (seq_t)C[i - 1][r - 1] * (((seq_t)1 << i) - (seq_t)1);
        }
        c++;
    }
    return s;
}
