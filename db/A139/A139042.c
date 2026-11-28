/*
 * A139042  Composite numbers c for which A064287((c-1)/2)=1.
 * https://oeis.org/A139042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th composite odd c such that A064287((c-1)/2) = 1, i.e.
 *            the cyclotomic cosets of 2 mod c include exactly 2 with -C != C;
 *            found by search
 * Range:     u8 n <= 9, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

static bool A139042_composite(uint64_t m)
{
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return true;
    return false;
}

static bool A139042_ok(uint64_t m)
{
    unsigned char *vis = (unsigned char *)calloc((size_t)m, 1);
    if (!vis) return false;
    uint64_t asym = 0;
    for (uint64_t i = 1; i < m; i++) {
        if (vis[i]) continue;
        bool sym = false;
        uint64_t x = i;
        do {
            vis[x] = 1;
            if (x == m - i) sym = true;
            x = (x << 1) % m;
        } while (x != i);
        if (!sym) {
            asym++;
            if (asym > 2) break;
        }
    }
    free(vis);
    return asym == 2;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    for (uint64_t c = 9;; c += 2) {
        if (A139042_composite(c) && A139042_ok(c)) {
            count++;
            if (count == (uint64_t)n) return (seq_t)c;
        }
    }
}
