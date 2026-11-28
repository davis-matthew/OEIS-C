/*
 * A128373  Irregular triangle read by rows: row n (n>=2) lists positions in
 *          the sequence A007318 where n appears.
 * https://oeis.org/A128373
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  easy, nonn, tabf
 * Formula:   a(n) = flattened rows; row v (v>=2) lists positions P in A007318
 *            (offset 0) with A007318(P)=v: for each (m,k), 1<=k<=m/2,
 *            C(m,k)=v, positions m(m+1)/2+k and m(m+1)/2+m-k (distinct);
 *            ascending order. Computed by search over v
 * Range:     u8 n <= 49, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A128373_capped(uint64_t m, uint64_t k, uint64_t v) {
    unsigned __int128 c = 1;
    for (uint64_t i = 0; i < k; i++) {
        c = c * (m - i) / (i + 1);
        if (c > v) return v + 1;
    }
    return (uint64_t)c;
}

seq_t a(idx_t n) {
    uint64_t rem = (uint64_t)n - 2;
    for (uint64_t v = 2;; v++) {
        uint64_t kmax = 1;
        while (A128373_capped(2 * (kmax + 1), kmax + 1, v) == v ||
               A128373_capped(2 * (kmax + 1), kmax + 1, v) < v)
            kmax++;
        for (uint64_t k = kmax; k >= 1; k--) {
            uint64_t m;
            if (k == 1) {
                m = v;
            } else {
                uint64_t lo = 2 * k, hi = v;
                if (lo > hi) continue;
                while (lo < hi) {
                    uint64_t mid = lo + (hi - lo) / 2;
                    if (A128373_capped(mid, k, v) >= v) hi = mid;
                    else lo = mid + 1;
                }
                m = lo;
                if (A128373_capped(m, k, v) != v) continue;
            }
            uint64_t base = m * (m + 1) / 2;
            if (rem == 0) return (seq_t)(base + k);
            rem--;
            if (m != 2 * k) {
                if (rem == 0) return (seq_t)(base + m - k);
                rem--;
            }
        }
    }
}
