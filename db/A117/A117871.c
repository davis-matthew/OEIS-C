/*
 * A117871  Decimal expansion of Sum_{i>=1} 1/A092143(i).
 * https://oeis.org/A117871
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  cons, easy, nonn
 * Formula:   a(n) = n-th digit of Sum_{i>=1} 1/A092143(i), where A092143(i) =
 *            Product_{k=1..i} k^floor(i/k), so A092143(i)/A092143(i-1) =
 *            i^(tau(i)/2); the sum is computed in base-10^9 fixed point by
 *            repeated small divisions
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *g_S = 0;
static size_t g_L = 0;

static void d117871_compute(size_t L) {
    const uint64_t B = 1000000000ULL;
    uint32_t *t = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *S = (uint32_t *)calloc(L, sizeof(uint32_t));
    t[0] = 1;
    S[0] = 1;
    size_t lo = 0;
    for (uint64_t i = 2;; ++i) {
        /* divisor count and divisions */
        uint64_t d = 1, m = i;
        for (uint64_t p = 2; p * p <= m; ++p) {
            if (m % p == 0) {
                uint64_t e = 0;
                while (m % p == 0) { m /= p; ++e; }
                d *= (e + 1);
            }
        }
        if (m > 1) d *= 2;
        uint64_t q = i, times = d / 2;
        if (d & 1) {
            uint64_t r = 0;
            while (r * r < i) ++r;
            q = r;
            times = d;
        }
        for (uint64_t c = 0; c < times; ++c) {
            uint64_t rem = 0;
            for (size_t j = lo; j < L; ++j) {
                uint64_t cur = rem * B + t[j];
                t[j] = (uint32_t)(cur / q);
                rem = cur % q;
            }
            while (lo < L && t[lo] == 0) ++lo;
            if (lo >= L) break;
        }
        if (lo >= L) break;
        uint64_t carry = 0;
        for (size_t j = L; j-- > lo;) {
            uint64_t s = (uint64_t)S[j] + t[j] + carry;
            if (s >= B) { s -= B; carry = 1; } else carry = 0;
            S[j] = (uint32_t)s;
        }
        size_t j = lo;
        while (carry && j > 0) {
            --j;
            uint64_t s = (uint64_t)S[j] + carry;
            if (s >= B) { s -= B; carry = 1; } else carry = 0;
            S[j] = (uint32_t)s;
        }
    }
    free(t);
    if (g_S) free(g_S);
    g_S = S;
    g_L = L;
}

seq_t a(idx_t n) {
    if (n == 1) {
        if (!g_S) d117871_compute(64);
        return (seq_t)g_S[0];
    }
    size_t need = (size_t)((n + 8) / 9) + 1 + 4;
    if (!g_S || need > g_L) {
        size_t L = need;
        if (L < 64) L = 64;
        if (L < g_L * 2) L = g_L * 2;
        d117871_compute(L);
    }
    uint64_t k = (uint64_t)(n - 2);
    size_t limb = 1 + (size_t)(k / 9);
    unsigned pos = (unsigned)(k % 9);
    uint32_t v = g_S[limb];
    for (unsigned e = 0; e < 8 - pos; ++e) v /= 10;
    return (seq_t)(v % 10);
}
