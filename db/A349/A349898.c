/*
 * A349898  Numbers that appear in A349194.
 * https://oeis.org/A349898
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th smallest value of A349194, found by search: a value
 *            v is in the sequence iff v = 1 or v = s_1*s_2*...*s_k with 2 <=
 *            s_1 <= 10, s_i <= s_{i+1} <= s_i + 9 (prefix sums of digits;
 *            leading 1s and 0 digits contribute free factors of 1 or
 *            repeats). The limit is doubled until n terms are found
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A349898_mark;
static uint64_t *A349898_list;
static uint64_t A349898_cnt = 0;
static uint64_t A349898_L = 0;

static void A349898_dfs(uint64_t p, uint64_t s, uint64_t L)
{
    for (uint64_t t = s; t <= s + 9; t++) {
        if (p > L / t) break;
        uint64_t q = p * t;
        A349898_mark[q] = 1;
        A349898_dfs(q, t, L);
    }
}

static void A349898_build(uint64_t L)
{
    free(A349898_mark);
    free(A349898_list);
    A349898_mark = (unsigned char *)calloc((size_t)L + 1, 1);
    A349898_mark[1] = 1;
    for (uint64_t s = 2; s <= 10 && s <= L; s++) {
        A349898_mark[s] = 1;
        A349898_dfs(s, s, L);
    }
    uint64_t c = 0;
    for (uint64_t v = 1; v <= L; v++)
        if (A349898_mark[v]) c++;
    A349898_list = (uint64_t *)malloc((size_t)(c + 1) * sizeof(uint64_t));
    uint64_t k = 0;
    for (uint64_t v = 1; v <= L; v++)
        if (A349898_mark[v]) A349898_list[k++] = v;
    A349898_cnt = c;
    A349898_L = L;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A349898_cnt < (uint64_t)n) {
        uint64_t L = A349898_L ? A349898_L * 2 : 1024;
        A349898_build(L);
    }
    return (seq_t)A349898_list[n - 1];
}
