/*
 * A060170  Number of orbits of length n under the map whose periodic points
 *          are counted by A005809.
 * https://oeis.org/A060170
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (1/n)* Sum_{d|n} A008683(n/d)*A005809(d), with A005809(d)
 *            = binomial(3d,d). * Each binomial(3d,d) is built from its prime
 *            factorization (Legendre), kept * as a quotient and remainder by
 *            n, so no intermediate value is larger than about a(n)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static int A060170_mu(idx_t n) {
    if (n == 1) return 1;
    idx_t tmp = n;
    int cnt = 0;
    for (idx_t p = 2; p <= tmp / p; ++p) {
        if (tmp % p == 0) {
            ++cnt;
            tmp /= p;
            if (tmp % p == 0) return 0;
        }
    }
    if (tmp > 1) ++cnt;
    return (cnt & 1) ? -1 : 1;
}

/* binomial(3d,d) = Q*n + R with 0 <= R < n; Q is returned, R stored in *rem */
static seq_t A060170_binom3_divmod(idx_t d, idx_t n, const unsigned char *comp,
                                   idx_t *rem) {
    seq_t Q = (seq_t)(1 / n);
    idx_t R = 1 % n;
    idx_t top = 3 * d;
    for (idx_t p = 2; p <= top; p++) {
        if (comp[p]) continue;
        idx_t e = 0;
        idx_t pk = p;
        for (;;) {
            e += top / pk - d / pk - (2 * d) / pk;
            if (pk > top / p) break;
            pk *= p;
        }
        if (e == 0) continue;
        idx_t f = 1;
        for (idx_t i = 0; i < e; i++) f *= p; /* p^e <= 3d */
        idx_t t = R * f;
        Q = Q * (seq_t)f + (seq_t)(t / n);
        R = t % n;
    }
    *rem = R;
    return Q;
}

seq_t a(idx_t n) {
    idx_t lim = 3 * n;
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    for (idx_t i = 2; i <= lim / i; i++)
        if (!comp[i])
            for (idx_t j = i * i; j <= lim; j += i) comp[j] = 1;

    seq_t pos = 0, neg = 0;
    long long rsum = 0;
    for (idx_t d = 1; d <= n; d++) {
        if (n % d != 0) continue;
        int m = A060170_mu(n / d);
        if (m == 0) continue;
        idx_t r;
        seq_t q = A060170_binom3_divmod(d, n, comp, &r);
        if (m > 0) { pos += q; rsum += (long long)r; }
        else       { neg += q; rsum -= (long long)r; }
    }
    free(comp);

    long long k = rsum / (long long)n; /* exact: rsum is divisible by n */
    if (k >= 0) pos += (seq_t)(unsigned long long)k;
    else        neg += (seq_t)(unsigned long long)(-k);
    return pos - neg;
}
