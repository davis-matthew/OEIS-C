/*
 * A026373  a(n) = sum of the numbers between the two n's in A026370.
 * https://oeis.org/A026373
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=p+1..q-1} A026370(i), where p<q are the two
 *            positions of n in A026370 (A026370 simulated; prefix sums)
 * Range:     u8 n <= 7, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t *A026373_sched = NULL;
static uint64_t *A026373_first = NULL;
static uint64_t *A026373_second = NULL;
static seq_t *A026373_pre = NULL;
static size_t A026373_cap = 0;
static size_t A026373_len = 0;
static uint64_t A026373_nm = 1;

static void A026373_ensure(size_t need)
{
    if (need < A026373_cap) return;
    size_t nc = A026373_cap * 2 + 256;
    if (nc <= need) nc = need + 256;
    A026373_sched = (uint64_t *)realloc(A026373_sched, nc * sizeof(uint64_t));
    A026373_first = (uint64_t *)realloc(A026373_first, nc * sizeof(uint64_t));
    A026373_second = (uint64_t *)realloc(A026373_second, nc * sizeof(uint64_t));
    memset(A026373_sched + A026373_cap, 0, (nc - A026373_cap) * sizeof(uint64_t));
    memset(A026373_first + A026373_cap, 0, (nc - A026373_cap) * sizeof(uint64_t));
    memset(A026373_second + A026373_cap, 0, (nc - A026373_cap) * sizeof(uint64_t));
    if (A026373_pre == NULL)
        A026373_pre = mem_new(seq_t, nc);
    else
        A026373_pre = mem_resize(seq_t, A026373_pre, nc);
    A026373_cap = nc;
}

static void A026373_step(void)
{
    size_t idx = A026373_len + 1;
    A026373_ensure(idx + 2);
    uint64_t val = A026373_sched[idx] ? A026373_sched[idx] : A026373_nm;
    A026373_ensure((size_t)val + 2 * idx + 2);
    if (A026373_first[val] == 0) {
        A026373_first[val] = idx;
        size_t target = (size_t)val + 2 * idx + 1;
        if (A026373_sched[target] == 0) A026373_sched[target] = val;
    } else if (A026373_second[val] == 0) {
        A026373_second[val] = idx;
    }
    A026373_pre[idx] = A026373_pre[idx - 1] + (seq_t)val;
    A026373_len = idx;
    while (A026373_first[A026373_nm] != 0) {
        A026373_nm++;
        A026373_ensure((size_t)A026373_nm + 2);
    }
}

seq_t a(idx_t n)
{
    if (A026373_cap == 0) {
        A026373_ensure(255);
        A026373_pre[0] = 0;
    }
    A026373_ensure((size_t)n + 2);
    while (A026373_second[n] == 0)
        A026373_step();
    size_t p = (size_t)A026373_first[n];
    size_t q = (size_t)A026373_second[n];
    return A026373_pre[q - 1] - A026373_pre[p];
}
