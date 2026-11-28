/*
 * A077278  Duplicate of A073683.
 * https://oeis.org/A077278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   duplicate of A073683; computed by a greedy search over
 *            consecutive primes (each group extended until its sum is prime,
 *            first group >= 2 primes, later groups >= 3), a(n) = first prime
 *            of group n
 * Range:     i8 n <= 6, i16 n <= 20, i32 n <= 20, i64 n <= 20, i128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static bool A073683_fits_u64(seq_t v)
{
    if (sizeof(seq_t) <= 8) return true;
    return !((seq_t)UINT64_MAX < v);
}

static bool A073683_is_prime_big(seq_t n) {
    if (n < 2) return false;
    if (A073683_fits_u64(n)) return is_prime_u64((uint64_t)n);
    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false;

    seq_t d = n - 1;
    unsigned s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    static const int base_list[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    const int num_bases = sizeof(base_list)/sizeof(base_list[0]);

    for (int i = 0; i < num_bases; i++) {
        seq_t b = (seq_t)base_list[i];
        if (b >= n) continue;

        seq_t x = 1;
        seq_t pw = b % n;
        seq_t ex = d;
        while (ex > 0) {
            if (ex & 1) x = (x * pw) % n;
            pw = (pw * pw) % n;
            ex >>= 1;
        }

        if (x == 1 || x == n-1) continue;

        bool cont = false;
        for (unsigned r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n-1) { cont = true; break; }
        }
        if (!cont) return false;
    }
    return true;
}

static seq_t *A073683_prime_list   = NULL;
static size_t A073683_prime_count  = 0;
static size_t A073683_prime_cap    = 0;

static seq_t *A073683_group_start  = NULL;
static size_t A073683_group_count  = 0;
static size_t A073683_group_cap    = 0;

static size_t A073683_prime_index_next = 0;

static void A073683_ensure_primes_upto(size_t need)
{
    if (A073683_prime_count < need)
    {
        if (A073683_prime_cap < need)
        {
            size_t new_cap = A073683_prime_cap ? A073683_prime_cap * 2 : 32;
            while (new_cap < need) new_cap *= 2;
            A073683_prime_list = mem_resize(seq_t, A073683_prime_list, new_cap);
            A073683_prime_cap = new_cap;
        }

        seq_t candidate = (A073683_prime_count == 0) ? 2 : A073683_prime_list[A073683_prime_count - 1] + 1;
        if (candidate <= 2)
            candidate = 2;
        else if ((candidate & 1) == 0)
            candidate++;

        while (A073683_prime_count < need)
        {
            if (A073683_is_prime_big(candidate))
            {
                A073683_prime_list[A073683_prime_count++] = candidate;
            }
            candidate++;
            if (candidate > 2 && (candidate & 1) == 0)
                candidate++;
        }
    }
}

static seq_t A073683_a(idx_t n)
{
    if (n == 0)
        return 0;

    if (A073683_prime_count == 0)
        A073683_ensure_primes_upto(1);

    while (A073683_group_count < (size_t)n)
    {
        A073683_ensure_primes_upto(A073683_prime_index_next + 1);
        seq_t start_prime = A073683_prime_list[A073683_prime_index_next];
        size_t min_len = (A073683_group_count == 0) ? 2 : 3;

        size_t len = 0;
        seq_t sum = 0;
        while (len < min_len)
        {
            A073683_ensure_primes_upto(A073683_prime_index_next + len + 1);
            sum += A073683_prime_list[A073683_prime_index_next + len];
            len++;
        }
        while (!A073683_is_prime_big(sum))
        {
            len++;
            A073683_ensure_primes_upto(A073683_prime_index_next + len);
            sum += A073683_prime_list[A073683_prime_index_next + len - 1];
        }

        if (A073683_group_count + 1 > A073683_group_cap)
        {
            size_t new_cap = A073683_group_cap ? A073683_group_cap * 2 : 32;
            A073683_group_start = mem_resize(seq_t, A073683_group_start, new_cap);
            A073683_group_cap = new_cap;
        }
        A073683_group_start[A073683_group_count++] = start_prime;

        A073683_prime_index_next += len;
    }

    return A073683_group_start[(size_t)n - 1];
}

seq_t a(idx_t n)
{
    return A073683_a(n);
}
