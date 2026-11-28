/*
 * A075575  Duplicate of A073655.
 * https://oeis.org/A075575
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = greedy search (duplicate of A073655): a(1) = 1; a(n) is
 *            the smallest unused triangular number T such that a(n-1) + T is
 *            prime
 * Range:     i8 n <= 7, i16 n <= 21, i32 n <= 21, i64 n <= 21, i128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   is_prime_u128, is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#include "../utils/is_prime_u128.h"
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

static bool A073655_isPrimeGeneric(seq_t n)
{
    if ((seq_t)(ULLONG_MAX) >= n) {
        return is_prime_u64((uint64_t)n);
    }
#if defined(__SIZEOF_INT128__)
    return is_prime_u128((__uint128_t)n);
#else
    for (seq_t i = 2; i*i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
#endif
}

static seq_t *A073655_seq = NULL;
static size_t A073655_seq_cap = 0;
static size_t A073655_seq_len = 0;

static unsigned char *A073655_used = NULL;
static size_t A073655_used_cap = 0;

static void A073655_ensure_used_cap(size_t need)
{
    if (A073655_used_cap >= need) return;
    size_t new_cap = A073655_used_cap ? A073655_used_cap * 2 : 16;
    if (new_cap < need) new_cap = need;
    unsigned char *tmp = (unsigned char *)realloc(A073655_used, new_cap);
    if (!tmp) exit(EXIT_FAILURE);
    for (size_t i = A073655_used_cap; i < new_cap; ++i) tmp[i] = 0;
    A073655_used = tmp;
    A073655_used_cap = new_cap;
}

static void A073655_ensure_seq_cap(size_t need)
{
    if (A073655_seq_cap >= need) return;
    size_t new_cap = A073655_seq_cap ? A073655_seq_cap * 2 : 16;
    if (new_cap < need) new_cap = need;
    seq_t *tmp = mem_resize(seq_t, A073655_seq, new_cap);
    if (!tmp) exit(EXIT_FAILURE);
    A073655_seq = tmp;
    A073655_seq_cap = new_cap;
}

static seq_t A073655_a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    while (A073655_seq_len < (size_t)n)
    {
        if (A073655_seq_len == 0)
        {
            A073655_ensure_seq_cap(1);
            A073655_seq[0] = (seq_t)1;
            A073655_seq_len = 1;
            A073655_ensure_used_cap(2);
            A073655_used[1] = 1;
        }
        else
        {
            seq_t prev = A073655_seq[A073655_seq_len - 1];

            for (idx_t k = 1; ; ++k)
            {
                A073655_ensure_used_cap((size_t)(k + 1));
                if (!A073655_used[(size_t)k])
                {
                    seq_t tri = ((seq_t)k * ((seq_t)k + 1)) / 2;
                    if (A073655_isPrimeGeneric(prev + tri))
                    {
                        A073655_ensure_seq_cap(A073655_seq_len + 1);
                        A073655_seq[A073655_seq_len] = tri;
                        A073655_seq_len++;
                        A073655_used[(size_t)k] = 1;
                        break;
                    }
                }
            }
        }
    }
    return A073655_seq[(size_t)(n - 1)];
}

seq_t a(idx_t n)
{
    return A073655_a(n);
}
