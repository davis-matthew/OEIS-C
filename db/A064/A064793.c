/*
 * A064793  Lengths of the finite cycles in the permutation defined by
 *          A064413.
 * https://oeis.org/A064793
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th finite cycle (ordered by smallest
 *            element) of the permutation k -> A064413(k); computed by
 *            generating the EKG sequence with a sieve and walking the cycles
 * Range:     u8 n <= 13, u16 n <= 13, u32 n <= 13, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define A064793_N 1000000u
#define A064793_V (4u * A064793_N + 16u)

static uint32_t *A064793_lens = NULL;
static size_t A064793_cnt = 0;
static bool A064793_ready = false;

static void A064793_init(void)
{
    uint32_t N = A064793_N, V = A064793_V;
    uint32_t *spf = (uint32_t *)calloc(V + 1, sizeof(uint32_t));
    uint32_t *ptr = (uint32_t *)calloc(V + 1, sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc(V + 1, 1);
    uint32_t *perm = (uint32_t *)calloc(N + 2, sizeof(uint32_t));
    unsigned char *vis = (unsigned char *)calloc(N + 2, 1);
    A064793_lens = (uint32_t *)malloc(sizeof(uint32_t) * (N / 2 + 16));
    if (!spf || !ptr || !used || !perm || !vis || !A064793_lens) exit(1);

    for (uint32_t i = 2; i <= V; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= V; j += i)
                if (spf[j] == 0) spf[j] = i;
            ptr[i] = i;
        }
    }

    perm[1] = 1; perm[2] = 2;
    used[1] = used[2] = 1;
    for (uint32_t k = 3; k <= N; k++) {
        uint32_t prev = perm[k - 1];
        uint32_t x = prev, best = UINT32_MAX;
        while (x > 1) {
            uint32_t p = spf[x];
            while (x % p == 0) x /= p;
            uint32_t c = ptr[p];
            while (c <= V && used[c]) c += p;
            ptr[p] = c;
            if (c < best) best = c;
        }
        if (best > V) exit(1);
        used[best] = 1;
        perm[k] = best;
    }

    for (uint32_t m = 1; m <= N; m++) {
        if (vis[m]) continue;
        uint32_t x = m, len = 0;
        bool fin = false;
        for (;;) {
            if (x <= N) vis[x] = 1;
            else break;
            x = perm[x];
            len++;
            if (x == m) { fin = true; break; }
            if (x > N) break;
        }
        if (fin) A064793_lens[A064793_cnt++] = len;
    }

    free(spf); free(ptr); free(used); free(perm); free(vis);
    A064793_ready = true;
}

seq_t a(idx_t n)
{
    if (!A064793_ready) A064793_init();
    if (n == 0 || (size_t)n > A064793_cnt) return (seq_t)0;
    return (seq_t)A064793_lens[n - 1];
}
