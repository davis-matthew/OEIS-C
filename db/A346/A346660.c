/*
 * A346660  Number of cyclic patterns of length n that avoid the vincular
 *          pattern 23-1-4.
 * https://oeis.org/A346660
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n-2} binomial(n-2,i) * A092920(i) for n >= 2;
 *            a(0) = a(1) = 1
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 19, u64 n <= 30, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A092920_a(idx_t n)
{
    static idx_t   computed = 0;
    static seq_t * cache    = NULL;
    static seq_t * cur      = NULL;
    static seq_t * next     = NULL;
    static size_t alloc    = 0;

    if (cache == NULL) {
        alloc = (size_t)n + 2;
        cache = mem_new(seq_t, alloc);
        cur   = mem_new(seq_t, alloc);
        next  = mem_new(seq_t, alloc);
        mem_set(cache, 0, alloc * sizeof(seq_t));
        mem_set(cur, 0, alloc * sizeof(seq_t));
        mem_set(next, 0, alloc * sizeof(seq_t));
        cache[0] = (seq_t)1;
        cur[0]   = (seq_t)1;
        computed = 0;
    } else if ((size_t)n + 1 > alloc) {
        size_t newsize = (size_t)n + 2;
        seq_t *nc = mem_resize(seq_t, cache, newsize);
        seq_t *nr = mem_resize(seq_t, cur, newsize);
        seq_t *nn = mem_resize(seq_t, next, newsize);
        cache = nc; cur = nr; next = nn;
        mem_set(cache + alloc, 0, (newsize - alloc) * sizeof(seq_t));
        mem_set(cur   + alloc, 0, (newsize - alloc) * sizeof(seq_t));
        mem_set(next  + alloc, 0, (newsize - alloc) * sizeof(seq_t));
        alloc = newsize;
    }

    if (n <= computed)
        return cache[n];

    for (idx_t step = computed; step < n; ++step) {
        size_t len = (size_t)(step + 1);
        next[0] = cur[0];
        if (len > 1)
            next[0] += cur[1];
        for (size_t i = 1; i < len; ++i) {
            seq_t diag = (i == 1 ? (seq_t)1 : (seq_t)i);
            seq_t val  = cur[i - 1] + diag * cur[i];
            if (i + 1 < len)
                val += cur[i + 1];
            next[i] = val;
        }
        next[len] = cur[len - 1];
        seq_t *tmp = cur; cur = next; next = tmp;
        cache[step + 1] = cur[0];
    }

    computed = n;
    return cache[n];
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)1;

    size_t m = (size_t)(n - 2);
    /* make sure the A092920 cache is large enough up front */
    (void)A092920_a((idx_t)m);

    seq_t *row = mem_new(seq_t, m + 1);
    mem_set(row, 0, (m + 1) * sizeof(seq_t));
    row[0] = (seq_t)1;
    /* build Pascal row m using additions only */
    for (size_t r = 1; r <= m; ++r) {
        for (size_t k = r; k >= 1; --k)
            row[k] += row[k - 1];
    }

    seq_t sum = (seq_t)0;
    for (size_t i = 0; i <= m; ++i)
        sum += row[i] * A092920_a((idx_t)i);

    mem_free(row);
    return sum;
}
