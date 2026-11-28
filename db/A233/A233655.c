/*
 * A233655  Sum of parts power divisors of canonical representation of n
 *          (A233569).
 * https://oeis.org/A233655
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum over all 0<=r_i<=k_i of the value of (1)^r_1 (10)^r_2
 *            ... (10..0)^r_t, where k_i = number of blocks 10^(i-1) in the
 *            binary form of n (canonical form A233569); computed by DP over
 *            block types tracking (count, sum)
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n) {
    int kc[65];
    for (int i = 0; i < 65; ++i) kc[i] = 0;
    if (n == 0) return (seq_t)0;

    int msb = 0;
    for (idx_t t = n; t; t >>= 1) msb++;
    int i = msb - 1;
    while (i >= 0) {
        if ((n >> i) & 1) {
            int zeros = 0;
            int j = i - 1;
            while (j >= 0 && ((n >> j) & 1) == 0) { zeros++; j--; }
            kc[zeros + 1]++;
            i = j;
        } else {
            i--;
        }
    }

    seq_t cnt = 1, S = 0;
    for (int L = 1; L <= 64; ++L) {
        int k = kc[L];
        if (k == 0) continue;
        seq_t f = 1;
        for (int q = 0; q < L; ++q) f = f * 2;
        seq_t B = 1;
        for (int q = 0; q < L - 1; ++q) B = B * 2;
        seq_t newS = 0, newC = 0, pw = 1, rep = 0;
        for (int r = 0; r <= k; ++r) {
            newS += S * pw + cnt * rep;
            newC += cnt;
            pw = pw * f;
            rep = rep * f + B;
        }
        S = newS;
        cnt = newC;
    }
    return S;
}
