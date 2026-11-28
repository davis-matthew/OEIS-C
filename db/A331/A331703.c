/*
 * A331703  Index of first occurrence of n in A328294, or 0 if n never
 *          appears.
 * https://oeis.org/A331703
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A328294(k) = n, or 0 if none found; computed
 *            by simulating A328294 (Van Eck-like rule) for a fixed number of
 *            terms and recording the first occurrence of each value
 * Range:     u8 n <= 42, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A331703_LIM 1000000u

static uint32_t *A331703_first = NULL;

static void A331703_init(void)
{
    uint32_t L = A331703_LIM;
    uint32_t *last = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    uint32_t *prev = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    uint32_t *first = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    if (!last || !prev || !first) abort();
    uint32_t cur = 0;
    for (uint32_t i = 1; i <= L; ++i) {
        uint32_t val;
        if (i == 1) val = 1;
        else if (i == 2) val = 2;
        else {
            uint32_t pp = i - 1;
            uint32_t d;
            if (prev[cur] != 0) {
                d = pp - prev[cur];
            } else {
                uint32_t s = cur;
                if (s > 0) --s;
                while (s > 0 && last[s] == 0) --s;
                d = pp - last[s];
            }
            val = d;
        }
        if (val <= L) {
            prev[val] = last[val];
            last[val] = i;
            if (first[val] == 0) first[val] = i;
        }
        cur = val;
        if (cur > L) break;
    }
    free(last);
    free(prev);
    A331703_first = first;
}

seq_t a(idx_t n)
{
    if (!A331703_first) A331703_init();
    if (n == 0 || n > (idx_t)A331703_LIM) return (seq_t)0;
    return (seq_t)A331703_first[(size_t)n];
}
