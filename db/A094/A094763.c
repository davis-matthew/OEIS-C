/*
 * A094763  Trajectory of 2 under repeated application of the map n -> n +
 *          square excess of n.
 * https://oeis.org/A094763
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 16, u16 n <= 253, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   ipow_i32, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Recurrence: a(0)=2; for n>0, a(n)=a(n-1)+a(n-1)-floor(sqrt(a(n-1)))^2  */
#include <stdlib.h>
#include <assert.h>
#include <stdint.h>
#include "../utils/ipow_i32.h"
#include "../utils/mem.h"

/* Floor square root by binary search */
static inline seq_t floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

seq_t a(idx_t n)
{
    /* static cache of computed terms */
    static seq_t *cache   = NULL;  /* sequence values */
    static size_t cap     = 0;     /* allocated capacity */
    static idx_t  mx      = 0;     /* highest index computed */

    /* already computed? */
    if (n <= mx && cache != NULL)
        return cache[n];

    /* On first call we need to allocate and initialise a(0)=2 */
    if (cache == NULL) {
        size_t init_cap = (size_t)(n + 1);
        if (init_cap < 1)
            init_cap = 1;
        cache = mem_new(seq_t, init_cap);
        assert(cache != NULL);
        cache[0] = (seq_t)2;
        mx = 0;
        cap = init_cap;
    }
    else if (n + 1 > cap) {        /* grow cache if necessary */
        size_t new_cap = (size_t)(n + 1);
        seq_t *tmp = mem_resize(seq_t, cache, new_cap);
        assert(tmp != NULL);
        cache = tmp;
        cap = new_cap;
    }

    /* grow from mx+1 up to n */
    seq_t value = cache[mx];
    for (idx_t i = mx + 1; i <= n; ++i) {
        seq_t sqrt_floor = floor_sqrt(value);    /* floor(sqrt(value)) */
        seq_t sq = sqrt_floor * sqrt_floor;      /* its square */
        value = value + (value - sq);            /* square excess addition */
        cache[i] = value;
    }
    mx = n;
    return cache[n];
}
