/*
 * A078361  Minimal positive solution a(n) of Pell equation a(n)^2 -
 *          D(n)*b(n)^2 = +4 or -4 with D(n)=A077425(n). The companion
 *          sequence is b(n)=A077058(n).
 * https://oeis.org/A078361
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*p - q, where p/q is the first convergent of
 *            (1+sqrt(D))/2 whose complete quotient has denominator 2 (the
 *            minimal solution of a^2 - D*b^2 = -4, else +4, with b = q), and
 *            D = A077425(n); computed by a continued-fraction search
 * Range:     u8 n <= 10, u16 n <= 37, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A078361_D(idx_t n)
{
    idx_t count = 0;
    seq_t cand = 1;
    seq_t s = 1;
    while (1) {
        cand += 4;
        while ((s + 1) * (s + 1) <= cand) ++s;
        if (s * s != cand) {
            ++count;
            if (count == n) return cand;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t D = A078361_D(n);
    seq_t s = 1;
    while ((s + 1) * (s + 1) <= D) ++s;
    seq_t P = 1, Q = 2;
    seq_t pm2 = 0, pm1 = 1, qm2 = 1, qm1 = 0;
    while (1) {
        seq_t ak = (P + s) / Q;
        seq_t p = ak * pm1 + pm2;
        seq_t q = ak * qm1 + qm2;
        seq_t Pn = ak * Q - P;
        seq_t Qn = (D - Pn * Pn) / Q;
        if (Qn == 2) {
            return 2 * p - q;
        }
        pm2 = pm1; pm1 = p;
        qm2 = qm1; qm1 = q;
        P = Pn; Q = Qn;
    }
}
