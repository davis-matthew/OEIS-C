/*
 * A140449  a(n) = the multiple of A142972(n) such that the n-th prime <= a(n)
 *          <= the (n+1)th prime.
 * https://oeis.org/A140449
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the multiple of A142972(n) in [prime(n), prime(n+1)];
 *            A142972 found by search over i > gap
 * Range:     u8 n <= 54, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint32_t A140449_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz   = 0;
    static size_t cap  = 0;
    static uint32_t cand = 3;

    if (cap == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
    }

    while (sz < (size_t)k) {
        if (sz == 0) {
            pr[sz++] = 2;
            continue;
        }
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint32_t prime = pr[i];
            if ((uint64_t)prime * prime > (uint64_t)p) break;
            if (p % prime == 0) { ok = false; break; }
        }
        if (!ok) {
            cand += 2;
            continue;
        }
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
        cand = p + 2;
    }
    return pr[(size_t)k - 1];
}

seq_t a(idx_t n) {
    idx_t p1 = (idx_t)A140449_get_prime(n);
    idx_t p2 = (idx_t)A140449_get_prime(n + 1);
    idx_t L = p2 - p1;
    idx_t m = 0;
    for (idx_t i = L + 1; ; ++i) {
        idx_t cnt = p2 / i - (p1 - 1) / i;
        if (cnt == 0) {
            m = i - 1;
            break;
        }
    }
    return (seq_t)((p2 / m) * m);
}
