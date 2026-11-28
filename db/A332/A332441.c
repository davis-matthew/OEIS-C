/*
 * A332441  The lengths of the primitive periods of the partial sums of the
 *          periodic unsigned Schick sequences with initial value 1, for N =
 *          2*n + 1, for n >= 1, taken modulo 2*N.
 * https://oeis.org/A332441
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = pes*2N/gcd(S, 2N), with N = 2n+1. Here pes is the least k
 *            > 0 with q_k = 1, where q_0 = 1 and q_k = |N - 2*q_{k-1}| (this
 *            is A003558((N-1)/2)). S is the sum of q_0..q_{pes-1} mod 2N.
 *            Computed by direct simulation
 * Range:     u8 n <= 8, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A332441_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    seq_t N = 2 * (seq_t)n + 1;
    seq_t M = 2 * N;
    seq_t q = 1;
    seq_t sum = 0;
    seq_t pes = 0;
    for (;;) {
        sum += q;
        if (sum >= M) sum -= M;
        pes++;
        seq_t d = 2 * q;
        seq_t qn = (d > N) ? (d - N) : (N - d);
        if (qn == 1) break;
        q = qn;
    }
    seq_t g = A332441_gcd(sum, M);
    return pes * (M / g);
}
