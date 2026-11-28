/*
 * A137242  Numbers n such that A116127(n) = 2.
 * https://oeis.org/A137242
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k such that A116127(k) = 2, where A116127(k) =
 *            number of integers == 2 or 4 (mod 6) in [prime(k), prime(k+1)];
 *            found by scanning consecutive primes
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t cnt24_leq(uint64_t x)
{
    uint64_t c = 0;
    if (x >= 2) c += (x - 2) / 6 + 1;
    if (x >= 4) c += (x - 4) / 6 + 1;
    return c;
}

static bool is_p_trial(uint64_t m)
{
    if (m < 2) return false;
    if (m % 2 == 0) return m == 2;
    for (uint64_t d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static size_t len = 0, cap = 0;
    static uint64_t curr_p = 2, curr_i = 1;

    if (n < 1) return 0;

    while (len < (size_t)n) {
        uint64_t q = curr_p + 1;
        while (!is_p_trial(q)) q++;
        if (cnt24_leq(q) - cnt24_leq(curr_p - 1) == 2) {
            if (len == cap) {
                size_t nc = cap ? cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(found, nc * sizeof(uint64_t));
                if (!t) return 0;
                found = t;
                cap = nc;
            }
            found[len++] = curr_i;
        }
        curr_p = q;
        curr_i++;
    }
    return (seq_t)found[(size_t)(n - 1)];
}
