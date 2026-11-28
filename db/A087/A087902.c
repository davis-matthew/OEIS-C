/*
 * A087902  Least m such that A080256(m)=n and has a maximum number A000792(n)
 *          of divisors.
 * https://oeis.org/A087902
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with Omega(m)+omega(m)=n and d(m)=A000792(n). The
 *            maximal divisor count forces exponents+1 to be 3s (plus one 2 if
 *            n%3==2, or either one 4 or two 2s if n%3==1); the code builds
 *            the minimal m by giving the largest exponents to the smallest
 *            primes, and takes the smaller of the two op...
 * Range:     u8 n <= 8, u16 n <= 12, u32 n <= 19, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A087902_nextp(uint64_t p)
{
    uint64_t c = p + 1, d;
    if (c <= 2) return 2;
    if ((c & 1) == 0) c++;
    for (;; c += 2) {
        int ok = 1;
        for (d = 3; d <= c / d; d += 2)
            if (c % d == 0) { ok = 0; break; }
        if (ok) return c;
    }
}

seq_t a(idx_t n)
{
    idx_t r = n % 3;
    idx_t k, i;
    uint64_t p = 0;
    seq_t m = 1;
    if (r == 0) {
        k = n / 3;
        for (i = 0; i < k; i++) {
            p = A087902_nextp(p);
            m *= (seq_t)p * (seq_t)p;
        }
        return m;
    }
    if (r == 2) {
        k = (n - 2) / 3;
        for (i = 0; i < k; i++) {
            p = A087902_nextp(p);
            m *= (seq_t)p * (seq_t)p;
        }
        p = A087902_nextp(p);
        m *= (seq_t)p;
        return m;
    }
    /* r == 1, n >= 4 */
    k = (n - 1) / 3;
    {
        seq_t A = 1, B = 1;
        uint64_t q = 0;
        /* option A: p0^3 * product of p_i^2 for i=1..k-1 */
        for (i = 0; i < k; i++) {
            q = A087902_nextp(q);
            if (i == 0) A *= (seq_t)q * (seq_t)q * (seq_t)q;
            else A *= (seq_t)q * (seq_t)q;
        }
        /* option B: p_i^2 for i<k-1, then p_{k-1} * p_k */
        q = 0;
        for (i = 0; i + 1 < k; i++) {
            q = A087902_nextp(q);
            B *= (seq_t)q * (seq_t)q;
        }
        q = A087902_nextp(q);
        B *= (seq_t)q;
        q = A087902_nextp(q);
        B *= (seq_t)q;
        return (B < A) ? B : A;
    }
}
