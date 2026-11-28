/*
 * A131362  Record values in A131361.
 * https://oeis.org/A131362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A131361(A131363(n)); the n-th strict record of
 *            A131361(m), m >= 1, found by a sieve-style scan (DP shared per
 *            digit set)
 * Range:     u8 n <= 11, u16 n <= 19, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A131362_MAXREC 256

static seq_t A131362_recs[A131362_MAXREC];
static int A131362_cnt = 0;
static unsigned long long A131362_L = 0;

static void A131362_build(unsigned long long L)
{
    size_t len = (size_t)L + 1;
    int *masks = (int *)malloc(len * sizeof(int));
    int *has = (int *)calloc(512, sizeof(int));
    unsigned long long *coins = (unsigned long long *)malloc(64 * sizeof(unsigned long long));
    seq_t *res = mem_new(seq_t, len);
    seq_t *ways = mem_new(seq_t, len);
    if (!masks || !has || !coins || !res || !ways) {
        free(masks); free(has); free(coins);
        if (res) mem_free(res);
        if (ways) mem_free(ways);
        return;
    }
    masks[0] = 0;
    for (unsigned long long m = 1; m <= L; ++m) {
        unsigned long long t = m;
        int mk = 0;
        while (t > 0) {
            int d = (int)(t % 10);
            if (d) mk |= 1 << (d - 1);
            t /= 10;
        }
        masks[m] = mk;
        has[mk] = 1;
    }
    for (int mk = 1; mk < 512; ++mk) {
        if (!has[mk]) continue;
        int cc = 0;
        for (int d = 1; d <= 9; ++d) {
            if (!(mk & (1 << (d - 1)))) continue;
            unsigned long long v = (unsigned long long)d;
            while (v <= L) {
                coins[cc++] = v;
                v = v * 10 + (unsigned long long)d;
            }
        }
        for (size_t i = 0; i < len; ++i) ways[i] = (seq_t)0;
        ways[0] = (seq_t)1;
        for (int c = 0; c < cc; ++c) {
            size_t cv = (size_t)coins[c];
            for (size_t i = cv; i < len; ++i)
                ways[i] += ways[i - cv];
        }
        for (unsigned long long m = 1; m <= L; ++m)
            if (masks[m] == mk) res[m] = ways[m];
    }
    int cnt = 0;
    bool first = true;
    seq_t best = (seq_t)0;
    for (unsigned long long m = 1; m <= L && cnt < A131362_MAXREC; ++m) {
        if (first || res[m] > best) {
            best = res[m];
            first = false;
            A131362_recs[cnt++] = best;
        }
    }
    A131362_cnt = cnt;
    A131362_L = L;
    free(masks); free(has); free(coins);
    mem_free(res);
    mem_free(ways);
}

seq_t a(idx_t n)
{
    if (n < 1 || n > A131362_MAXREC) return (seq_t)0;
    unsigned long long L = A131362_L ? A131362_L : 128;
    while ((idx_t)A131362_cnt < n) {
        if (A131362_L) L = A131362_L * 2;
        if (L > (1ULL << 20)) return (seq_t)0;
        A131362_build(L);
        if (A131362_L != L) return (seq_t)0;
    }
    return A131362_recs[n - 1];
}
