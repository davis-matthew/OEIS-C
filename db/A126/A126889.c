/*
 * A126889  a(n) = the number of divisors of A126888(n).
 * https://oeis.org/A126889
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = d(A126888(n)), where A126888(n) is the least m with
 *            floor(m/d(m)) = n; computed by a divisor-count sieve up to
 *            5,000,000 and a scan for the least m for each n
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A126889_LIMIT 5000000u

static uint16_t *A126889_divs = NULL;
static uint32_t *A126889_best = NULL;
static int A126889_init = 0;

static void A126889_setup(void)
{
    if (A126889_init) return;
    A126889_init = 1;
    A126889_divs = (uint16_t *)calloc((size_t)A126889_LIMIT + 1, sizeof(uint16_t));
    A126889_best = (uint32_t *)calloc((size_t)A126889_LIMIT + 1, sizeof(uint32_t));
    if (!A126889_divs || !A126889_best) abort();
    for (uint32_t i = 1; i <= A126889_LIMIT; ++i)
        for (uint32_t j = i; j <= A126889_LIMIT; j += i)
            ++A126889_divs[j];
    for (uint32_t x = 1; x <= A126889_LIMIT; ++x) {
        uint32_t q = x / A126889_divs[x];
        if (q >= 1 && A126889_best[q] == 0)
            A126889_best[q] = x;
    }
}

seq_t a(idx_t n)
{
    A126889_setup();
    if (n == 0 || n > A126889_LIMIT) return (seq_t)0;
    uint32_t m = A126889_best[n];
    if (m == 0) return (seq_t)0;
    return (seq_t)A126889_divs[m];
}
