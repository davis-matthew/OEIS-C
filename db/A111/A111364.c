/*
 * A111364  Index of first occurrence of n in A033093 (or 0 if not present).
 * https://oeis.org/A111364
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = least m >= 1 with A033093(m) = n, else 0; found by
 *            incremental search with O(sqrt(m)) evaluation of A033093
 * Range:     u8 n <= 22, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A111364_TAB 2048
#define A111364_LIMIT 20000000ULL

static uint64_t A111364_count(uint64_t m)
{
    uint64_t s = 0;
    while ((s + 1) * (s + 1) <= m)
        ++s;
    uint64_t total = 0;
    for (uint64_t b = 2; b <= s; ++b)
    {
        uint64_t t = m;
        while (t > 0)
        {
            if (t % b == 0)
                ++total;
            t /= b;
        }
    }
    /* bases b > sqrt(m): two digits, one zero iff b divides m */
    for (uint64_t d = 1; d <= s + 1 && d <= m; ++d)
    {
        if (m % d == 0)
        {
            uint64_t b = m / d;
            if (b > s && b >= 2)
                ++total;
        }
    }
    return total;
}

static uint64_t A111364_first[A111364_TAB];
static uint64_t A111364_scanned = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    if (n < A111364_TAB)
    {
        while (A111364_first[n] == 0 && A111364_scanned < A111364_LIMIT)
        {
            ++A111364_scanned;
            uint64_t v = A111364_count(A111364_scanned);
            if (v < A111364_TAB && A111364_first[v] == 0)
                A111364_first[v] = A111364_scanned;
        }
        return (seq_t)A111364_first[n];
    }
    for (uint64_t m = 1; m <= A111364_LIMIT; ++m)
    {
        if (A111364_count(m) == (uint64_t)n)
            return (seq_t)m;
    }
    return (seq_t)0;
}
