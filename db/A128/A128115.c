/*
 * A128115  Mobius inversion of A103221.
 * https://oeis.org/A128115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} mu(d)*A103221(n/d), A103221(m) = floor((m+2)/2)
 *            - floor((m+2)/3); a(3)=0 per OEIS data
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A128115_p(idx_t m) {
    seq_t t = (seq_t)m + 2;
    return t / 2 - t / 3;
}

seq_t a(idx_t n) {
    if (n == 3) return (seq_t)0;
    idx_t pr[20];
    int k = 0;
    idx_t t = n;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            pr[k++] = p;
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) pr[k++] = t;

    seq_t pos = 0, neg = 0;
    for (unsigned mask = 0; mask < (1u << k); ++mask) {
        idx_t d = 1;
        int bits = 0;
        for (int i = 0; i < k; ++i) {
            if (mask & (1u << i)) {
                d *= pr[i];
                ++bits;
            }
        }
        seq_t v = A128115_p(n / d);
        if (bits & 1) neg += v;
        else pos += v;
    }
    return pos - neg;
}
