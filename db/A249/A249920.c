/*
 * A249920  Inverse permutation to A055266.
 * https://oeis.org/A249920
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A055266(k) = n; A055266 is built greedily
 *            (smallest unused k with A055266(j)+k not prime), generated until
 *            n appears
 * Range:     u8 n <= 254, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static uint64_t *pos_arr = NULL;   /* pos_arr[v] = index of v in A055266, 0 if not yet placed */
static size_t pos_cap = 0;
static uint64_t gen_len = 0;
static uint64_t gen_last = 0;
static uint64_t gen_minun = 1;

static void inv_ensure(uint64_t idx)
{
    if (idx < pos_cap) return;
    size_t nc = pos_cap ? pos_cap * 2 : 1024;
    while (nc <= idx) nc *= 2;
    uint64_t *t = (uint64_t *)realloc(pos_arr, nc * sizeof(uint64_t));
    if (!t) abort();
    memset(t + pos_cap, 0, (nc - pos_cap) * sizeof(uint64_t));
    pos_arr = t;
    pos_cap = nc;
}

static void inv_step(void)
{
    uint64_t c = gen_minun;
    for (;;) {
        inv_ensure(c);
        if (pos_arr[c] == 0 && (gen_last == 0 || !is_prime_u64(gen_last + c)))
            break;
        c++;
    }
    gen_len++;
    pos_arr[c] = gen_len;
    gen_last = c;
    while (true) {
        inv_ensure(gen_minun);
        if (pos_arr[gen_minun] == 0) break;
        gen_minun++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    inv_ensure((uint64_t)n);
    while (pos_arr[(uint64_t)n] == 0) {
        inv_step();
        inv_ensure((uint64_t)n);
    }
    return (seq_t)pos_arr[(uint64_t)n];
}
