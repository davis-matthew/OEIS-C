/*
 * A049530  pi(n) associated with A049529.
 * https://oeis.org/A049530
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, nonn
 * Formula:   a(n) = A000720(A049529(n)) = digit-factorial-sum of the n-th k
 *            with pi(k) = sum of factorials of digits of k; computed by a
 *            sieve search
 * Range:     u8 none, u16 n <= 9, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define A049530_MAXT 64

static uint32_t A049530_terms[A049530_MAXT];
static size_t A049530_cnt = 0;
static uint64_t A049530_limit = 0;

static void A049530_search(uint64_t limit)
{
    static const uint32_t f[10] = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880};
    uint8_t *comp = (uint8_t *)calloc((size_t)limit + 1, 1);
    if (!comp) return;
    comp[0] = comp[1] = 1;
    for (uint64_t i = 2; i * i <= limit; i++)
        if (!comp[i])
            for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
    A049530_cnt = 0;
    uint32_t pi = 0;
    for (uint64_t k = 2; k <= limit; k++) {
        if (!comp[k]) pi++;
        uint64_t x = k;
        uint32_t s = 0;
        while (x) { s += f[x % 10]; x /= 10; }
        if (s == pi && A049530_cnt < A049530_MAXT)
            A049530_terms[A049530_cnt++] = s;
    }
    free(comp);
    A049530_limit = limit;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A049530_limit == 0) A049530_search(16000000ULL);
    if (n > A049530_cnt && A049530_limit < 100000000ULL)
        A049530_search(100000000ULL);
    if (n > A049530_cnt) return 0;
    return (seq_t)A049530_terms[n - 1];
}
