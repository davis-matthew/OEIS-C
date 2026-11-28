/*
 * A049846  a(n) = Max_{k=1..n-1} T(n,k), array T as in A049843.
 * https://oeis.org/A049846
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Max_{k=1..n-1} T(n,k), where T(n,k) = number of nonzero
 *            remainders in the Euclidean algorithm on prime(n) and prime(k)
 *            (direct computation)
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A049846_pr = NULL;
static size_t A049846_sz = 0;
static size_t A049846_cap = 0;

static void A049846_extend(size_t k)
{
    if (A049846_cap < k) {
        size_t nc = A049846_cap ? A049846_cap : 64;
        while (nc < k) nc <<= 1;
        A049846_pr = (uint64_t *)realloc(A049846_pr, nc * sizeof(uint64_t));
        if (!A049846_pr) abort();
        A049846_cap = nc;
    }
    while (A049846_sz < k) {
        if (A049846_sz == 0) {
            A049846_pr[A049846_sz++] = 2;
            continue;
        }
        uint64_t c = A049846_pr[A049846_sz - 1] + (A049846_sz == 1 ? 1 : 2);
        for (;; c += 2) {
            bool ok = true;
            for (size_t i = 0; i < A049846_sz; ++i) {
                uint64_t q = A049846_pr[i];
                if (q * q > c) break;
                if (c % q == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        A049846_pr[A049846_sz++] = c;
    }
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    A049846_extend((size_t)n);
    uint64_t pn = A049846_pr[(size_t)n - 1];
    unsigned best = 0;
    for (size_t k = 0; k + 1 < (size_t)n; ++k) {
        uint64_t x = pn, y = A049846_pr[k];
        unsigned cnt = 0;
        while (y != 0) {
            uint64_t r = x % y;
            x = y;
            y = r;
            if (r != 0) ++cnt;
        }
        if (cnt > best) best = cnt;
    }
    return (seq_t)best;
}
