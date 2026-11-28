/*
 * A332444  Numbers k that are squares or twice-squares, but for which
 *          A087808(sigma(k)) is even.
 * https://oeis.org/A332444
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k that is a square or twice a square with
 *            A087808(sigma(k)) even. A087808(m) has the parity of the number
 *            of trailing 1-bits of m. Found by scanning the merged squares
 *            and twice-squares in order
 * Range:     u8 n <= 12, u16 n <= 149, u32 n <= 19515, u64 n <= 19515,
 *            u128 n <= 19515, big n <= 15754
 * Validated: full, timeout, 15754 terms through n = 15754 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* sigma(j^2) or sigma(2*j^2) */
static seq_t A332444_sig(uint64_t j, bool twice)
{
    seq_t result = 1;
    uint64_t m = j;
    uint64_t p;
    unsigned e2 = 0;
    while ((m & 1ULL) == 0) {
        m >>= 1;
        e2++;
    }
    {
        unsigned e = 2 * e2 + (twice ? 1u : 0u);
        seq_t term = 1, pw = 1;
        unsigned i;
        for (i = 0; i < e; i++) {
            pw *= (seq_t)2;
            term += pw;
        }
        result *= term;
    }
    for (p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            unsigned e = 0;
            seq_t term = 1, pw = 1;
            unsigned i;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            for (i = 0; i < 2 * e; i++) {
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) {
        seq_t q = (seq_t)m;
        result *= (1 + q + q * q);
    }
    return result;
}

static bool A332444_good(uint64_t j, bool twice)
{
    seq_t s = A332444_sig(j, twice);
    unsigned t = 0;
    while ((s & 1) == 1) {
        s >>= 1;
        t++;
    }
    return (t & 1u) == 0;
}

seq_t a(idx_t n)
{
    uint64_t i = 1, j = 1;
    uint64_t count = 0;
    for (;;) {
        uint64_t sq = i * i;
        uint64_t tw = 2 * j * j;
        bool ok;
        uint64_t k;
        if (sq < tw) {
            ok = A332444_good(i, false);
            k = sq;
            i++;
        } else {
            ok = A332444_good(j, true);
            k = tw;
            j++;
        }
        if (ok) {
            count++;
            if (count == (uint64_t)n)
                return (seq_t)k;
        }
    }
}
