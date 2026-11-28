/*
 * A039968  An example of a d-perfect sequence.
 * https://oeis.org/A039968
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = ((-1)^(n+1)*A005043(n-1)) mod 3, computed as a(n) =
 *            Sum_{k=0..n-1} (-1)^k*binomial(n-1,k)*Catalan(k) mod 3 (Lucas'
 *            theorem)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A039968_binom3(uint64_t a, uint64_t b) {
    if (b > a) return 0;
    int r = 1;
    while (a > 0 || b > 0) {
        int x = (int)(a % 3), y = (int)(b % 3);
        if (y > x) return 0;
        if (x == 2 && y == 1) r = (r * 2) % 3;
        a /= 3; b /= 3;
    }
    return r;
}

static int A039968_cat3(uint64_t k) {
    int r = A039968_binom3(2 * k, k) - A039968_binom3(2 * k, k + 1);
    return ((r % 3) + 3) % 3;
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n - 1;
    int s = 0;
    for (uint64_t k = 0; k <= m; k++) {
        int t = A039968_binom3(m, k);
        if (t == 0) continue;
        t = (t * A039968_cat3(k)) % 3;
        if (k & 1) s += 3 - t; else s += t;
    }
    return (seq_t)(s % 3);
}
