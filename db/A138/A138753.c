/*
 * A138753  Number of iterations of A138754 before reaching a number for the
 *          second time, when starting with n.
 * https://oeis.org/A138753
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min { k>0 | A138754^k(n) = A138754^m(n), some m<k };
 *            A138754(n) = PrimePi(nextprime(u(prime(n)))), u(p)=2p if p==3 or
 *            p==1 (mod 3), else floor(p/2). Computed by iterating until a
 *            repeat
 * Range:     u8 n <= 514, u16 n <= 514, u32 n <= 514, u64 n <= 514,
 *            u128 n <= 514, big n <= 514
 * Validated: full, timeout, 514 terms through n = 514 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t *A138753_pr = NULL;
static size_t A138753_sz = 0, A138753_cap = 0;

static void A138753_add_next(void)
{
    if (A138753_sz == 0) {
        A138753_cap = 64;
        A138753_pr = (uint64_t *)malloc(A138753_cap * sizeof(uint64_t));
        if (!A138753_pr) abort();
        A138753_pr[0] = 2;
        A138753_pr[1] = 3;
        A138753_sz = 2;
        return;
    }
    uint64_t c = A138753_pr[A138753_sz - 1] + 2;
    for (;; c += 2) {
        bool ok = true;
        for (size_t i = 0; i < A138753_sz; ++i) {
            uint64_t q = A138753_pr[i];
            if (q * q > c) break;
            if (c % q == 0) { ok = false; break; }
        }
        if (ok) break;
    }
    if (A138753_sz == A138753_cap) {
        A138753_cap *= 2;
        A138753_pr = (uint64_t *)realloc(A138753_pr, A138753_cap * sizeof(uint64_t));
        if (!A138753_pr) abort();
    }
    A138753_pr[A138753_sz++] = c;
}

static uint64_t A138753_step(uint64_t x)
{
    if (A138753_sz == 0) A138753_add_next();
    while (A138753_sz < x) A138753_add_next();
    uint64_t p = A138753_pr[x - 1];
    uint64_t m = (p == 3 || p % 3 == 1) ? p * 2 : p / 2;
    while (A138753_pr[A138753_sz - 1] <= m) A138753_add_next();
    size_t lo = 0, hi = A138753_sz - 1; /* first index with prime > m */
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A138753_pr[mid] > m) hi = mid; else lo = mid + 1;
    }
    return (uint64_t)lo + 1;
}

seq_t a(idx_t n)
{
    size_t cap = 64, len = 1;
    uint64_t *seen = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!seen) abort();
    seen[0] = (uint64_t)n;
    for (;;) {
        uint64_t x = A138753_step(seen[len - 1]);
        for (size_t j = 0; j < len; ++j) {
            if (seen[j] == x) {
                free(seen);
                return (seq_t)len;
            }
        }
        if (len == cap) {
            cap *= 2;
            seen = (uint64_t *)realloc(seen, cap * sizeof(uint64_t));
            if (!seen) abort();
        }
        seen[len++] = x;
    }
}
