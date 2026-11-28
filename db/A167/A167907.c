/*
 * A167907  A121878(n) + A121878(n+1).
 * https://oeis.org/A167907
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(n) + b(n+1), where b = A121878 is the lexicographically
 *            earliest permutation of the positive integers with every
 *            b(k)+b(k+1) squarefree (b = 1,2,3,4,6,5,8,7,10,9,...). It is
 *            built greedily and the result is memoized. Each a(n) is
 *            therefore squarefree, so A008966(a(n)) = 1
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

static uint64_t *A121878_b = 0;
static size_t A121878_cnt = 0, A121878_cap = 0;
static unsigned char *A121878_used = 0;
static size_t A121878_used_cap = 0;
static uint64_t A121878_lo = 1;

static int A121878_sqfree(uint64_t m)
{
    for (uint64_t d = 2; d * d <= m; ++d) {
        if (m % d == 0) {
            m /= d;
            if (m % d == 0) return 0;
        }
    }
    return 1;
}

static int A121878_is_used(uint64_t k)
{
    return k < A121878_used_cap && A121878_used[k];
}

static void A121878_mark(uint64_t k)
{
    if (k >= A121878_used_cap) {
        size_t nc = A121878_used_cap ? A121878_used_cap : 64;
        while (nc <= k) nc *= 2;
        unsigned char *p = (unsigned char *)realloc(A121878_used, nc);
        memset(p + A121878_used_cap, 0, nc - A121878_used_cap);
        A121878_used = p;
        A121878_used_cap = nc;
    }
    A121878_used[k] = 1;
}

static void A121878_extend(size_t target)
{
    while (A121878_cnt < target) {
        uint64_t v;
        if (A121878_cnt == 0) {
            v = 1;
        } else {
            uint64_t prev = A121878_b[A121878_cnt - 1];
            uint64_t k = A121878_lo;
            for (;; ++k) {
                if (A121878_is_used(k)) continue;
                if (A121878_sqfree(prev + k)) break;
            }
            v = k;
        }
        if (A121878_cnt == A121878_cap) {
            size_t nc = A121878_cap ? A121878_cap * 2 : 256;
            A121878_b = (uint64_t *)realloc(A121878_b, nc * sizeof(uint64_t));
            A121878_cap = nc;
        }
        A121878_b[A121878_cnt++] = v;
        A121878_mark(v);
        while (A121878_is_used(A121878_lo)) ++A121878_lo;
    }
}

seq_t a(idx_t n)
{
    A121878_extend((size_t)n + 1);
    return (seq_t)A121878_b[n - 1] + (seq_t)A121878_b[n];
}
