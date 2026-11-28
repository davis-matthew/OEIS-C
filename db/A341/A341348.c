/*
 * A341348  Runlengths of A341346.
 * https://oeis.org/A341348
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th run of consecutive equal terms in
 *            A341346, where A341346(k) = A048673(2k-1) mod 3 (computed by
 *            scanning A341346 and memoizing run lengths)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

static int A341346_val(uint64_t n)
{
    uint64_t m = (uint64_t)2 * n - 1;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    uint64_t P = 1;

    if (m > 1)
        factor_u64(m, primes, exps, &cnt);

    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(primes[i]) % 3;
        for (uint64_t k = 0; k < exps[i]; ++k)
            P = (P * np) % 3;
    }
    return (int)((2 * (P + 1)) % 3);
}

static uint32_t *A341348_runs = NULL;
static size_t A341348_cnt = 0;
static size_t A341348_cap = 0;
static uint64_t A341348_pos = 1;
static int A341348_cur = -1;
static uint32_t A341348_len = 0;

seq_t a(idx_t n)
{
    size_t want = (size_t)n;
    while (A341348_cnt < want) {
        int v = A341346_val(A341348_pos++);
        if (A341348_len == 0) {
            A341348_cur = v;
            A341348_len = 1;
        } else if (v == A341348_cur) {
            A341348_len++;
        } else {
            if (A341348_cnt == A341348_cap) {
                size_t nc = A341348_cap ? A341348_cap * 2 : 1024;
                A341348_runs = (uint32_t *)realloc(A341348_runs, nc * sizeof(uint32_t));
                A341348_cap = nc;
            }
            A341348_runs[A341348_cnt++] = A341348_len;
            A341348_cur = v;
            A341348_len = 1;
        }
    }
    return (seq_t)A341348_runs[want - 1];
}
