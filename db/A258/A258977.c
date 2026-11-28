/*
 * A258977  Primes in A258974.
 * https://oeis.org/A258977
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A258974(A258976(n)) = 1 + sigma(m)^2 for the n-th m with
 *            1 + sigma(m)^2 prime; found by search in increasing m
 * Range:     u8 n <= 3, u16 n <= 33, u32 n <= 1786, u64 n <= 1786,
 *            u128 n <= 1786, big any n
 * Validated: full, pass, 1786 terms through n = 1786 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static seq_t A258977_sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

static bool A258977_fits_u64(seq_t v)
{
    if (sizeof(seq_t) <= 8) return true;
    return !((seq_t)UINT64_MAX < v);
}

static bool A258977_is_prime(seq_t n)
{
    if (n < 2) return false;
    if (A258977_fits_u64(n)) return is_prime_u64((uint64_t)n);
    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false;

    seq_t d = n - 1;
    unsigned s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    static const int base_list[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    const int num_bases = sizeof(base_list) / sizeof(base_list[0]);

    for (int i = 0; i < num_bases; i++) {
        seq_t b = (seq_t)base_list[i];
        if (b >= n) continue;
        seq_t x = 1;
        seq_t pw = b % n;
        seq_t e = d;
        while (e > 0) {
            if ((e & 1) != 0) x = (x * pw) % n;
            pw = (pw * pw) % n;
            e >>= 1;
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

seq_t a(idx_t n)
{
    static seq_t *list = NULL;
    static size_t len = 0;
    static size_t cap = 0;
    static idx_t last = 0;

    if (n == 0) return 0;

    while (len < n) {
        ++last;
        seq_t s = A258977_sigma_of(last);
        seq_t val = s * s + 1;
        if (A258977_is_prime(val)) {
            if (len + 1 > cap) {
                size_t nc = (cap == 0) ? 64 : cap * 2;
                seq_t *tmp = mem_resize(seq_t, list, nc);
                if (!tmp) exit(EXIT_FAILURE);
                list = tmp;
                cap = nc;
            }
            list[len++] = val;
        }
    }
    return list[n - 1];
}
