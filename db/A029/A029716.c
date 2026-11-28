/*
 * A029716  Partial sums of Kempner numbers A002034.
 * https://oeis.org/A029716
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A002034(k), where A002034(k) = least m with
 *            k | m! (computed by factoring each k)
 * Range:     u8 n <= 30, u16 n <= 670, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A029716_kempner(uint64_t k) {
    if (k == 1) return 1;
    uint64_t best = 0;
    uint64_t t = k;
    for (uint64_t p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) {
                t /= p;
                e++;
            }
            /* walk multiples of p until v_p(m!) >= e */
            uint64_t m = 0, cnt = 0;
            while (cnt < e) {
                m += p;
                uint64_t x = m;
                while (x % p == 0) {
                    x /= p;
                    cnt++;
                }
            }
            if (m > best) best = m;
        }
    }
    if (t > 1 && t > best) best = t;
    return best;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        s += (seq_t)A029716_kempner(k);
    }
    return s;
}
