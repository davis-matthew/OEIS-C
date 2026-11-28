/*
 * A049844  a(n) = Sum_{k=1..n-1} T(n,k), array T as in A049843.
 * https://oeis.org/A049844
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n-1} T(n,k), T(n,k) = number of nonzero
 *            remainders in the Euclidean algorithm applied to prime(n) and
 *            prime(k)
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A049844_pr = NULL;
static size_t A049844_sz = 0, A049844_cap = 0;

static void A049844_grow(size_t k)
{
    if (A049844_cap < k + 1) {
        size_t nc = A049844_cap ? A049844_cap : 64;
        while (nc < k + 1) nc <<= 1;
        A049844_pr = (uint32_t *)realloc(A049844_pr, nc * sizeof(uint32_t));
        if (!A049844_pr) abort();
        A049844_cap = nc;
    }
    uint32_t cand = A049844_sz ? A049844_pr[A049844_sz - 1] + 1 : 2;
    while (A049844_sz < k) {
        bool ok = true;
        for (size_t i = 0; i < A049844_sz; ++i) {
            uint64_t q = A049844_pr[i];
            if (q * q > cand) break;
            if (cand % q == 0) { ok = false; break; }
        }
        if (ok) A049844_pr[A049844_sz++] = cand;
        cand++;
    }
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    A049844_grow((size_t)n);
    uint64_t pn = A049844_pr[n - 1];
    seq_t total = 0;
    for (size_t k = 1; k < (size_t)n; ++k) {
        uint64_t x = pn, y = A049844_pr[k - 1];
        unsigned cnt = 0;
        while (y != 0) {
            uint64_t r = x % y;
            x = y;
            y = r;
            if (r != 0) ++cnt;
        }
        total += (seq_t)cnt;
    }
    return total;
}
