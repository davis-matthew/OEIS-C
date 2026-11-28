/*
 * A366285  a(n) = A366275(n) / gcd(n, A366275(n)), where A366275 is the Cat's
 *          tongue permutation.
 * https://oeis.org/A366285
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = A366275(n) / gcd(n, A366275(n)), where A366275(n) =
 *            A163511(A057889(n))
 * Range:     u8 n <= 40, u16 n <= 384, u32 n <= 11520, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"

static idx_t A366285_rev(idx_t n)
{
    if (n == 0) return 0;
    unsigned tz = 0;
    while (((n >> tz) & 1ULL) == 0ULL) ++tz;
    idx_t m = n >> tz;
    idx_t rev = 0;
    while (m) {
        rev = (rev << 1) | (m & 1ULL);
        m >>= 1;
    }
    return rev << tz;
}

static uint64_t A366285_prime(unsigned k)
{
    unsigned cnt = 0;
    uint64_t c = 1;
    while (cnt < k) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

static seq_t A366275_a(idx_t n)
{
    idx_t m = A366285_rev(n);
    if (m == 0) return (seq_t)1;

    unsigned pos[64];
    unsigned cnt = 0;
    unsigned bitpos = 1;
    idx_t t = m;
    while (t) {
        if (t & 1ULL) pos[cnt++] = bitpos;
        ++bitpos;
        t >>= 1;
    }

    seq_t result = 1;
    unsigned prev = 0;
    uint64_t p = 0;
    for (unsigned i = 0; i < cnt; ++i) {
        p = A366285_prime(i + 1);
        unsigned e = pos[i] - prev - 1;
        for (unsigned j = 0; j < e; ++j) result *= (seq_t)p;
        prev = pos[i];
    }
    result *= (seq_t)p;
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = A366275_a(n);
    if (n == 0) return v;
    seq_t g = gcd((seq_t)n, v);
    return v / g;
}
