/*
 * A111791  Positive integers sorted by rote height, as measured by A109301.
 * https://oeis.org/A111791
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = n-th positive integer when sorted by (rhig(m), m), where
 *            rhig(1)=0, rhig(m)=1+max over p^e || m of max(rhig(pi(p)),
 *            rhig(e)); rows 0,1,2 have sizes 1,1,7 and row 3 is huge, so rows
 *            are found by scanning m upward
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A111791_isprime(uint64_t n)
{
    if (n < 2) return false;
    for (uint64_t d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

static uint64_t A111791_pi(uint64_t p)
{
    uint64_t c = 0;
    for (uint64_t q = 2; q <= p; ++q)
        if (A111791_isprime(q)) ++c;
    return c;
}

static unsigned A111791_rhig(uint64_t x)
{
    if (x <= 1) return 0;
    unsigned mx = 0;
    uint64_t t = x;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            unsigned hp = A111791_rhig(A111791_pi(p));
            unsigned he = A111791_rhig(e);
            if (hp > mx) mx = hp;
            if (he > mx) mx = he;
        }
    }
    if (t > 1) {
        unsigned hp = A111791_rhig(A111791_pi(t));
        if (hp > mx) mx = hp;
    }
    return mx + 1;
}

seq_t a(idx_t n)
{
    static const uint64_t sizes[3] = {1, 1, 7};
    uint64_t k = (uint64_t)n;
    unsigned h = 0;
    while (h < 3 && k > sizes[h]) { k -= sizes[h]; ++h; }
    uint64_t cnt = 0;
    for (uint64_t m = 1;; ++m) {
        if (A111791_rhig(m) == h) {
            ++cnt;
            if (cnt == k) return (seq_t)m;
        }
    }
}
