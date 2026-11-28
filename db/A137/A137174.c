/*
 * A137174  First differences of A138383.
 * https://oeis.org/A137174
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = A138383(n) - A138383(n-1), where A138383(0) = 3 and
 *            A138383(m) = (prime(m+1)-prime(m))*(prime(m+1)+prime(m)+1)/2 for
 *            m>=1
 * Range:     i8 n <= 10, i16 n <= 50, i32 n <= 50, i64 n <= 50, i128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static uint32_t A137174_get_prime(idx_t k)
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

static seq_t A137174_B(idx_t n)
{
    if (n == 0) return (seq_t)3;
    uint32_t pn = A137174_get_prime(n);
    uint32_t pn1 = A137174_get_prime(n + 1);
    seq_t diff = (seq_t)pn1 - (seq_t)pn;
    seq_t sum = (seq_t)pn1 + (seq_t)pn + (seq_t)1;
    return (diff * sum) / (seq_t)2;
}

seq_t a(idx_t n)
{
    return A137174_B(n) - A137174_B(n - 1);
}
