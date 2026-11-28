/*
 * A189936  Odd numbers in A076763.
 * https://oeis.org/A189936
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd k such that omega(k-1) < omega(k) > omega(k+1);
 *            computed by a doubling omega sieve and scan
 * Range:     u8 n <= 4, u16 n <= 2026, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *oa_list = NULL;
static size_t oa_cnt = 0;
static size_t oa_cap = 0;
static uint64_t oa_lim = 0;

static void oa_build(uint64_t L)
{
    uint8_t *om = (uint8_t *)calloc((size_t)L + 2, 1);
    if (!om) exit(1);
    for (uint64_t p = 2; p <= L + 1; ++p) {
        if (om[p] == 0) {
            for (uint64_t j = p; j <= L + 1; j += p) om[j]++;
        }
    }
    oa_cnt = 0;
    for (uint64_t i = 3; i <= L; i += 2) {
        if (om[i - 1] < om[i] && om[i] > om[i + 1]) {
            if (oa_cnt >= oa_cap) {
                oa_cap = oa_cap ? oa_cap * 2 : 256;
                oa_list = (uint64_t *)realloc(oa_list, oa_cap * sizeof(uint64_t));
                if (!oa_list) exit(1);
            }
            oa_list[oa_cnt++] = i;
        }
    }
    free(om);
    oa_lim = L;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t L = oa_lim ? oa_lim : 4096;
    while (oa_lim == 0 || oa_cnt < (size_t)n) {
        if (oa_lim != 0) L = oa_lim * 2;
        oa_build(L);
    }
    return (seq_t)oa_list[n - 1];
}
