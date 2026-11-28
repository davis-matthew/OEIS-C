/*
 * A276333  The most significant digit in greedy A001563-base (A276326): a(n)
 *          = floor(n/A258199(n)), a(0) = 0.
 * https://oeis.org/A276333
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; for n >= 1, a(n) = floor(n / A258199(n)), where
 *            A258199(n) = largest k*k! <= n
 * Range:     u8 n <= 255, u16 n <= 4320, u32 n <= 4320, u64 n <= 4320,
 *            u128 n <= 4320, big any n
 * Validated: full, pass, 4321 terms through n = 4320 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A258199_a(idx_t n) {
    seq_t lim = (seq_t)n;
    seq_t best = 0;
    seq_t fact = 1;
    for (seq_t k = 1;; k++) {
        if (fact > lim / k) break;
        fact *= k;
        if (fact > lim / k) break;
        best = fact * k;
    }
    return best;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t w = A258199_a(n);
    return (seq_t)n / w;
}
