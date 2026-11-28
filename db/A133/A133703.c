/*
 * A133703  Triangle read by rows: T(n,k) = Sum_{d|n, k|d} mu(n/d)*A001227(d).
 * https://oeis.org/A133703
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{d|n, k|d} mu(n/d)*A001227(d), 0 if k does not
 *            divide n; triangle read by rows, a(n) = T(r,c)
 * Range:     u8 n <= 1275, u16 n <= 1275, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A133703_odd_divs(uint64_t m) {
    while (m % 2 == 0) m /= 2;
    uint64_t c = 1;
    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            c *= (e + 1);
        }
    }
    if (m > 1) c *= 2;
    return c;
}

static int A133703_mu(uint64_t m) {
    int s = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            s = -s;
        }
    }
    if (m > 1) s = -s;
    return s;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t r = 1;
    while (r * (r + 1) / 2 < N) r++;
    uint64_t k = N - r * (r - 1) / 2;
    if (r % k != 0) return (seq_t)0;
    uint64_t m = r / k;
    uint64_t pos = 0, neg = 0;
    for (uint64_t j = 1; j <= m; j++) {
        if (m % j != 0) continue;
        int mu = A133703_mu(m / j);
        if (mu == 0) continue;
        uint64_t v = A133703_odd_divs(k * j);
        if (mu > 0) pos += v; else neg += v;
    }
    return (seq_t)(pos - neg);
}
