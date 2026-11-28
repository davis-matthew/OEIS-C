/*
 * A100453  a(n) = smallest number to appear exactly n times in the array
 *          A100452.
 * https://oeis.org/A100453
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest v such that v occurs exactly n times in A100452
 *            (column k holds a(1,k)=k^2,
 *            a(m+1,k)=(k-m)*floor((a(m,k)-1)/(k-m)), values in [k(k+1)/2,
 *            k^2]); computed by a search with doubling bound
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    uint64_t V = 4096;
    for (;;) {
        uint32_t *cnt = (uint32_t *)calloc((size_t)V + 1, sizeof(uint32_t));
        if (!cnt) return 0;
        for (uint64_t k = 1; k * (k + 1) / 2 <= V; ++k) {
            uint64_t val = k * k;
            for (uint64_t m = 1; m <= k; ++m) {
                if (val <= V) cnt[val]++;
                if (m < k) {
                    uint64_t d = k - m;
                    val = d * ((val - 1) / d);
                }
            }
        }
        uint64_t found = 0;
        for (uint64_t v = 1; v <= V; ++v) {
            if ((idx_t)cnt[v] == n) { found = v; break; }
        }
        free(cnt);
        if (found) return (seq_t)found;
        V *= 2;
    }
}
