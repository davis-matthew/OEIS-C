/*
 * A020953  Least k such that A020951(k) = n.
 * https://oeis.org/A020953
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A020951(k) = n, where A020951(0)=1,
 *            A020951(1)=0, A020951(2m)=A020951(m)+A020951(m-1),
 *            A020951(2m+1)=A020951(m); computed by search with a doubling
 *            limit
 * Range:     u8 n <= 13, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A020953_first = NULL;   /* first[v] = least k with f(k)=v, or UINT64_MAX */
static uint64_t A020953_size = 0;
static uint64_t A020953_limit = 0;

static void A020953_build(uint64_t L)
{
    uint32_t *f = (uint32_t *)malloc((size_t)(L + 1) * sizeof(uint32_t));
    if (f == NULL) return;
    uint32_t maxf = 0;
    for (uint64_t i = 0; i <= L; ++i) {
        if (i == 0) f[0] = 1;
        else if (i == 1) f[1] = 0;
        else if (i & 1) f[i] = f[(i - 1) >> 1];
        else f[i] = f[i >> 1] + f[(i >> 1) - 1];
        if (f[i] > maxf) maxf = f[i];
    }
    uint64_t *t = (uint64_t *)malloc(((size_t)maxf + 1) * sizeof(uint64_t));
    if (t == NULL) { free(f); return; }
    for (uint64_t v = 0; v <= maxf; ++v) t[v] = UINT64_MAX;
    for (uint64_t i = 0; i <= L; ++i) {
        if (t[f[i]] == UINT64_MAX) t[f[i]] = i;
    }
    free(f);
    free(A020953_first);
    A020953_first = t;
    A020953_size = (uint64_t)maxf + 1;
    A020953_limit = L;
}

seq_t a(idx_t n)
{
    uint64_t L = A020953_limit ? A020953_limit : 1024;
    for (;;) {
        if (A020953_first != NULL && n < A020953_size &&
            A020953_first[n] != UINT64_MAX)
            return (seq_t)A020953_first[n];
        if (A020953_first != NULL) L = A020953_limit * 2;
        A020953_build(L);
        if (A020953_first == NULL) return 0;
    }
}
