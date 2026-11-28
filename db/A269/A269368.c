/*
 * A269368  a(n) = index of n in A269367 or 0 if n is not present in that
 *          sequence.
 * https://oeis.org/A269368
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = index of n in A269367 (A269367: a(1)=1; a(k+1) = least
 *            unused m with A091067(a(k))*A091067(m) having no two adjacent
 *            1's in binary); computed by running the greedy generation until
 *            n appears, 0 is never returned for n >= 1 if A269367 is a
 *            permutation
 * Range:     u8 n <= 126, u16 n <= 16382, u32 n <= 16382, u64 n <= 16382,
 *            u128 n <= 16382, big any n
 * Validated: full, pass, 16382 terms through n = 16382 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A269368_v = NULL;
static unsigned char *A269368_used = NULL;
static uint64_t *A269368_pos = NULL;
static uint64_t A269368_cap = 0, A269368_vn = 0, A269368_c = 2;
static uint64_t *A269368_res = NULL;
static uint64_t A269368_rcap = 0, A269368_rn = 0, A269368_low = 2;

static void A269368_ensure(uint64_t m)
{
    if (m >= A269368_cap) {
        uint64_t nc = A269368_cap ? A269368_cap : 1024;
        while (nc <= m) nc *= 2;
        A269368_v = (uint64_t *)realloc(A269368_v, nc * sizeof(uint64_t));
        A269368_pos = (uint64_t *)realloc(A269368_pos, nc * sizeof(uint64_t));
        A269368_used = (unsigned char *)realloc(A269368_used, nc);
        memset(A269368_used + A269368_cap, 0, nc - A269368_cap);
        memset(A269368_pos + A269368_cap, 0, (nc - A269368_cap) * sizeof(uint64_t));
        A269368_cap = nc;
    }
    while (A269368_vn < m) {
        uint64_t x = A269368_c++;
        while ((x & 1u) == 0) x >>= 1;
        if ((x & 3u) == 3u) {
            A269368_vn++;
            A269368_v[A269368_vn] = A269368_c - 1;
        }
    }
}

static void A269368_init(void)
{
    A269368_rcap = 1024;
    A269368_res = (uint64_t *)malloc(A269368_rcap * sizeof(uint64_t));
    A269368_ensure(2);
    A269368_res[1] = 1;
    A269368_used[1] = 1;
    A269368_pos[1] = 1;
    A269368_rn = 1;
    A269368_low = 2;
}

static void A269368_step(void)
{
    if (A269368_rn + 1 >= A269368_rcap) {
        A269368_rcap *= 2;
        A269368_res = (uint64_t *)realloc(A269368_res, A269368_rcap * sizeof(uint64_t));
    }
    uint64_t cur = A269368_res[A269368_rn];
    A269368_ensure(cur);
    uint64_t vc = A269368_v[cur];
    uint64_t m = A269368_low;
    for (;; m++) {
        A269368_ensure(m);
        if (A269368_used[m]) continue;
        uint64_t p = vc * A269368_v[m];
        if ((p & (p >> 1)) == 0) break;
    }
    A269368_used[m] = 1;
    A269368_res[++A269368_rn] = m;
    A269368_pos[m] = A269368_rn;
    while (1) {
        A269368_ensure(A269368_low);
        if (!A269368_used[A269368_low]) break;
        A269368_low++;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A269368_rn == 0) A269368_init();
    A269368_ensure((uint64_t)n);
    while (!A269368_used[(uint64_t)n]) A269368_step();
    return (seq_t)A269368_pos[(uint64_t)n];
}
