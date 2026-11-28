/*
 * A182219  Where A024573 becomes a record.
 * https://oeis.org/A182219
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th index where frac(m*e) sets a new minimum (so A024573
 *            sets a record); computed from the continued fraction of e =
 *            [2;1,2,1,1,4,1,1,6,...] via convergent/semiconvergent
 *            denominators q(k-2)+j*q(k-1), j=1..a_k, for even k
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    seq_t qm2 = 1, qm1 = 1;   /* q_0, q_1 */
    idx_t cnt = 1;
    for (unsigned long long k = 2;; k++) {
        unsigned long long ak;
        if (k % 3 == 2) ak = 2 * ((k + 1) / 3);
        else ak = 1;
        if ((k & 1) == 0) {
            idx_t need = n - cnt;
            if (need <= (idx_t)ak)
                return qm2 + (seq_t)need * qm1;
            cnt += (idx_t)ak;
        }
        seq_t qk = (seq_t)ak * qm1 + qm2;
        qm2 = qm1;
        qm1 = qk;
    }
}
