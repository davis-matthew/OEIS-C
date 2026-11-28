/*
 * A373853  Row sums of A373557.
 * https://oeis.org/A373853
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = sum over 1-bits at 1-based positions p of k of (p+1),
 *            where k = A371176(n) is the n-th k>=1 with popcount(k) <=
 *            1-based position of lowest 1-bit (equals A373346(n) +
 *            popcount(k); search, cached)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *A373853_sums = NULL;
static size_t    A373853_cnt  = 0;
static size_t    A373853_cap  = 0;
static uint64_t  A373853_next = 1;

static uint32_t A373853_rowsum(uint64_t k)
{
    uint32_t s = 0;
    unsigned pos = 1;
    while (k) {
        if (k & 1) s += pos + 1;
        k >>= 1;
        ++pos;
    }
    return s;
}

static void A373853_extend(size_t need)
{
    while (A373853_cnt < need) {
        uint64_t k = A373853_next;
        for (;;) {
            unsigned pop = (unsigned)__builtin_popcountll(k);
            unsigned minpos = (unsigned)__builtin_ctzll(k) + 1;
            if (pop <= minpos) break;
            ++k;
        }
        A373853_next = k + 1;
        if (A373853_cnt >= A373853_cap) {
            size_t nc = A373853_cap ? A373853_cap * 2 : 1024;
            uint32_t *p = (uint32_t *)realloc(A373853_sums, nc * sizeof(uint32_t));
            if (!p) abort();
            A373853_sums = p;
            A373853_cap = nc;
        }
        A373853_sums[A373853_cnt++] = A373853_rowsum(k);
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    A373853_extend((size_t)n);
    return (seq_t)A373853_sums[(size_t)n - 1];
}
