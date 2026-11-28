/*
 * A177899  Nonsquarefree numbers that are not in A177880.
 * https://oeis.org/A177899
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that k is nonsquarefree and every exponent in
 *            its prime factorization has no digit 2 in base 3 (search by
 *            trial division)
 * Range:     u8 n <= 29, u16 n <= 7342, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A177899_arr = NULL;
static size_t A177899_len = 0;
static size_t A177899_cap = 0;
static uint64_t A177899_last = 1u;

static bool A177899_exp_ok(uint64_t e)
{
    while (e > 0u) {
        if (e % 3u == 2u) return false;
        e /= 3u;
    }
    return true;
}

static bool A177899_include(uint64_t n)
{
    uint64_t m = n;
    bool nonsqf = false;
    for (uint64_t p = 2u; p * p <= m; ++p) {
        if (m % p == 0u) {
            uint64_t e = 0u;
            while (m % p == 0u) {
                m /= p;
                ++e;
            }
            if (!A177899_exp_ok(e)) return false;
            if (e > 1u) nonsqf = true;
        }
    }
    return nonsqf;
}

seq_t a(idx_t n)
{
    while (A177899_len < (size_t)n) {
        ++A177899_last;
        if (A177899_include(A177899_last)) {
            if (A177899_len == A177899_cap) {
                size_t nc = (A177899_cap == 0u) ? 64u : A177899_cap * 2u;
                A177899_arr = mem_resize(seq_t, A177899_arr, nc);
                A177899_cap = nc;
            }
            A177899_arr[A177899_len++] = (seq_t)A177899_last;
        }
    }
    return A177899_arr[(size_t)n - 1u];
}
