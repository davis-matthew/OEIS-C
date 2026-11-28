/*
 * A344754  Numbers k such that A344753(k) is a multiple of A048250(k).
 * https://oeis.org/A344754
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that (sigma(k)+psi(k)-2k) mod A048250(k) ==
 *            0, where A048250(k) = Product_{p|k} (p+1); found by a linear
 *            search over k
 * Range:     u8 n <= 6, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A344754_test(idx_t k) {
    seq_t sig = 1, psi = 1, rad = 1;
    idx_t t = k;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            seq_t sum = 1, pp = 1;
            while (t % p == 0) {
                t /= p;
                pp *= (seq_t)p;
                sum += pp;
            }
            sig *= sum;
            psi *= (pp / (seq_t)p) * ((seq_t)p + 1);
            rad *= ((seq_t)p + 1);
        }
    }
    if (t > 1) {
        sig *= ((seq_t)t + 1);
        psi *= ((seq_t)t + 1);
        rad *= ((seq_t)t + 1);
    }
    seq_t val = sig + psi - 2 * (seq_t)k;
    return (val % rad) == 0;
}

seq_t a(idx_t n) {
    static idx_t last_n = 0, last_k = 0;
    idx_t cnt, k;
    if (n == 0) return 0;
    if (last_n != 0 && last_n <= n) {
        cnt = last_n;
        k = last_k;
    } else {
        cnt = 0;
        k = 0;
    }
    while (cnt < n) {
        ++k;
        if (A344754_test(k)) ++cnt;
    }
    last_n = cnt;
    last_k = k;
    return (seq_t)k;
}
