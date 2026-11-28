/*
 * A219654  Run lengths in A219652.
 * https://oeis.org/A219654
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A219653(n+1) - A219653(n), where A219653(k) = least i
 *            with A219652(i) = k (found by incremental scan)
 * Range:     u8 n <= 10080, u16 n <= 10080, u32 n <= 10080, u64 n <= 10080,
 *            u128 n <= 10080, big any n
 * Validated: full, pass, 10081 terms through n = 10080 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A219654_UNSET ((idx_t)~(idx_t)0)

static uint32_t *A219654_f = NULL;
static idx_t *A219654_first = NULL;
static idx_t A219654_cnt = 0, A219654_cap = 0;

static idx_t A219654_fds(idx_t v)
{
    idx_t sum = 0, i = 1;
    while (v > 0) {
        idx_t div = i + 1;
        sum += v % div;
        v /= div;
        ++i;
    }
    return sum;
}

static void A219654_grow(void)
{
    idx_t oldcap = A219654_cap;
    idx_t newcap = oldcap ? oldcap * 2 : 1024;
    A219654_f = (uint32_t *)realloc(A219654_f, (size_t)newcap * sizeof(uint32_t));
    A219654_first = (idx_t *)realloc(A219654_first, (size_t)newcap * sizeof(idx_t));
    for (idx_t k = oldcap; k < newcap; k++) A219654_first[k] = A219654_UNSET;
    A219654_cap = newcap;
}

seq_t a(idx_t n)
{
    for (;;) {
        if (n + 1 < A219654_cap && A219654_first[n + 1] != A219654_UNSET)
            return (seq_t)(A219654_first[n + 1] - A219654_first[n]);
        idx_t i = A219654_cnt;
        if (i >= A219654_cap) A219654_grow();
        uint32_t f = 0;
        if (i > 0) f = 1 + A219654_f[i - A219654_fds(i)];
        A219654_f[i] = f;
        if (A219654_first[f] == A219654_UNSET) A219654_first[f] = i;
        A219654_cnt++;
    }
}
