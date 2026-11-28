/*
 * A073667  Numbers which retain their position in A073666 (position not
 *          disturbed by the rearrangement).
 * https://oeis.org/A073667
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A073666(k) = k, where A073666 is the greedy
 *            rearrangement of the naturals with a(k)*a(k+1)+1 prime (computed
 *            by search)
 * Range:     u8 n <= 16, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

static uint64_t *A073667_nxt = NULL;
static size_t A073667_cap = 0;

static void A073667_ensure(size_t need)
{
    if (need <= A073667_cap) return;
    size_t nc = A073667_cap ? A073667_cap : 1024;
    while (nc < need) nc <<= 1;
    A073667_nxt = (uint64_t *)realloc(A073667_nxt, nc * sizeof(uint64_t));
    for (size_t i = A073667_cap; i < nc; ++i) A073667_nxt[i] = i;
    A073667_cap = nc;
}

static uint64_t A073667_find(uint64_t x)
{
    A073667_ensure((size_t)x + 2);
    uint64_t r = x;
    while (A073667_nxt[r] != r) {
        r = A073667_nxt[r];
        A073667_ensure((size_t)r + 2);
    }
    while (A073667_nxt[x] != r) {
        uint64_t t = A073667_nxt[x];
        A073667_nxt[x] = r;
        x = t;
    }
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t *fixed = NULL;
    static size_t fixed_len = 0, fixed_cap = 0;
    static uint64_t k = 0;      /* number of A073666 terms generated */
    static uint64_t prev = 0;

    if (n == 0) return (seq_t)0;

    while (fixed_len < (size_t)n) {
        uint64_t val;
        k++;
        if (k == 1) {
            val = 1;
        } else {
            uint64_t cand = A073667_find(1);
            for (;;) {
                if (is_prime_u64(prev * cand + 1)) break;
                cand = A073667_find(cand + 1);
            }
            val = cand;
        }
        A073667_ensure((size_t)val + 2);
        A073667_nxt[val] = val + 1;
        prev = val;
        if (val == k) {
            if (fixed_len >= fixed_cap) {
                fixed_cap = fixed_cap ? fixed_cap * 2 : 64;
                fixed = (uint64_t *)realloc(fixed, fixed_cap * sizeof(uint64_t));
            }
            fixed[fixed_len++] = k;
        }
    }
    return (seq_t)fixed[(size_t)n - 1];
}
