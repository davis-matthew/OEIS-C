/*
 * A028398  When map in A006368 is iterated, all numbers fall into cycles;
 *          order cycles by smallest entry; a(n) is smallest entry in n-th
 *          cycle (some cycles are infinite).
 * https://oeis.org/A028398
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest entry of the n-th cycle (ordered by least
 *            element) of the permutation A006368. Computed by search: x is a
 *            cycle minimum if iterating the map forward and its inverse (a
 *            bounded number of steps) never reaches a value below x; orbits
 *            that keep growing are treated as infinite cycles
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A028398_fwd(seq_t x)
{
    if ((x & 1) == 0) return (x / 2) * 3;
    return (x / 4) * 3 + ((x & 3) * 3 + 2) / 4;
}

static seq_t A028398_bwd(seq_t m)
{
    seq_t r = m % 3;
    if (r == 0) return (m / 3) * 2;
    if (r == 1) return ((m - 1) / 3) * 4 + 1;
    return ((m + 1) / 3) * 4 - 1;
}

static int A028398_is_min(seq_t x)
{
    const int LIMIT = 4000;
    seq_t cur = x;
    int i;
    for (i = 0; i < LIMIT; i++) {
        cur = A028398_fwd(cur);
        if (cur == x) return 1;
        if (cur < x) return 0;
        if (cur / 1000000 > x) break;
    }
    cur = x;
    for (i = 0; i < LIMIT; i++) {
        cur = A028398_bwd(cur);
        if (cur == x) return 1;
        if (cur < x) return 0;
        if (cur / 1000000 > x) break;
    }
    return 1;
}

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static idx_t len = 0;
    static idx_t cap = 0;
    static seq_t next_x = 0;

    if (cache == NULL) {
        cap = 64;
        cache = mem_new(seq_t, cap);
        if (cache == NULL) return (seq_t)0;
        len = 0;
        next_x = 0;
    }
    while (len <= n) {
        if (len >= cap) {
            idx_t nc = cap * 2;
            seq_t *tmp = mem_resize(seq_t, cache, nc);
            if (tmp == NULL) return (seq_t)0;
            cache = tmp;
            cap = nc;
        }
        while (!A028398_is_min(next_x)) next_x++;
        cache[len++] = next_x;
        next_x++;
    }
    return cache[n];
}
