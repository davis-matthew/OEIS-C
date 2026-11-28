/*
 * A024883  Duplicate of A024328.
 * https://oeis.org/A024883
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = Sum_{j=1..floor((n+1)/2)} A023531(j)*prime(n-j+1), where
 *            A023531(j) = 1 if j = k(k+3)/2 for some k>=1, else 0 (duplicate
 *            of A024328)
 * Range:     i8 n <= 17, i16 n <= 30, i32 n <= 30, i64 n <= 30, i128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static uint32_t A024328_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz = 0;
    static size_t cap = 0;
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

seq_t a(idx_t n)
{
    seq_t sum = 0;
    idx_t m = (n + 1) / 2;
    for (idx_t k = 1; ; ++k)
    {
        idx_t j = (k * (k + 3)) / 2;
        if (j > m) break;
        idx_t prime_idx = n - j + 1;
        sum += (seq_t)A024328_get_prime(prime_idx);
    }
    return sum;
}
