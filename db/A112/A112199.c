/*
 * A112199  McKay-Thompson series of class 57A for the Monster group.
 * https://oeis.org/A112199
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: G(x)*G(x^19) + x^4*H(x)*H(x^19), G = g.f. of A003114
 *            (partitions into parts 1,4 mod 5), H = g.f. of A003106 (parts
 *            2,3 mod 5)
 * Range:     u8 n <= 33, u16 n <= 91, u32 n <= 278, u64 n <= 933,
 *            u128 n <= 3338, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *part_table(idx_t n, int r1, int r2) {
    seq_t *dp = mem_new(seq_t, (size_t)(n + 1));
    dp[0] = 1;
    for (idx_t part = 1; part <= n; part++) {
        int r = (int)(part % 5);
        if (r != r1 && r != r2) continue;
        for (idx_t i = part; i <= n; i++) dp[i] += dp[i - part];
    }
    return dp;
}

seq_t a(idx_t n) {
    seq_t *G = part_table(n, 1, 4);
    seq_t *H = part_table(n, 2, 3);
    seq_t total = 0;
    for (idx_t k = 0; 19 * k <= n; k++) {
        total += G[n - 19 * k] * G[k];
    }
    if (n >= 4) {
        idx_t m = n - 4;
        for (idx_t k = 0; 19 * k <= m; k++) {
            total += H[m - 19 * k] * H[k];
        }
    }
    mem_free(G);
    mem_free(H);
    return total;
}
