/*
 * A070818  Smallest argument m such that commutator[phi(m), gpf(m)] = 2n-1,
 *          where phi(m) = A000010(m) and gpf(m) = A006530(m), the largest
 *          prime factor of m.
 * https://oeis.org/A070818
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = least m with phi(gpf(m)) - gpf(phi(m)) = gpf(m) - 1 - gpf(phi(m)) = 2n-1
 * Range:     u8 n <= 8, u16 n <= 22, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* Sieve phi and gpf up to L, record the least m for every odd value
   f(m) = gpf(m) - 1 - gpf(phi(m)) > 0, and double L until the wanted value
   has appeared (scanning m upward makes the first hit the least m). */
static uint32_t *mn = NULL;      /* mn[(f+1)/2] = least m with f(m) = f, 0 if none yet */
static uint64_t mcap = 0, L = 0;

static void build(uint64_t NL, uint64_t need)
{
    uint32_t *phi = (uint32_t *)malloc((NL + 1) * sizeof(uint32_t));
    uint32_t *gpf = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    for (uint64_t i = 0; i <= NL; i++) phi[i] = (uint32_t)i;
    gpf[1] = 1;
    for (uint64_t p = 2; p <= NL; p++)
        if (phi[p] == p)
            for (uint64_t j = p; j <= NL; j += p) { phi[j] -= phi[j] / (uint32_t)p; gpf[j] = (uint32_t)p; }
    if (need > mcap) {
        free(mn);
        mcap = need;
        mn = (uint32_t *)calloc(mcap + 1, sizeof(uint32_t));
    } else
        for (uint64_t i = 0; i <= mcap; i++) mn[i] = 0;
    for (uint64_t m = 2; m <= NL; m++) {
        int64_t f = (int64_t)gpf[m] - 1 - (int64_t)gpf[phi[m]];
        if (f > 0 && (f & 1)) {
            uint64_t i = (uint64_t)(f + 1) / 2;
            if (i <= mcap && mn[i] == 0) mn[i] = (uint32_t)m;
        }
    }
    free(phi); free(gpf);
    L = NL;
}

seq_t a(idx_t n)
{
    uint64_t i = (uint64_t)n;
    if (i > mcap) build(L ? L : ((uint64_t)1 << 20), 2 * i > 16384 ? 2 * i : 16384);
    while (mn[i] == 0) build(2 * L, mcap);
    return (seq_t)mn[i];
}
