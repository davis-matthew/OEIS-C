/*
 * A022302  Least k such that first k terms of A022300 contain n more 1's than
 *          2's.
 * https://oeis.org/A022302
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the first k terms of A022300 contain
 *            n+1... i.e. (#1's - #2's) = n+1 for the first time; computed by
 *            generating A022300 (runs alternate 1,2; run lengths are the
 *            sequence itself) and tracking the running difference (search)
 * Range:     u8 n <= 7, u16 n <= 19, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint8_t *s_bits = NULL;   /* bit i set => term i+1 equals 2 */
static uint64_t s_bits_cap = 0;  /* capacity in terms */
static uint64_t s_len = 0;       /* terms generated */
static uint64_t s_run = 1;       /* next run number */
static long long s_diff = 0;
static long long s_maxd = 0;
static uint64_t *s_res = NULL;
static uint64_t s_res_cap = 0;

static void A022302_push(int v)
{
    if (s_len >= s_bits_cap) {
        uint64_t nc = s_bits_cap ? s_bits_cap * 2 : 1024;
        uint8_t *t = (uint8_t *)realloc(s_bits, (size_t)(nc / 8 + 1));
        if (!t) abort();
        s_bits = t;
        s_bits_cap = nc;
    }
    {
        uint64_t i = s_len;
        if (v == 2) s_bits[i >> 3] |= (uint8_t)(1u << (i & 7));
        else s_bits[i >> 3] &= (uint8_t)~(1u << (i & 7));
    }
    s_len++;
    if (v == 1) s_diff++; else s_diff--;
    if (s_diff > s_maxd) {
        s_maxd = s_diff;
        if ((uint64_t)s_maxd > s_res_cap) {
            uint64_t nc = s_res_cap ? s_res_cap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(s_res, (size_t)(nc * sizeof(uint64_t)));
            if (!t) abort();
            s_res = t;
            s_res_cap = nc;
        }
        s_res[s_maxd - 1] = s_len;
    }
}

seq_t a(idx_t n)
{
    while (s_maxd < (long long)n + 1) {
        int v = (s_run & 1) ? 1 : 2;
        int len;
        if (s_run == 1) len = 2;
        else if (s_run == 2) len = 1;
        else {
            uint64_t i = s_run - 3;
            len = ((s_bits[i >> 3] >> (i & 7)) & 1) ? 2 : 1;
        }
        for (int j = 0; j < len; j++) A022302_push(v);
        s_run++;
    }
    return (seq_t)s_res[n];
}
