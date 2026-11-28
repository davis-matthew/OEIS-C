/*
 * A166345  Triangle T(n, k) = coefficients of ( t(n, x) ) where t(n, x) =
 *          (1-x)^(n+1)*p(n, x)/x, p(n, x) = x*D( p(n-1, x) ), with p(1, x) =
 *          x/(1-x)^2, p(2, x) = x*(1+x)/(1-x)^3, and p(3, x) =
 *          x*(1+2*x+x^2)/(1-x)^4, read by rows.
 * https://oeis.org/A166345
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [x^(k-1)] (1-x)^(n+1) * p(n,x)/x, where p(n,x) =
 *            Sum_{m>=1} c(n,m) x^m, c(1,m) = m, c(2,m) = m^2, c(n,m) =
 *            m^(n-3)*A005900(m) for n >= 3 (A005900(m) = m*(2*m^2+1)/3); read
 *            by rows, a(1) = T(1,1)
 * Range:     u8 n <= 23, u16 n <= 40, u32 n <= 96, u64 n <= 239,
 *            u128 n <= 609, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A166345_binom(idx_t m, idx_t i) {
    seq_t r = 1;
    for (idx_t t = 1; t <= i; t++) {
        r = r * (seq_t)(m - i + t) / (seq_t)t;
    }
    return r;
}

static seq_t A166345_c(idx_t n, idx_t m) {
    seq_t mm = (seq_t)m;
    if (n == 1) return mm;
    if (n == 2) return mm * mm;
    seq_t oct = mm * (2 * mm * mm + 1) / 3;
    seq_t r = oct;
    for (idx_t i = 0; i + 3 < n; i++) r = r * mm;
    return r;
}

seq_t a(idx_t N) {
    idx_t r = 1;
    while (r * (r + 1) / 2 < N) r++;
    idx_t k = N - r * (r - 1) / 2;   /* 1..r */
    idx_t j = k - 1;
    seq_t pos = 0, neg = 0;
    for (idx_t i = 0; i <= j; i++) {
        seq_t term = A166345_binom(r + 1, j - i) * A166345_c(r, i + 1);
        if ((j - i) % 2 == 0) pos = pos + term;
        else neg = neg + term;
    }
    return pos - neg;
}
