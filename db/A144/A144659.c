/*
 * A144659  a(n) = A001516(n)/2.
 * https://oeis.org/A144659
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=2..n} binomial(k,2)*binomial(n+k,2k)*(2k-1)!! (=
 *            A001516(n)/2); for arbitrary precision: (n-2)*(n-1)*a(n) =
 *            (2n-1)*(n^2-n+2)*a(n-1) + n*(n+1)*a(n-2), a(1) = 0, a(2) = 3
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 15, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int a144659_is_fixed(void) {
    seq_t m = 0;
    m -= 1;
    return m > 0;
}

seq_t a(idx_t n) {
    if (n < 2) return 0;

    if (a144659_is_fixed()) {
        seq_t s = 0;
        seq_t df = 1;                 /* (2k-1)!! */
        unsigned __int128 C = 1;      /* binomial(n+k, 2k) */
        for (idx_t k = 0; k <= n; k++) {
            if (k >= 2)
                s += (seq_t)(k * (k - 1) / 2) * (seq_t)C * df;
            df *= (seq_t)(2 * k + 1);
            if (k < n)
                C = C * (unsigned __int128)(n + k + 1) * (unsigned __int128)(n - k)
                    / ((unsigned __int128)(2 * k + 1) * (unsigned __int128)(2 * k + 2));
        }
        return s;
    }

    if (n == 2) return 3;
    seq_t p2 = 0;  /* a(i-2) */
    seq_t p1 = 3;  /* a(i-1) */
    for (idx_t i = 3; i <= n; i++) {
        seq_t x = (seq_t)i;
        seq_t num = (2 * x - 1) * (x * x - x + 2) * p1 + x * (x + 1) * p2;
        seq_t den = (x - 2) * (x - 1);
        seq_t cur = num / den;
        p2 = p1;
        p1 = cur;
    }
    return p1;
}
