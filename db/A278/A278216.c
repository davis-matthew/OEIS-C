/*
 * A278216  Number of children that node n has in the tree defined by the edge
 *          relation A255131(child) = parent, "the least squares beanstalk".
 * https://oeis.org/A278216
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..4} [A002828(n+i) = i], with A002828(m) the
 *            least number of squares summing to m
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A278216_minsq(uint64_t m) {
    uint64_t r, p, t;
    if (m == 0) return 0;
    /* perfect square test */
    r = 0;
    {
        uint64_t lo = 0, hi = (uint64_t)1 << 32;
        while (lo < hi) {
            uint64_t mid = lo + (hi - lo) / 2;
            if (mid * mid <= m) lo = mid + 1; else hi = mid;
        }
        r = lo - 1;
    }
    if (r * r == m) return 1;
    /* sum of two squares test */
    t = m;
    while (t % 2 == 0) t /= 2;
    {
        int ok = 1;
        for (p = 3; p <= t / p; p += 2) {
            if (t % p == 0) {
                int e = 0;
                while (t % p == 0) { t /= p; e++; }
                if (p % 4 == 3 && (e & 1)) { ok = 0; break; }
            }
        }
        if (ok && t > 1 && t % 4 == 3) ok = 0;
        if (ok) return 2;
    }
    t = m;
    while (t % 4 == 0) t /= 4;
    if (t % 8 == 7) return 4;
    return 3;
}

seq_t a(idx_t n) {
    int i, c = 0;
    for (i = 0; i <= 4; i++) {
        if (A278216_minsq((uint64_t)n + (uint64_t)i) == i) c++;
    }
    return (seq_t)c;
}
