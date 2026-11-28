/*
 * A382204  Number of normal multiset partitions of weight n into constant
 *          blocks with a common sum.
 * https://oeis.org/A382204
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. 1 + Sum_{s>=1} Sum_{k=1..A055874(s)} Product_{v=1..k}
 *            (1/(1-x^(s/v)) - 1). Put L = lcm(1..k) and s = L*t. Then a(n) =
 *            Sum_{k>=1} Sum_{t|n} c_k(n/t - S_k), n >= 1, where S_k =
 *            Sum_{v=1..k} L/v and c_k(N) is the number of partitions of N
 *            into parts L/v (v=1..k); a(0) = 1
 * Range:     u8 n <= 83, u16 n <= 623, u32 n <= 7991, u64 n <= 25000,
 *            u128 n <= 25000, big any n
 * Validated: full, pass, 25001 terms through n = 25000 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t total = 0;
    uint64_t L = 1;
    for (uint64_t k = 1; ; ++k) {
        uint64_t g = gcd_u64(L, k);
        unsigned __int128 Lw = (unsigned __int128)(L / g) * k;
        if (Lw > n) break;
        L = (uint64_t)Lw;
        uint64_t S = 0;
        for (uint64_t v = 1; v <= k; ++v) S += L / v;
        if (S > n) break;
        uint64_t M = n - S;
        seq_t *c = mem_new(seq_t, (size_t)M + 1);
        c[0] = 1;
        for (uint64_t v = 1; v <= k; ++v) {
            uint64_t w = L / v;
            for (uint64_t i = w; i <= M; ++i) c[i] += c[i - w];
        }
        for (uint64_t t = 1; t <= n; ++t) {
            if (n % t != 0) continue;
            uint64_t q = n / t;
            if (q < S) break;
            total += c[q - S];
        }
        mem_free(c);
    }
    return total;
}
