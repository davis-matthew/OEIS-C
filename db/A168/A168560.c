/*
 * A168560  Incorrect duplicate of A019446.
 * https://oeis.org/A168560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A019446(n) = n + 1 - a(a(n-1)), a(1) = 1, except a(10) =
 *            10 (this dead entry is an incorrect copy of A019446; its only
 *            difference is the erroneous term a(10) = 10 instead of 7)
 * Range:     i8 n <= 21, i16 n <= 21, i32 n <= 21, i64 n <= 21, i128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

/* cache of A019446 values held as native integers (values never exceed n) */
static uint64_t *A019446_cache = NULL;
static idx_t A019446_have = 0;   /* entries 0..A019446_have-1 are valid */
static idx_t A019446_cap = 0;

static uint64_t A019446_a(idx_t n)
{
    if (n == 0)
        return 0;
    if (n >= A019446_cap) {
        idx_t nc = A019446_cap ? A019446_cap : 16;
        while (nc <= n)
            nc *= 2;
        uint64_t *tmp = (uint64_t *)realloc(A019446_cache, (size_t)nc * sizeof(uint64_t));
        if (!tmp)
            exit(EXIT_FAILURE);
        A019446_cache = tmp;
        A019446_cap = nc;
    }
    if (A019446_have < 2) {
        A019446_cache[0] = 0;
        A019446_cache[1] = 1;
        A019446_have = 2;
    }
    for (idx_t i = A019446_have; i <= n; ++i)
        A019446_cache[i] = (uint64_t)i + 1 - A019446_cache[A019446_cache[i - 1]];
    if (n >= A019446_have)
        A019446_have = n + 1;
    return A019446_cache[n];
}

seq_t a(idx_t n)
{
    if (n == 10)
        return (seq_t)10;
    return (seq_t)A019446_a(n);
}
