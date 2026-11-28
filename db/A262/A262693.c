/*
 * A262693  Characteristic function for A259934.
 * https://oeis.org/A262693
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if n lies on the infinite backward chain s with
 *            A049820(s(k)) = s(k-1) (A259934), else 0; computed by a divisor
 *            sieve and marking which m have an infinite ancestry within a
 *            finite window
 * Range:     u8 n <= 65538, u16 n <= 65538, u32 n <= 65538, u64 n <= 65538,
 *            u128 n <= 65538, big any n
 * Validated: full, pass, 65539 terms through n = 65538 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A262693_alive = 0;
static uint64_t A262693_valid = 0; /* n values <= this are correct */

static void A262693_build(uint64_t n)
{
    uint64_t L = 2 * n + 4000;
    uint64_t top = L - 2000;
    uint32_t *d = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
    unsigned char *has = (unsigned char *)calloc((size_t)(L + 1), 1);
    unsigned char *alive = (unsigned char *)calloc((size_t)(L + 1), 1);
    uint64_t i, j, m;
    for (i = 1; i <= L; i++)
        for (j = i; j <= L; j += i) d[j]++;
    for (m = L; m >= 1; m--) {
        unsigned char al = (m > top) || has[m];
        alive[m] = al;
        if (al) has[m - d[m]] = 1;
    }
    alive[0] = has[0];
    free(d);
    free(has);
    if (A262693_alive) free(A262693_alive);
    A262693_alive = alive;
    A262693_valid = n;
}

seq_t a(idx_t n)
{
    if (!A262693_alive || (uint64_t)n > A262693_valid) {
        uint64_t t = (uint64_t)n;
        if (t < 2 * A262693_valid) t = 2 * A262693_valid;
        if (t < 10000) t = 10000;
        A262693_build(t);
    }
    return (seq_t)A262693_alive[(uint64_t)n];
}
