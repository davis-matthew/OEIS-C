/*
 * A161318  Number of partitions of n into Somos-4 sequence numbers A006720
 *          where every part appears at least 13 times.
 * https://oeis.org/A161318
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of partitions of n into parts from the distinct
 *            values of Somos-4 (A006720: a(0..3)=1,
 *            a(k)=(a(k-1)a(k-3)+a(k-2)^2)/a(k-4)), each part used 0 or >=13
 *            times; computed by DP over parts
 * Range:     u8 n <= 120, u16 n <= 397, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 13) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *dp = mem_new(seq_t, N + 1);
    seq_t *nw = mem_new(seq_t, N + 1);
    seq_t *h = mem_new(seq_t, N + 1);
    dp[0] = 1;

    unsigned __int128 u0 = 1, u1 = 1, u2 = 1, u3 = 1;
    unsigned __int128 cur = 1;
    bool first = true;
    while (true) {
        if (cur > (unsigned __int128)n) break;
        if (!first || true) {
            size_t v = (size_t)cur;
            size_t off = 13 * v;
            for (size_t s = 0; s <= N; s++) {
                seq_t hv = 0;
                if (s >= v) hv = h[s - v];
                if (s >= off) hv += dp[s - off];
                h[s] = hv;
                nw[s] = dp[s] + hv;
            }
            seq_t *t = dp; dp = nw; nw = t;
            /* h must restart for next part */
            for (size_t s = 0; s <= N; s++) h[s] = 0;
        }
        first = false;
        /* advance to next distinct value */
        do {
            unsigned __int128 t = (u3 * u1 + u2 * u2) / u0;
            u0 = u1; u1 = u2; u2 = u3; u3 = t;
            cur = u3;
            if (cur > (unsigned __int128)n) break;
        } while (cur == 1);
    }
    seq_t r = dp[N];
    mem_free(dp);
    mem_free(nw);
    mem_free(h);
    return r;
}
