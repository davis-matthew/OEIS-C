/*
 * A337029  a(n) is the number of k such that phi(k) = A002034(k^n).
 * https://oeis.org/A337029
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k >= 1 : phi(k) = A002034(k^n)}; computed by sieve over
 *            k up to a bound ~40n^2+3000
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A337029_vp_fact(uint64_t m, uint64_t p) {
    uint64_t r = 0;
    while (m) {
        m /= p;
        r += m;
    }
    return r;
}

/* smallest m with p^need | m! */
static uint64_t A337029_kempner_pp(uint64_t p, uint64_t need) {
    uint64_t lo = 0, hi = p * need;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A337029_vp_fact(mid, p) >= need) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    uint64_t nn = (uint64_t)n;
    uint64_t N = 40 * nn * nn + 3000;
    uint32_t *spf = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    if (!spf) return 0;
    for (uint64_t i = 0; i <= N; i++) spf[i] = 0;
    for (uint64_t i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    uint64_t count = 0;
    for (uint64_t k = 1; k <= N; k++) {
        uint64_t x = k, phi = 1, S = 1;
        while (x > 1) {
            uint64_t p = spf[x];
            uint64_t e = 0, pe1 = 1;
            while (x % p == 0) {
                x /= p;
                e++;
                if (e > 1) pe1 *= p;
            }
            phi *= pe1 * (p - 1);
            uint64_t m = A337029_kempner_pp(p, e * nn);
            if (m > S) S = m;
        }
        if (phi == S) count++;
    }
    free(spf);
    return (seq_t)count;
}
