/*
 * A065491  Exponents in expansion of constant A065479 as a product
 *          zeta(n)^(-a(n)).
 * https://oeis.org/A065491
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = c(n+1), where c(m) = (1/m) * Sum_{d|m} mu(m/d) * (2^d -
 *            L(d) + (-1)^d), L = Lucas numbers (L(0) = 2, L(1) = 1); 2^d/m is
 *            split into quotient and remainder so the sum stays exact
 * Range:     u8 n <= 10, u16 n <= 19, u32 n <= 36, u64 n <= 69, u128 n <= 134,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A065491_mu(idx_t x) {
    int r = 1;
    idx_t p;
    for (p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            x /= p;
            if (x % p == 0) return 0;
            r = -r;
        }
    }
    if (x > 1) r = -r;
    return r;
}

seq_t a(idx_t n) {
    idx_t m = n + 1;
    idx_t d;
    seq_t q, Aq = (seq_t)0, Bsum = (seq_t)0;
    seq_t Lprev = (seq_t)2, Lcur = (seq_t)1, Lt;
    uint64_t r;
    long long R = 0;

    /* 2^0 = q*m + r */
    if (m == 1) { q = (seq_t)1; r = 0; }
    else { q = (seq_t)0; r = 1; }

    for (d = 1; d <= m; d++) {
        /* advance to 2^d */
        r *= 2;
        q *= 2;
        if (r >= m) { r -= m; q += 1; }
        /* Lcur = L(d) */
        if (m % d == 0) {
            int mu = A065491_mu(m / d);
            if (mu != 0) {
                seq_t l = Lcur;
                if (d & 1) l += 1; else l -= 1;   /* L(d) - (-1)^d */
                if (mu > 0) { Aq += q; R += (long long)r; Bsum += l; }
                else { Aq -= q; R -= (long long)r; Bsum -= l; }
            }
        }
        Lt = Lprev + Lcur;
        Lprev = Lcur;
        Lcur = Lt;
    }
    {
        long long qr = R / (long long)m;
        if (qr >= 0) Aq += (seq_t)qr; else Aq -= (seq_t)(-qr);
    }
    return Aq - Bsum / (seq_t)m;
}
