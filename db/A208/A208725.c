/*
 * A208725  Number of 2n-bead necklaces labeled with numbers 1..6 not allowing
 *          reversal, with neighbors differing by exactly 1.
 * https://oeis.org/A208725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * Sum_{d | n} totient(n/d) * A198636(d), A198636(d)
 *            = 5*A198636(d-1) - 6*A198636(d-2) + A198636(d-3), A198636(0) =
 *            3, A198636(1) = 5, A198636(2) = 13. Each A198636(d) is kept as
 *            q*n + r (0 <= r < n), so no intermediate value exceeds a(n)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 21, u64 n <= 40, u128 n <= 79,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A208725_phi(uint64_t m)
{
    uint64_t r = m;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            r -= r / p;
        }
    }
    if (m > 1) r -= r / m;
    return r;
}

seq_t a(idx_t n)
{
    int64_t nn = (int64_t)n;
    /* A198636(i) = qX * n + rX for X = A (i), B (i+1), C (i+2), starting at i = 0 */
    seq_t qA = (seq_t)(3 / n), qB = (seq_t)(5 / n), qC = (seq_t)(13 / n);
    int64_t rA = (int64_t)(3 % n), rB = (int64_t)(5 % n), rC = (int64_t)(13 % n);

    seq_t qsum = 0;
    uint64_t rsum = 0;

    for (idx_t i = 1; i <= n; ++i) {
        int64_t t = 5 * rC - 6 * rB + rA;
        int64_t c = t / nn;
        if (t % nn < 0) c -= 1;
        int64_t rn = t - c * nn;

        seq_t qn = (seq_t)5 * qC + qA;
        if (c > 0) qn += (seq_t)(uint64_t)c;
        qn -= (seq_t)6 * qB;
        if (c < 0) qn -= (seq_t)(uint64_t)(-c);

        qA = qB; qB = qC; qC = qn;
        rA = rB; rB = rC; rC = rn;

        if (n % i == 0) {
            uint64_t ph = A208725_phi((uint64_t)(n / i));
            qsum += (seq_t)ph * qA;
            rsum += ph * (uint64_t)rA;
        }
    }
    return qsum + (seq_t)(rsum / (uint64_t)n);
}
