/*
 * A115860  Terms at odd positions of A115859.
 * https://oeis.org/A115860
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A115859(2n-1). A115859(N) is found by search: the largest
 *            odd m < N for which some odd i satisfies m*i = N X i (X =
 *            carryless product). A finite automaton over (recent bits of i,
 *            carry of m*i) decides whether such an i exists
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* Try one step: append bit b of i. Return 0 if bit k of m*i and bit k of N X i
   differ. Otherwise store the new state. */
static int A115860_step(uint64_t N, uint64_t m, unsigned W, uint64_t win,
                        unsigned c, unsigned b, uint64_t *nwin, unsigned *nc)
{
    unsigned S = c + (unsigned)((m & 1) * b);
    unsigned X = (unsigned)((N & 1) * b);
    unsigned j;
    for (j = 1; j <= W; ++j) {
        unsigned ib = (unsigned)((win >> (j - 1)) & 1);
        S += (unsigned)((m >> j) & 1) * ib;
        X ^= (unsigned)((N >> j) & 1) * ib;
    }
    if ((S & 1) != (X & 1)) return 0;
    *nc = S >> 1;
    *nwin = ((win << 1) | b) & ((((uint64_t)1) << W) - 1);
    return 1;
}

/* Is there a nonzero (odd) i with m*i == N X i ? (N odd, m odd, m < N) */
static int A115860_ok(uint64_t N, uint64_t m)
{
    unsigned W = 0, CM = 0, pm = 0;
    uint64_t t = N;
    while (t >> 1) { ++W; t >>= 1; }
    if (W == 0) return 0;
    for (t = m; t; t >>= 1) pm += (unsigned)(t & 1);
    CM = pm + 2;                       /* carry always stays <= popcount(m) */
    size_t nwinds = (size_t)1 << W;
    size_t total = nwinds * CM;
    unsigned char *vis = (unsigned char *)calloc(total, 1);
    uint64_t *stw = (uint64_t *)malloc(total * sizeof(uint64_t));
    unsigned *stc = (unsigned *)malloc(total * sizeof(unsigned));
    size_t sp = 0;
    int found = 0;
    uint64_t w0; unsigned c0;
    if (A115860_step(N, m, W, 0, 0, 1, &w0, &c0)) {
        if (w0 == 0 && c0 == 0) found = 1;
        else if (c0 < CM) {
            vis[w0 * CM + c0] = 1;
            stw[sp] = w0; stc[sp] = c0; ++sp;
        }
    }
    while (!found && sp > 0) {
        --sp;
        uint64_t w = stw[sp]; unsigned c = stc[sp];
        unsigned b;
        for (b = 0; b < 2 && !found; ++b) {
            uint64_t nw; unsigned nc;
            if (!A115860_step(N, m, W, w, c, b, &nw, &nc)) continue;
            if (nw == 0 && nc == 0) { found = 1; break; }
            if (nc >= CM) continue;
            size_t id = (size_t)nw * CM + nc;
            if (!vis[id]) {
                vis[id] = 1;
                stw[sp] = nw; stc[sp] = nc; ++sp;
            }
        }
    }
    free(vis); free(stw); free(stc);
    return found;
}

seq_t a(idx_t n)
{
    uint64_t N = 2 * (uint64_t)n - 1;
    uint64_t m;
    if (N < 3) return 0;
    for (m = N - 2; m >= 1; m -= 2) {
        if (A115860_ok(N, m)) return (seq_t)m;
        if (m < 2) break;
    }
    return 0;
}
