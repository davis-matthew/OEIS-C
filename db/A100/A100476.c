/*
 * A100476  a(n) = A000720(Sum_{j=1..4} a(n-j)) with a(1)=a(2)=a(3)=a(4)=1.
 * https://oeis.org/A100476
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A000720(Sum_{j=1..4} a(n-j)), a(1)=a(2)=a(3)=a(4)=1;
 *            a(n)=24 for n>29
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned long long pi_small(unsigned long long m) {
    unsigned long long c = 0, k, d;
    for (k = 2; k <= m; k++) {
        int p = 1;
        for (d = 2; d * d <= k; d++) {
            if (k % d == 0) { p = 0; break; }
        }
        c += p;
    }
    return c;
}

seq_t a(idx_t n) {
    if (n >= 30) return (seq_t)24;
    unsigned long long v[4] = {1, 1, 1, 1};
    if (n <= 4) return (seq_t)1;
    for (idx_t i = 5; i <= n; i++) {
        unsigned long long s = v[0] + v[1] + v[2] + v[3];
        unsigned long long r = pi_small(s);
        v[0] = v[1]; v[1] = v[2]; v[2] = v[3]; v[3] = r;
    }
    return (seq_t)v[3];
}
