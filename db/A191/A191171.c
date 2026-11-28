/*
 * A191171  Integers in (-1+A191123)/4; contains A191123 as a proper
 *          subsequence.
 * https://oeis.org/A191171
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: generate A191123 in increasing order (a(1)=1; if x is in
 *            it, so are 3x-1 and 4x+1), keep the terms x > 1 with x == 1 (mod
 *            4), and output (x-1)/4
 * Range:     u8 n <= 33, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *gen = NULL;     /* A191123 terms, increasing */
static size_t gen_len = 0, gen_cap = 0;
static size_t pi = 0, pj = 0;    /* pointers for 3x-1 and 4x+1 */

static uint64_t *res = NULL;     /* A191171 terms */
static size_t res_len = 0, res_cap = 0;

static void push_gen(uint64_t v) {
    if (gen_len == gen_cap) {
        gen_cap = gen_cap ? gen_cap * 2 : 1024;
        gen = (uint64_t *)realloc(gen, gen_cap * sizeof(uint64_t));
    }
    gen[gen_len++] = v;
}

static void push_res(uint64_t v) {
    if (res_len == res_cap) {
        res_cap = res_cap ? res_cap * 2 : 1024;
        res = (uint64_t *)realloc(res, res_cap * sizeof(uint64_t));
    }
    res[res_len++] = v;
}

static void step(void) {
    uint64_t c1 = 3 * gen[pi] - 1;
    uint64_t c2 = 4 * gen[pj] + 1;
    uint64_t v = c1 < c2 ? c1 : c2;
    if (c1 == v) pi++;
    if (c2 == v) pj++;
    push_gen(v);
    if (v > 1 && (v & 3) == 1) push_res((v - 1) / 4);
}

seq_t a(idx_t n) {
    if (gen_len == 0) push_gen(1);
    while (res_len < (size_t)n) step();
    return (seq_t)res[n - 1];
}
