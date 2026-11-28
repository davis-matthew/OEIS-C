/*
 * A335859  Terms of A334245 in increasing order and without repetition.
 * https://oeis.org/A335859
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. A334245(m) is the first common element c of the chains
 *            F^k(m) and F^k(S(m)), with F = S o T. If the two elements just
 *            before c (one in each chain) have the same T value, A334245(m)
 *            is that T value instead. Every merge point up to L is found by
 *            walking a forest x -> F(x) on [1..2L]. A pair...
 * Range:     u8 n <= 33, u16 n <= 1592, u32 n <= 5939, u64 n <= 5939,
 *            u128 n <= 5939, big any n
 * Validated: full, pass, 5939 terms through n = 5939 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A335859_terms = 0;
static uint64_t A335859_count = 0;
static uint64_t A335859_L = 0;

static uint64_t A335859_gpf(const uint32_t *spf, uint64_t x)
{
    uint64_t g = 1;
    while (x > 1) { g = spf[x]; x /= g; }
    return g;
}

static void A335859_compute(uint64_t L)
{
    uint64_t N = 2 * L;
    uint32_t *spf = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            if (i * i <= N)
                for (uint64_t j = i * i; j <= N; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    uint32_t *nf = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
    for (uint64_t x = 2; x <= N; x++) {
        uint64_t t = x + A335859_gpf(spf, x);
        if (t <= N) {
            uint64_t f = t + spf[t];
            nf[x] = f <= N ? (uint32_t)f : 0;
        }
    }
    uint32_t *root = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
    for (uint64_t x = N; x >= 2; x--)
        root[x] = nf[x] ? root[nf[x]] : (uint32_t)x;

    unsigned char *mark = (unsigned char *)calloc((size_t)L + 1, 1);
    for (uint64_t m = 2; m < L; m++) {
        uint64_t s = m + spf[m];
        if (root[m] != root[s]) continue;
        uint64_t x = m, y = s, px = 0, py = 0;
        int dead = 0;
        while (x != y) {
            if (x > L && y > L) { dead = 1; break; }
            if (x < y) { px = x; x = nf[x]; }
            else { py = y; y = nf[y]; }
            if (x == 0 || y == 0) { dead = 1; break; }
        }
        if (dead) continue;
        uint64_t r = x;
        if (px && py) {
            uint64_t tx = px + A335859_gpf(spf, px);
            uint64_t ty = py + A335859_gpf(spf, py);
            if (tx == ty && tx < r) r = tx;
        }
        if (r <= L) mark[r] = 1;
    }
    free(spf); free(nf); free(root);

    if (A335859_terms) free(A335859_terms);
    uint64_t c = 0;
    for (uint64_t v = 1; v <= L; v++) if (mark[v]) c++;
    A335859_terms = (uint32_t *)malloc((size_t)(c + 1) * sizeof(uint32_t));
    c = 0;
    for (uint64_t v = 1; v <= L; v++) if (mark[v]) A335859_terms[c++] = (uint32_t)v;
    A335859_count = c;
    A335859_L = L;
    free(mark);
}

seq_t a(idx_t n)
{
    if (A335859_L == 0) A335859_compute(1u << 16);
    while (A335859_count < (uint64_t)n) A335859_compute(A335859_L * 2);
    return (seq_t)A335859_terms[n - 1];
}
