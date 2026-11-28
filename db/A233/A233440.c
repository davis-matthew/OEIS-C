/*
 * A233440  Triangle read by rows: T(n, k) = n*binomial(n, k)*A000757(k), 0 <=
 *          k <= n.
 * https://oeis.org/A233440
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = n*binomial(n,k)*A000757(k), 0<=k<=n, read by rows;
 *            A000757(k) = (k-2)*A000757(k-1) + (k-1)*A000757(k-2) - (-1)^k,
 *            A000757(0)=1, A000757(1)=A000757(2)=0
 * Range:     u8 n <= 25, u16 n <= 51, u32 n <= 115, u64 n <= 250,
 *            u128 n <= 495, big any n
 * Validated: full, pass, 496 terms through n = 495 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A233440_cyc(idx_t n) {
    if (n == 0) return 1;
    if (n <= 2) return 0;
    seq_t p2 = 0, p1 = 0;
    for (idx_t i = 3; i <= n; i++) {
        seq_t v = (seq_t)(i - 2) * p1 + (seq_t)(i - 1) * p2;
        if (i & 1) v = v + 1; else v = v - 1;
        p2 = p1;
        p1 = v;
    }
    return p1;
}

static seq_t A233440_binom(idx_t n, idx_t k) {
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t c = 1;
    for (idx_t i = 0; i < k; i++) {
        c = c * (seq_t)(n - i) / (seq_t)(i + 1);
    }
    return c;
}

seq_t a(idx_t m) {
    idx_t n = 0;
    while ((n + 1) * (n + 2) / 2 <= m) n++;
    idx_t k = m - n * (n + 1) / 2;
    if (n == 0) return 0;
    seq_t cy = A233440_cyc(k);
    if (cy == 0) return 0;
    return (seq_t)n * A233440_binom(n, k) * cy;
}
