/*
 * A192597  Index-list of the primes generated at A192596.
 * https://oeis.org/A192597
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = pi(A192596(n)) with a(1)=0 (pi(1)=0); A192596 is built by
 *            a sieve scan: 1 is in S, and a prime p joins S if p = 3x+4y with
 *            x,y in S
 * Range:     u8 n <= 9, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static uint64_t *A192597_res = NULL;
static size_t A192597_cnt = 0;

static void A192597_build(uint64_t L)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
    unsigned char *vis = (unsigned char *)calloc((size_t)L + 1, 1);
    size_t cap = 256, len = 1;
    uint64_t *S = (uint64_t *)malloc(cap * sizeof(uint64_t));
    uint64_t *idx = (uint64_t *)malloc(cap * sizeof(uint64_t));
    uint64_t k = 0, p, i;
    if (!comp || !vis || !S || !idx) { free(comp); free(vis); free(S); free(idx); return; }
    S[0] = 1; idx[0] = 0; vis[1] = 1;
    for (i = 2; i * i <= L; i++)
        if (!comp[i])
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
    for (p = 2; p <= L; p++) {
        if (comp[p]) continue;
        k++;
        bool good = false;
        for (size_t t = 0; t < len; t++) {
            uint64_t x3 = 3 * S[t];
            if (x3 >= p) break;
            uint64_t rem = p - x3;
            if (rem & 3) continue;
            if (vis[rem >> 2]) { good = true; break; }
        }
        if (good) {
            if (len == cap) {
                cap *= 2;
                S = (uint64_t *)realloc(S, cap * sizeof(uint64_t));
                idx = (uint64_t *)realloc(idx, cap * sizeof(uint64_t));
                if (!S || !idx) return;
            }
            S[len] = p; idx[len] = k; len++;
            vis[p] = 1;
        }
    }
    free(comp); free(vis); free(S);
    free(A192597_res);
    A192597_res = idx;
    A192597_cnt = len;
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    if (n < 1) return 0;
    while (A192597_cnt < (size_t)n && L < ((uint64_t)1 << 30)) {
        L = L ? L * 4 : ((uint64_t)1 << 20);
        A192597_build(L);
    }
    if (A192597_cnt < (size_t)n) return 0;
    return (seq_t)A192597_res[n - 1];
}
