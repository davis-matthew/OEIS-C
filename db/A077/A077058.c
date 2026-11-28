/*
 * A077058  Minimal positive solution a(n) of Diophantine equation b(n)^2 -
 *          b(n)*a(n) - G(n)*a(n)^2 = +1 or -1 with G(n) := A078358(n). The
 *          companion sequence is b(n)=A077057(n).
 * https://oeis.org/A077058
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = minimal positive a with b^2 - b*a - G*a^2 = +-1, G =
 *            A078358(n) = n + ceil(sqrt(n)) - 1; computed by a search over
 *            the continued fraction convergents of (1+sqrt(D))/2, D = 4*G+1
 *            (first step with Q == 2)
 * Range:     u8 n <= 19, u16 n <= 41, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A077058_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x) hi <<= 1;
    while (lo + 1 < hi) {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t nn = (seq_t)n;
    seq_t f = A077058_isqrt(nn);
    seq_t c = (f * f == nn) ? f : f + 1;
    seq_t G = nn + c - 1;
    seq_t D = 4 * G + 1;
    seq_t s = A077058_isqrt(D);
    seq_t P = 1, Q = 2;
    seq_t qm2 = 1, qm1 = 0;
    while (1) {
        seq_t ak = (P + s) / Q;
        seq_t q = ak * qm1 + qm2;
        seq_t P2 = ak * Q - P;
        seq_t Q2 = (D - P2 * P2) / Q;
        if (Q2 == 2) return q;
        qm2 = qm1; qm1 = q;
        P = P2; Q = Q2;
    }
}
