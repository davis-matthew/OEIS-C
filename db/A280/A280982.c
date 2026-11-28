/*
 * A280982  Partial products of A024816; a(1) = a(2) = 1.
 * https://oeis.org/A280982
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = a(2) = 1; for n>2, a(n) = Product_{i=3..n} A024816(i),
 *            where A024816(i) = i*(i+1)/2 - sigma(i)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 15, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A024816_sigma_of(idx_t n) {
    seq_t result = 1;
    idx_t m = n;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t sum  = 1;
            while (m % p == 0) {
                m /= p;
                term *= (seq_t)p;
                sum  += term;
            }
            result *= sum;
        }
    }
    if (m > 1) {
        result *= ((seq_t)1 + (seq_t)m);
    }
    return result;
}

static seq_t A024816_a(idx_t n) {
    if (n < 1) return 0;
    seq_t tri = (seq_t)n * ((seq_t)n + 1) / 2;
    seq_t sg = A024816_sigma_of(n);
    return tri - sg;
}

seq_t a(idx_t n) {
    seq_t r = 1;
    for (idx_t i = 3; i <= n; ++i) {
        r *= A024816_a(i);
    }
    return r;
}
