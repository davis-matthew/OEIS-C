/*
 * A098671  Duplicate of A056157.
 * https://oeis.org/A098671
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th prime p with multiplicative order of 10 mod p equal
 *            to (p-1)/4 (search over primes; duplicate of A056157)
 * Range:     i8 n <= 1, i16 n <= 16, i32 n <= 16, i64 n <= 16, i128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   mem, next_prime, powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/next_prime.h"
#include "../utils/powmod.h"
#include "../utils/mem.h"

static void A056157_grow_seq(seq_t **arr, size_t *cap, size_t need)
{
    if (*cap < need) {
        size_t new_cap = (*cap == 0) ? 64 : (*cap << 1);
        while (new_cap < need) new_cap <<= 1;
        seq_t *tmp = mem_resize(seq_t, *arr, (new_cap * sizeof(**arr)) / sizeof(seq_t));
        if (!tmp) exit(EXIT_FAILURE);
        *arr = tmp;
        *cap = new_cap;
    }
}

static bool A056157_has_correct_order(uint64_t p)
{
    if (p <= 5 || (p & 3) != 1)
        return false;

    uint64_t e = (p - 1) / 4;
    seq_t modulo = (seq_t)p;
    if (powmod((seq_t)10, e, modulo) != (seq_t)1)
        return false;

    uint64_t m = e;
    for (uint64_t f = 2; f * f <= m; ++f) {
        if (m % f == 0) {
            while (m % f == 0)
                m /= f;
            if (powmod((seq_t)10, e / f, modulo) == (seq_t)1)
                return false;
        }
    }
    if (m > 1) {
        if (powmod((seq_t)10, e / m, modulo) == (seq_t)1)
            return false;
    }
    return true;
}

static seq_t  *A056157_cache      = NULL;
static size_t A056157_cache_len  = 0;
static size_t A056157_cache_cap  = 0;
static uint64_t A056157_last_checked = 1;

static seq_t A056157_a(idx_t n)
{
    if (n == 0)
        return 0;

    while (A056157_cache_len < (size_t)n) {
        uint64_t p = next_prime(A056157_last_checked);
        A056157_last_checked = p;

        if (A056157_has_correct_order(p)) {
            A056157_grow_seq(&A056157_cache, &A056157_cache_cap, A056157_cache_len + 1);
            A056157_cache[A056157_cache_len++] = (seq_t)p;
        }
    }

    return A056157_cache[n - 1];
}

seq_t a(idx_t n)
{
    return A056157_a(n);
}
