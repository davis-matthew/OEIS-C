/*
 * A367419  a(n) = sqrt(A367418(n)).
 * https://oeis.org/A367419
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = sqrt(A268335(n)/rad(A268335(n))); A268335(n) is the n-th
 *            number with all prime exponents odd. Found by scanning integers
 *            with trial division, so a(n) = Product p^((e-1)/2)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool A367419_test(uint64_t x, seq_t *val)
{
    seq_t r = 1;
    uint64_t m = x;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p) continue;
        int e = 0;
        while (m % p == 0) { m /= p; e++; }
        if ((e & 1) == 0) return false;
        for (int i = 1; i < e; i += 2) r *= (seq_t)p;
    }
    *val = r;
    return true;
}

static seq_t *A367419_cache = NULL;
static size_t A367419_cnt = 0;
static size_t A367419_cap = 0;
static uint64_t A367419_next = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A367419_cnt < (size_t)n) {
        uint64_t x = A367419_next++;
        seq_t v;
        if (A367419_test(x, &v)) {
            if (A367419_cnt >= A367419_cap) {
                size_t nc = A367419_cap ? A367419_cap * 2 : 64;
                seq_t *t = mem_resize(seq_t, A367419_cache, nc);
                if (!t) abort();
                A367419_cache = t;
                A367419_cap = nc;
            }
            A367419_cache[A367419_cnt++] = v;
        }
    }
    return A367419_cache[n - 1];
}
