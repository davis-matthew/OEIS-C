/*
 * A092932  Index of first occurrence of n in A092931, or 0 if n does not
 *          appear.
 * https://oeis.org/A092932
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with A092931(m) = n, or 0 if none found; found by
 *            incremental search over m (up to a fixed limit), memoized
 * Range:     u8 n <= 8, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A092932_LIMIT 200000ULL
#define A092932_CAP 20000ULL

static uint64_t A092932_m;

static uint64_t A092932_cnt;

static void A092932_dfs(uint64_t cur, uint64_t minf, uint64_t sum)
{
    if (cur >= minf && cur > 1) {
        if (A092932_m % (sum + cur) == 0) A092932_cnt++;
    }
    for (uint64_t f = minf; f * f <= cur; ++f) {
        if (cur % f == 0) A092932_dfs(cur / f, f, sum + f);
    }
}

static uint64_t A092932_count(uint64_t m)
{
    if (m <= 1) return 0;
    A092932_m = m;
    A092932_cnt = 0;
    A092932_dfs(m, 2, 0);
    return A092932_cnt;
}

static uint64_t A092932_first[A092932_CAP];
static uint64_t A092932_next = 1;

seq_t a(idx_t n)
{
    if (n >= A092932_CAP) return (seq_t)0;
    while (A092932_first[n] == 0 && A092932_next <= A092932_LIMIT) {
        uint64_t m = A092932_next++;
        uint64_t c = A092932_count(m);
        if (c < A092932_CAP && A092932_first[c] == 0) A092932_first[c] = m;
    }
    return (seq_t)A092932_first[n];
}
