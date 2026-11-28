/*
 * A165888  Primes arising in A126938.
 * https://oeis.org/A165888
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A126938(n)+A126938(n+1))/2, where A126938(1) = 3 and
 *            A126938(n) is the smallest prime p > A126938(n-1) such that
 *            (A126938(n-1)+p)/2 is prime (computed by search)
 * Range:     u8 n <= 9, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static bool A165888_fits_u64(seq_t v)
{
    if (sizeof(seq_t) <= 8) return true;
    return !((seq_t)UINT64_MAX < v);
}

static bool A165888_is_prime_big(seq_t n) {
    if (n < 2) return false;
    if (A165888_fits_u64(n)) return is_prime_u64((uint64_t)n);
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

static seq_t A126938_a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cap   = 0;
    static idx_t  computed = 0;

    if (n == 0)
        return (seq_t)0;

    if (n <= computed)
        return cache[n - 1];

    if (cap < 1) {
        cache = mem_resize(seq_t, cache, 1);
        if (!cache) return (seq_t)0;
        cap = 1;
    }

    if (computed == 0) {
        cache[0] = (seq_t)3;
        computed = 1;
    }

    if (n > cap) {
        size_t new_cap = cap;
        if (new_cap == 0) new_cap = 1;
        while (new_cap < (size_t)n)
            new_cap <<= 1;
        seq_t *tmp = mem_resize(seq_t, cache, new_cap);
        if (!tmp) return (seq_t)0;
        cache = tmp;
        cap = new_cap;
    }

    for (idx_t i = computed + 1; i <= n; ++i) {
        seq_t prev = cache[i - 2];

        seq_t cand = prev + (seq_t)1;
        if ((cand & (seq_t)1) == (seq_t)0)
            cand += (seq_t)1;

        for (;;) {
            if (!A165888_is_prime_big(cand))
                cand += (seq_t)2;
            else {
                seq_t mid = prev + (cand - prev) / (seq_t)2;
                if (A165888_is_prime_big(mid)) {
                    cache[i - 1] = cand;
                    break;
                }
                cand += (seq_t)2;
            }
        }
    }

    computed = n;
    return cache[n - 1];
}

seq_t a(idx_t n)
{
    seq_t x = A126938_a(n);
    seq_t y = A126938_a(n + 1);
    return x + (y - x) / (seq_t)2;
}
