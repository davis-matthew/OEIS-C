/*
 * A174992  a(n) = n! - A000800(n).
 * https://oeis.org/A174992
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n! - A000800(n), where A000800(n) = Sum_{k=0..floor(n/2)}
 *            A173018(n-k,k) (Eulerian numbers)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#define A800_MAXL 32768

static seq_t A000800_row[A800_MAXL + 1];

static seq_t A000800_a(idx_t n) {
    idx_t L = n / 2;
    idx_t k, m;
    seq_t result;

    if (L > A800_MAXL) L = A800_MAXL;
    for (k = 0; k <= L; k++) A000800_row[k] = 0;
    A000800_row[0] = 1;

    result = (n == 0) ? 1 : 0;

    for (m = 1; m <= n; m++) {
        idx_t hi = m;
        if (n - m < hi) hi = n - m;
        if (L < hi) hi = L;
        for (k = hi; k >= 1; k--) {
            A000800_row[k] = (seq_t)(k + 1) * A000800_row[k] + (seq_t)(m - k) * A000800_row[k - 1];
        }
        if (n - m <= hi) result += A000800_row[n - m];
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t f = 1;
    idx_t i;
    for (i = 2; i <= n; i++) f *= (seq_t)i;
    return f - A000800_a(n);
}
