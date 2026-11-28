/*
 * A100442  Binomial transform of A003418.
 * https://oeis.org/A100442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n-1} binomial(n-1,j)*A003418(j), A003418(0)=1,
 *            A003418(j)=lcm(1..j)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 35, u128 n <= 68,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A100442_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    idx_t m = n - 1;
    seq_t c = 1;   /* binomial(m, j) */
    seq_t L = 1;   /* lcm(1..j), with L(0)=1 */
    seq_t sum = 0;
    for (idx_t j = 0; j <= m; j++) {
        sum += c * L;
        if (j == m) break;
        c = c * (seq_t)(m - j) / (seq_t)(j + 1);
        seq_t i = (seq_t)(j + 1);
        seq_t g = A100442_gcd(i, L % i);
        L = L / g * i;
    }
    return sum;
}
