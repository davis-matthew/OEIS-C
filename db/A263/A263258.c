/*
 * A263258  a(n) = A049820(A263257(n)).
 * https://oeis.org/A263258
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A049820(A263257(n)) = A263257(n) - d(A263257(n)); A263257
 *            is computed by a sieve over the tree k -> k - d(k): the trunk
 *            follows the child with the largest subtree, then the least k at
 *            each distance from the trunk is recorded
 * Range:     u8 n <= 32, u16 n <= 1528, u32 n <= 1835, u64 n <= 1835,
 *            u128 n <= 1835, big any n
 * Validated: full, pass, 1835 terms through n = 1835 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A263258_N 300000u

static uint32_t *A263258_res = 0;

static void A263258_init(void)
{
    uint32_t N = A263258_N, i, j, t;
    uint32_t *d = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t *cnt = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    uint32_t *best = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    unsigned char *tr = (unsigned char *)calloc(N + 1, 1);
    uint32_t *dist = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t *first = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    uint32_t *res = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));

    for (i = 1; i <= N; i++)
        for (j = i; j <= N; j += i) d[j]++;
    for (i = 0; i <= N; i++) { cnt[i] = 1; first[i] = 0xFFFFFFFFu; }

    for (i = N; i >= 1; i--) {
        uint32_t p = i - d[i];
        cnt[p] += cnt[i];
        if (best[p] == 0 || cnt[i] > cnt[best[p]]) best[p] = i;
    }
    t = 0;
    for (;;) {
        tr[t] = 1;
        if (best[t] == 0) break;
        t = best[t];
    }
    dist[0] = 0;
    first[0] = 0;
    for (i = 1; i <= N; i++) {
        if (tr[i]) dist[i] = 0;
        else dist[i] = dist[i - d[i]] + 1;
        if (first[dist[i]] == 0xFFFFFFFFu) first[dist[i]] = i;
    }
    for (i = 0; i <= N; i++) {
        if (first[i] == 0xFFFFFFFFu) res[i] = 0xFFFFFFFFu;
        else if (first[i] == 0) res[i] = 0;
        else res[i] = first[i] - d[first[i]];
    }
    free(d); free(cnt); free(best); free(tr); free(dist); free(first);
    A263258_res = res;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (!A263258_res) A263258_init();
    if (n > A263258_N) return 0;
    if (A263258_res[n] == 0xFFFFFFFFu) return 0;
    return (seq_t)A263258_res[n];
}
