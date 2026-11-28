/*
 * A295887  Filter sequence combining A003557(n) and A173557(n); the
 *          restricted growth sequence transform of A291756.
 * https://oeis.org/A295887
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   f(n) = P(A003557(n), A173557(n)) with P(x,y) = (2 + (x+y)^2 - x
 *            - 3y)/2; a(n) = restricted growth sequence transform of f (rank
 *            of first occurrence, starting at 1)
 * Range:     u8 n <= 46, u16 n <= 1036, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A295887_f(uint64_t n) {
    seq_t x = 1, y = 1;
    uint64_t m = n;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            y *= (seq_t)(p - 1);
            m /= p;
            while (m % p == 0) {
                m /= p;
                x *= (seq_t)p;
            }
        }
    }
    if (m > 1) y *= (seq_t)(m - 1);
    seq_t s = x + y;
    return (s * s + 2 - x - 3 * y) / 2;
}

static uint64_t *A295887_rgs = 0;
static uint64_t A295887_done = 0, A295887_cap = 0;
static seq_t *A295887_vals = 0;
static uint64_t A295887_nd = 0, A295887_dcap = 0;

seq_t a(idx_t n) {
    while (A295887_done < (uint64_t)n) {
        uint64_t m = A295887_done + 1;
        seq_t f = A295887_f(m);
        uint64_t found = 0;
        for (uint64_t i = 0; i < A295887_nd; i++) {
            if (A295887_vals[i] == f) { found = i + 1; break; }
        }
        if (!found) {
            if (A295887_nd == A295887_dcap) {
                uint64_t nc = A295887_dcap ? A295887_dcap * 2 : 1024;
                if (A295887_vals) A295887_vals = mem_resize(seq_t, A295887_vals, nc);
                else A295887_vals = mem_new(seq_t, nc);
                A295887_dcap = nc;
            }
            A295887_vals[A295887_nd++] = f;
            found = A295887_nd;
        }
        if (A295887_done == A295887_cap) {
            uint64_t nc = A295887_cap ? A295887_cap * 2 : 1024;
            A295887_rgs = (uint64_t *)realloc(A295887_rgs, nc * sizeof(uint64_t));
            A295887_cap = nc;
        }
        A295887_rgs[A295887_done++] = found;
    }
    return (seq_t)A295887_rgs[(uint64_t)n - 1];
}
