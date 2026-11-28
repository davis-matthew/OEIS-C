/*
 * A213726  a(n)=0 if n is in the infinite trunk of the "beanstalk" (i.e., in
 *          A179016), otherwise number of terminal nodes (leaves) in that
 *          finite branch of the beanstalk.
 * https://oeis.org/A213726
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = 0 on the infinite trunk; otherwise the number of leaves of the
 *            finite subtree of n under m -> m - popcount(m)
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* Beanstalk: parent(m) = m - popcount(m), children of n lie in (n, n+64].
   Trunk: every chain from above Y + W passes through the window
   [Y, Y + W) when W exceeds every popcount there (a chain step is at most
   the bit length), so the infinite trunk meets that window; if the chains
   from all W window nodes merge at z, the trunk below z is the chain of z.
   Y is doubled until z >= the needed bound.  Off the trunk, the subtree of
   n is finite and its leaves are counted recursively (memoised). */
static unsigned char *trunk = NULL;   /* trunk[m] for m <= TL */
static uint64_t TL = 0;

static uint64_t par(uint64_t m) { return m - (uint64_t)__builtin_popcountll(m); }

static void build_trunk(uint64_t X)
{
    for (uint64_t Y = 2 * X + 128;; Y *= 2) {
        enum { W = 72 };
        uint64_t f[W];
        int c = W;
        for (int i = 0; i < W; i++) f[i] = Y + (uint64_t)i;
        while (c > 1) {                     /* step the largest front down, merge equal fronts */
            int mi = 0;
            for (int i = 1; i < c; i++) if (f[i] > f[mi]) mi = i;
            f[mi] = par(f[mi]);
            for (int i = 0; i < c; i++)
                if (i != mi && f[i] == f[mi]) { f[mi] = f[--c]; break; }
        }
        if (f[0] < X) continue;
        free(trunk);
        TL = f[0];
        trunk = (unsigned char *)calloc(TL + 1, 1);
        for (uint64_t m = f[0];; m = par(m)) { trunk[m] = 1; if (!m) break; }
        return;
    }
}

static uint32_t *memo = NULL;   /* leaves + 1, 0 = unknown */
static uint64_t mcap = 0;

static uint64_t leaves(uint64_t n)
{
    if (n + 70 >= mcap) {
        uint64_t nc = mcap ? mcap : 4096;
        while (nc <= n + 70) nc *= 2;
        memo = (uint32_t *)realloc(memo, nc * sizeof(uint32_t));
        for (uint64_t i = mcap; i < nc; i++) memo[i] = 0;
        mcap = nc;
    }
    if (memo[n]) return memo[n] - 1;
    uint64_t s = 0;
    int kids = 0;
    for (uint64_t m = n + 1; m <= n + 70; m++)
        if (par(m) == n) { s += leaves(m); kids++; }
    if (!kids) s = 1;
    memo[n] = (uint32_t)(s + 1);
    return s;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N > TL || !trunk) build_trunk(N < 4096 ? 4096 : 2 * N);
    if (trunk[N]) return 0;
    return (seq_t)leaves(N);
}
