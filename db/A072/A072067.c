/*
 * A072067  Duplicate of A072049.
 * https://oeis.org/A072067
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = floor(2^(n/floor(n*log(2)/log(prime(n))))); computed as
 *            the largest m with m^b <= 2^n, where b = floor(log_{prime(n)}
 *            2^n), using exact small bignum comparisons
 * Range:     i8 n <= 6, i16 n <= 21, i32 n <= 21, i64 n <= 21, i128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "../utils/nth_prime.h"

/* true iff base^e <= 2^n (base < 2^32), exact */
static bool A072067_le_pow2(uint64_t base, uint64_t e, uint64_t n)
{
    size_t cap = (size_t)(n / 32) + 3;
    uint32_t *v = (uint32_t*)calloc(cap, sizeof(uint32_t));
    if (!v) exit(1);
    size_t len = 1;
    v[0] = 1;
    bool ok = true;
    for (uint64_t i = 0; i < e && ok; ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < len; ++j) {
            uint64_t t = (uint64_t)v[j] * base + carry;
            v[j] = (uint32_t)t;
            carry = t >> 32;
        }
        if (carry) {
            if (len >= cap) { ok = false; break; }
            v[len++] = (uint32_t)carry;
        }
    }
    if (ok) {
        /* bit length of v */
        size_t top = len - 1;
        while (top > 0 && v[top] == 0) --top;
        uint64_t L = (uint64_t)top * 32;
        uint32_t w = v[top];
        while (w) { ++L; w >>= 1; }
        if (L <= n) ok = true;
        else if (L == n + 1) {
            /* equal iff only the top bit is set */
            bool only = true;
            uint32_t tw = v[top];
            if (tw & (tw - 1)) only = false;
            for (size_t j = 0; j < top && only; ++j)
                if (v[j]) only = false;
            ok = only;
        } else ok = false;
    }
    free(v);
    return ok;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t N = (uint64_t)n;
    uint64_t p = nth_prime(n);

    long double est = floorl((long double)N * logl(2.0L) / logl((long double)p));
    uint64_t b = (est < 1.0L) ? 1 : (uint64_t)est;
    while (b > 1 && !A072067_le_pow2(p, b, N)) --b;
    while (A072067_le_pow2(p, b + 1, N)) ++b;

    uint64_t q = N / b;
    uint64_t hi = (q + 1 >= 32) ? 0xFFFFFFFFull : ((1ull << (q + 1)) - 1);
    uint64_t lo = 1, best = 1;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A072067_le_pow2(mid, b, N)) {
            best = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return (seq_t)best;
}
