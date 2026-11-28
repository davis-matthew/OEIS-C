/*
 * A077428  Minimal (positive) solution a(n) of Pell equation a(n)^2 -
 *          D(n)*b(n)^2 = +4 with D(n)= A077425(n). The companion sequence is
 *          b(n)=A078355(n).
 * https://oeis.org/A077428
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = minimal positive a with a^2 - D*b^2 = 4, D = A077425(n);
 *            found by search over convergents of the continued fraction of
 *            (1+sqrt(D))/2, with a = 2*p - q for convergent p/q
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 41, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A077428_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x) hi <<= 1;
    while (lo + 1 < hi) {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

static seq_t A077428_D(idx_t n)
{
    idx_t count = 0;
    seq_t cand = 1;
    while (1) {
        cand += 4;
        seq_t r = A077428_isqrt(cand);
        if (r * r != cand) {
            ++count;
            if (count == (idx_t)n) return cand;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t D = A077428_D(n);
    seq_t s = A077428_isqrt(D);
    seq_t P = 1, Q = 2;
    seq_t qprev = 0, qcur = 0;
    seq_t pprev = 0, pcur = 0;
    bool first = true;
    idx_t idx = 0;
    while (1) {
        seq_t ak = (P + s) / Q;
        if (first) {
            qprev = 0; qcur = 1;
            pprev = 1; pcur = ak;
            first = false;
        } else {
            seq_t qn = ak * qcur + qprev;
            seq_t pn = ak * pcur + pprev;
            qprev = qcur; qcur = qn;
            pprev = pcur; pcur = pn;
        }
        seq_t Pn = ak * Q - P;
        seq_t Qn = (D - Pn * Pn) / Q;
        if (Qn == 2 && (idx & 1)) return 2 * pcur - qcur;
        P = Pn; Q = Qn;
        ++idx;
    }
}
