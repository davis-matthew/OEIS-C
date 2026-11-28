/*
 * A066996  Numbers k such that Sum_{i=2..k} 1/A001221(i) is an integer.
 * https://oeis.org/A066996
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 2 with Sum_{i=2..k} 1/omega(i) an integer;
 *            computed by sieving omega and summing exactly scaled by
 *            lcm(1..15)
 * Range:     u8 n <= 41, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A066996_terms = 0;
static size_t A066996_cnt = 0;
static size_t A066996_cap = 0;
static uint64_t A066996_limit = 0;

static void A066996_build(uint64_t limit)
{
    const uint64_t L = 360360ULL; /* lcm(1..15); omega <= 15 for 64-bit values */
    uint8_t *om = (uint8_t *)calloc((size_t)limit + 1, 1);
    if (!om) return;
    for (uint64_t p = 2; p <= limit; p++) {
        if (om[p] == 0) {
            for (uint64_t m = p; m <= limit; m += p)
                om[m]++;
        }
    }
    A066996_cnt = 0;
    uint64_t sum = 0;
    for (uint64_t i = 2; i <= limit; i++) {
        sum += L / om[i];
        if (sum % L == 0) {
            if (A066996_cnt == A066996_cap) {
                A066996_cap = A066996_cap ? A066996_cap * 2 : 1024;
                A066996_terms = (uint64_t *)realloc(A066996_terms, A066996_cap * sizeof(uint64_t));
            }
            A066996_terms[A066996_cnt++] = i;
        }
    }
    A066996_limit = limit;
    free(om);
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A066996_cnt < (size_t)n) {
        uint64_t nl = A066996_limit ? A066996_limit * 2 : 4096;
        A066996_build(nl);
        if (A066996_limit != nl) return 0;
    }
    return (seq_t)A066996_terms[n - 1];
}
