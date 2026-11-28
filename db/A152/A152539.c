/*
 * A152539  Partial sum of A146538.
 * https://oeis.org/A152539
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=1..n} A146538(k), where A146538 lists the even m
 *            with m+3 not prime (search + prefix sums)
 * Range:     u8 n <= 9, u16 n <= 199, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static bool A152539_isp(uint64_t n)
{
    if (n <= 1) return false;
    if (n <= 3) return true;
    if ((n & 1ULL) == 0) return false;
    for (uint64_t i = 3; i <= n / i; i += 2)
        if (n % i == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;      /* prefix sums */
    static idx_t capacity = 0;
    static idx_t count = 0;
    static uint64_t next_even = 6;
    static seq_t running = 0;

    if (n == 0) return 0;

    if (capacity < n) {
        idx_t new_cap = capacity ? capacity * 2 : 64;
        while (new_cap < n) new_cap *= 2;
        seq_t *tmp = mem_resize(seq_t, cache, (size_t)new_cap);
        if (!tmp) exit(EXIT_FAILURE);
        cache = tmp;
        capacity = new_cap;
    }

    while (count < n) {
        while (A152539_isp(next_even + 3)) next_even += 2;
        running += (seq_t)next_even;
        cache[count] = running;
        ++count;
        next_even += 2;
    }

    return cache[n - 1];
}
