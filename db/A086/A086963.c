/*
 * A086963  a(A086957(n))=A086959(n), a(A086958(n))=A086958(n),
 *          a(A086959(n))=A086957(n), see A086956.
 * https://oeis.org/A086963
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   involution on indices; with v = A086956(n) and n the k-th
 *            occurrence of v in A086956, a(n) = the (4-k)-th occurrence of v
 *            (k=1<->3, k=2 fixed). Computed by simulating A086956
 * Range:     u8 n <= 34, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static uint64_t *A086963_val = NULL;
static uint8_t *A086963_rank = NULL;
static uint32_t *A086963_cnt = NULL;
static uint64_t *A086963_first = NULL;
static uint64_t *A086963_third = NULL;
static uint64_t A086963_cap = 0;
static uint64_t A086963_len = 0;

static void A086963_grow(uint64_t need)
{
    if (need <= A086963_cap) return;
    uint64_t nc = A086963_cap ? A086963_cap : 64;
    while (nc < need) nc <<= 1;
    uint64_t old = A086963_cap;
    A086963_val = (uint64_t *)realloc(A086963_val, nc * sizeof(uint64_t));
    A086963_rank = (uint8_t *)realloc(A086963_rank, nc * sizeof(uint8_t));
    A086963_cnt = (uint32_t *)realloc(A086963_cnt, nc * sizeof(uint32_t));
    A086963_first = (uint64_t *)realloc(A086963_first, nc * sizeof(uint64_t));
    A086963_third = (uint64_t *)realloc(A086963_third, nc * sizeof(uint64_t));
    if (!A086963_val || !A086963_rank || !A086963_cnt || !A086963_first || !A086963_third) abort();
    memset(A086963_val + old, 0, (nc - old) * sizeof(uint64_t));
    memset(A086963_rank + old, 0, (nc - old) * sizeof(uint8_t));
    memset(A086963_cnt + old, 0, (nc - old) * sizeof(uint32_t));
    memset(A086963_first + old, 0, (nc - old) * sizeof(uint64_t));
    memset(A086963_third + old, 0, (nc - old) * sizeof(uint64_t));
    A086963_cap = nc;
}

static void A086963_step(void)
{
    uint64_t i = A086963_len + 1;
    A086963_grow(i + 2);
    uint64_t best = i;
    for (uint64_t d = 1; d * d <= i; ++d) {
        if (i % d == 0) {
            if (A086963_cnt[d] <= 2 && d < best) best = d;
            uint64_t d2 = i / d;
            if (A086963_cnt[d2] <= 2 && d2 < best) best = d2;
        }
    }
    A086963_cnt[best]++;
    A086963_val[i] = best;
    A086963_rank[i] = (uint8_t)A086963_cnt[best];
    if (A086963_cnt[best] == 1) A086963_first[best] = i;
    if (A086963_cnt[best] == 3) A086963_third[best] = i;
    A086963_len = i;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    uint64_t N = (uint64_t)n;
    A086963_grow(N + 2);
    while (A086963_len < N) A086963_step();
    uint64_t v = A086963_val[N];
    uint8_t k = A086963_rank[N];
    if (k == 2) return (seq_t)N;
    if (k == 3) return (seq_t)A086963_first[v];
    while (A086963_third[v] == 0) A086963_step();
    return (seq_t)A086963_third[v];
}
