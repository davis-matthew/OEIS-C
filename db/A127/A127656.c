/*
 * A127656  Lengths of the exponential aliquot sequences.
 * https://oeis.org/A127656
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct terms in the trajectory of n under x
 *            -> A051377(x)-x (stopping at 0, or when a term repeats);
 *            search/iteration, not a closed form
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A127656_sum_pp(uint64_t p, int e)
{
    uint64_t sum = 0, power = 1;
    for (int d = 1; d <= e; ++d) {
        power *= p;
        if (e % d == 0)
            sum += power;
    }
    return sum;
}

/* A051377 over uint64_t */
static uint64_t A127656_esigma(uint64_t m)
{
    if (m <= 1)
        return 1;
    uint64_t result = 1;
    int e = 0;
    while ((m & 1ULL) == 0) {
        ++e;
        m >>= 1;
    }
    if (e > 0)
        result *= A127656_sum_pp(2ULL, e);
    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            e = 0;
            while (m % p == 0) {
                ++e;
                m /= p;
            }
            result *= A127656_sum_pp(p, e);
        }
    }
    if (m > 1)
        result *= m;
    return result;
}

seq_t a(idx_t n)
{
    enum { CAP = 4096 };
    uint64_t hist[CAP];
    int cnt = 0;
    uint64_t x = (uint64_t)n;
    int len = 0;

    for (;;) {
        if (x == 0) {
            ++len;
            break;
        }
        bool seen = false;
        for (int i = 0; i < cnt; ++i) {
            if (hist[i] == x) {
                seen = true;
                break;
            }
        }
        if (seen)
            break;
        if (cnt >= CAP)
            break;
        hist[cnt++] = x;
        ++len;
        x = A127656_esigma(x) - x;
    }
    return (seq_t)len;
}
