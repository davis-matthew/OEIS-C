/*
 * A059898  Duplicate of A014752.
 * https://oeis.org/A059898
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th prime p with p ≡ 1 (mod 3) and 2^((p-1)/3) ≡ 1 (mod
 *            p), i.e. p = x^2 + 27y^2 (duplicate of A014752); computed by
 *            search
 * Range:     i8 n <= 4, i16 n <= 18, i32 n <= 18, i64 n <= 18, i128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   is_prime, mem, powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/is_prime.h"
#include "../utils/powmod.h"
#include "../utils/mem.h"

static seq_t *A014752_cache = NULL;
static size_t A014752_len = 0;
static size_t A014752_cap = 0;
static uint64_t A014752_next = 0;

static void A014752_ensure(void)
{
    if (A014752_cap == 0) {
        A014752_cap = 16;
        A014752_cache = mem_new(seq_t, A014752_cap);
    } else if (A014752_len >= A014752_cap) {
        A014752_cap <<= 1;
        A014752_cache = mem_resize(seq_t, A014752_cache, A014752_cap);
    }
}

static seq_t A014752_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (A014752_next == 0)
        A014752_next = 2ULL;
    while (A014752_len < (size_t)n) {
        uint64_t p = A014752_next;
        if (A014752_next == 2ULL)
            A014752_next = 3ULL;
        else
            A014752_next += 2ULL;
        if (!is_prime((idx_t)p))
            continue;
        if ((p % 3ULL) == 1ULL) {
            idx_t e = (p - 1ULL) / 3ULL;
            if (powmod((seq_t)2, e, (seq_t)p) == (seq_t)1) {
                A014752_ensure();
                A014752_cache[A014752_len++] = (seq_t)p;
            }
        }
    }
    return A014752_cache[n - 1];
}

seq_t a(idx_t n)
{
    return A014752_a(n);
}
