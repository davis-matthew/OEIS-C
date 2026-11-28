/*
 * A175119  a(n) = A175118(n+1) - A175118(n) + 1.
 * https://oeis.org/A175119
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A175118(n+1) - A175118(n) + 1, where A175118(1)=2 and
 *            A175118(n) is the smallest prime p > A175118(n-1) with p -
 *            A175118(n-1) + 1 composite (computed by search)
 * Range:     u8 n <= 8, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static seq_t *A175118_cache = NULL;
static idx_t A175118_cap = 0;
static idx_t A175118_sz = 0;

static bool A175118_isp(seq_t v)
{
    return is_prime_u64((uint64_t)v);
}

static void A175118_gen(idx_t need)
{
    if (A175118_cache == NULL) {
        A175118_cap = need + 16;
        A175118_cache = mem_new(seq_t, A175118_cap);
    } else if (need > A175118_cap) {
        A175118_cap = need * 2;
        A175118_cache = mem_resize(seq_t, A175118_cache, A175118_cap);
    }
    if (A175118_sz == 0) {
        A175118_cache[0] = (seq_t)2;
        A175118_sz = 1;
    }
    while (A175118_sz < need) {
        seq_t prev = A175118_cache[A175118_sz - 1];
        seq_t c = prev + 1;
        for (;;) {
            if (A175118_isp(c)) {
                seq_t d = c - prev + 1;
                if (!A175118_isp(d)) break;
            }
            c++;
        }
        A175118_cache[A175118_sz++] = c;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A175118_gen(n + 1);
    return A175118_cache[n] - A175118_cache[n - 1] + 1;
}
