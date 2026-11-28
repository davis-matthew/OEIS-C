/*
 * A092114  Duplicate of A032711.
 * https://oeis.org/A092114
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = k-th number k >= 1 such that the decimal concatenation
 *            2||k||3 is prime (search); duplicate of A032711
 * Range:     i8 none, i16 n <= 25, i32 n <= 25, i64 n <= 25, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   is_prime_u64, num_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/num_digits.h"
#include "../utils/is_prime_u64.h"

static seq_t A092114_pow10(idx_t e) {
    seq_t res = 1;
    while (e) {
        res *= 10;
        e--;
    }
    return res;
}

static bool A092114_fits_u64(seq_t v)
{
    if (sizeof(seq_t) <= 8) return true;
    return !((seq_t)UINT64_MAX < v);
}

static bool A092114_is_prime_big(seq_t n) {
    if (n < 2) return false;
    if (A092114_fits_u64(n)) return is_prime_u64((uint64_t)n);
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
        seq_t exp = d;
        while (exp > 0) {
            if (exp & 1) x = (x * pw) % n;
            pw = (pw * pw) % n;
            exp >>= 1;
        }

        if (x == 1 || x == n - 1) continue;

        bool cont = false;
        for (unsigned r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n - 1) { cont = true; break; }
        }
        if (!cont) return false;
    }
    return true;
}

/* cached k values are plain counters, stored as uint64_t */
static uint64_t *A092114_cache = NULL;
static size_t A092114_len = 0;
static size_t A092114_cap = 0;
static uint64_t A092114_next_k = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    while (A092114_len < n) {
        uint64_t k = A092114_next_k++;
        int d = num_digits((idx_t)k);

        seq_t p = 2 * A092114_pow10((idx_t)(d + 1))
                  + (seq_t)k * 10
                  + 3;

        if (A092114_is_prime_big(p)) {
            if (A092114_len >= A092114_cap) {
                size_t nc = A092114_cap ? A092114_cap * 2 : 16;
                A092114_cache = (uint64_t*)realloc(A092114_cache, nc * sizeof(uint64_t));
                A092114_cap = nc;
            }
            A092114_cache[A092114_len++] = k;
        }
    }

    return (seq_t)A092114_cache[n - 1];
}
