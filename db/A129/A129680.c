/*
 * A129680  Distance sequence of A129676: A129676(n)-n.
 * https://oeis.org/A129680
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A129676(n) - n, where A129676 is the permutation built by
 *            simulating the odious-number swaps (A000069) on the identity
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static inline unsigned A129680_popcnt_u64(uint64_t x)
{
#if defined(__GNUC__) || defined(__clang__)
    return (unsigned)__builtin_popcountll(x);
#else
    unsigned c = 0;
    while (x) { x &= x - 1; ++c; }
    return c;
#endif
}

static void A129680_generate_odious(idx_t limit, idx_t *od)
{
    idx_t num = 1;
    idx_t count = 1;
    od[1] = num;
    while (count < limit)
    {
        ++num;
        if ((A129680_popcnt_u64(num) & 1u) != 0)
            od[++count] = num;
    }
}

static idx_t A129676_a(idx_t n)
{
    if (n == 0) return 0;

    const idx_t EXTRA = 64;
    idx_t M = n + EXTRA;

    idx_t *od = (idx_t *)malloc((M + 2) * sizeof(idx_t));
    if (!od) return 0;
    A129680_generate_odious(M + 1, od);

    idx_t *perm = (idx_t *)malloc((M + 1) * sizeof(idx_t));
    if (!perm) { free(od); return 0; }
    for (idx_t i = 1; i <= M; ++i) perm[i] = i;

    for (idx_t i = 1; i <= M; ++i)
    {
        idx_t g = od[i + 1] - od[i] - (idx_t)1;
        if (g > i - 1) g = i - 1;
        idx_t j = i - g;
        idx_t tmp = perm[i];
        perm[i] = perm[j];
        perm[j] = tmp;
    }

    idx_t result = perm[n];
    free(perm);
    free(od);
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t p = A129676_a(n);
    return (seq_t)p - (seq_t)n;
}
