/*
 * A324187  a(n) = A106315(A163511(n)).
 * https://oeis.org/A324187
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A106315(A163511(n)) = (A163511(n)*d(A163511(n))) mod
 *            sigma(A163511(n)); a(0)=0. A163511(n) = p(r) * Product_{i=1..r}
 *            p(i)^(q_i - q_{i-1} - 1), where q_1<...<q_r are the 1-based
 *            positions of the set bits of n (q_0 = 0), r = popcount(n)
 * Range:     u8 n <= 32, u16 n <= 258, u32 n <= 4110, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned long pr[64];
    int cnt = 0;
    for (unsigned long c = 2; cnt < 64; c++) {
        int ok = 1;
        for (int j = 0; j < cnt && pr[j] * pr[j] <= c; j++)
            if (c % pr[j] == 0) { ok = 0; break; }
        if (ok) pr[cnt++] = c;
    }

    seq_t m = 1, tau = 1, sigma = 1;
    idx_t tmp = n;
    unsigned prev = 0, bitpos = 1;
    int i = 0;
    while (tmp) {
        if (tmp & 1) {
            unsigned e = bitpos - prev - 1;
            prev = bitpos;
            if ((tmp >> 1) == 0) e += 1;
            seq_t p = (seq_t)pr[i];
            seq_t term = 1, sum = 1;
            for (unsigned j = 0; j < e; j++) {
                term *= p;
                sum += term;
            }
            m *= term;
            tau *= (seq_t)(e + 1);
            sigma *= sum;
            i++;
        }
        bitpos++;
        tmp >>= 1;
    }
    return (m * tau) % sigma;
}
