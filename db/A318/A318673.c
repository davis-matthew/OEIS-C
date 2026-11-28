/*
 * A318673  The 2-adic valuation of A318672.
 * https://oeis.org/A318673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007814(A318672(n)); f = Dirichlet square root of A049599 is
 *            multiplicative, f(p^e) = g(e) with g(0)=1, g(k) = (1/2)*(tau(k)+1 -
 *            Sum_{i=1..k-1} g(i)*g(k-i)); a(n) = max(0, -v2(Prod g(e_i)))
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

typedef struct { __int128 num; int e; } A318673_rat;

static void A318673_compute(A318673_rat *g, int K) {
    g[0].num = 1; g[0].e = 0;
    for (int k = 1; k <= K; ++k) {
        int E = 0;
        for (int i = 1; i < k; ++i) {
            int ee = g[i].e + g[k - i].e;
            if (ee > E) E = ee;
        }
        int tau = 0;
        for (int d = 1; d <= k; ++d) if (k % d == 0) ++tau;
        __int128 t = (__int128)(tau + 1) << E;
        for (int i = 1; i < k; ++i) {
            int ee = g[i].e + g[k - i].e;
            t -= (g[i].num * g[k - i].num) << (E - ee);
        }
        int e = E + 1;
        while (e > 0 && (t % 2) == 0) { t /= 2; --e; }
        g[k].num = t;
        g[k].e = e;
    }
}

seq_t a(idx_t n) {
    if (n <= 1) return 0;
    uint64_t primes[64], exps[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, primes, exps, &cnt);
    static A318673_rat g[70];
    static bool init = false;
    if (!init) { A318673_compute(g, 64); init = true; }
    /* f(n) = Prod g(e_i); an integral g(e) may have an even numerator that
       cancels a 2 from another factor's denominator */
    long long total = 0;
    for (size_t i = 0; i < cnt; ++i) {
        __int128 num = g[exps[i]].num;
        if (num == 0) return (seq_t)0;
        total += g[exps[i]].e;
        while ((num & 1) == 0) { num /= 2; --total; }
    }
    return (seq_t)(total > 0 ? total : 0);
}
