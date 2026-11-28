/*
 * A138682  a(n) = least number m such that A008474(m) = n.
 * https://oeis.org/A138682
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with A008474(m) = n, where A008474(m) = Sum_{p^k
 *            || m} (p + k); computed by a knapsack DP over primes (minimum
 *            product for each sum)
 * Range:     u8 n <= 42, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    int N = (int)n;
    seq_t *best = mem_new(seq_t, (size_t)N + 1);
    seq_t *nb = mem_new(seq_t, (size_t)N + 1);
    best[0] = 1;
    for (int p = 2; p <= N - 1; ++p) {
        bool pr = true;
        for (int d = 2; d * d <= p; ++d)
            if (p % d == 0) { pr = false; break; }
        if (!pr) continue;
        for (int s = 0; s <= N; ++s) nb[s] = best[s];
        for (int s = 0; s <= N; ++s) {
            if (best[s] == 0) continue;
            seq_t pk = 1;
            for (int k = 1; s + p + k <= N; ++k) {
                seq_t nx = pk * (seq_t)p;
                if (nx / (seq_t)p != pk) break;
                pk = nx;
                seq_t cand = best[s] * pk;
                if (cand / pk != best[s]) break;
                int t = s + p + k;
                if (nb[t] == 0 || cand < nb[t]) nb[t] = cand;
            }
        }
        seq_t *tmp = best; best = nb; nb = tmp;
    }
    seq_t r = best[N];
    mem_free(best);
    mem_free(nb);
    return r;
}
