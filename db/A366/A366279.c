/*
 * A366279  The least number with same prime signature as A366275, where
 *          A366275(n) = A163511(A057889(n)).
 * https://oeis.org/A366279
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046523(A366275(n)); the prime signature of A366275(n) is
 *            read off the bit gaps of A057889(n), sorted in descending order
 *            and assigned to the primes 2, 3, 5,
 * Range:     u8 n <= 127, u16 n <= 2195, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A366279_rev(idx_t n)
{
    if (n == 0) return 0;
    unsigned tz = 0;
    while (((n >> tz) & 1ULL) == 0ULL) ++tz;
    idx_t m = n >> tz;
    idx_t r = 0;
    while (m) {
        r = (r << 1) | (m & 1ULL);
        m >>= 1;
    }
    return r << tz;
}

seq_t a(idx_t n)
{
    idx_t m = A366279_rev(n);
    if (m == 0) return (seq_t)1;

    unsigned ex[70];
    unsigned cnt = 0;
    unsigned bitpos = 1, prev = 0;
    idx_t t = m;
    while (t) {
        if (t & 1ULL) {
            ex[cnt++] = bitpos - prev - 1;
            prev = bitpos;
        }
        ++bitpos;
        t >>= 1;
    }
    ex[cnt - 1] += 1;

    /* sort descending (insertion sort) */
    for (unsigned i = 1; i < cnt; ++i) {
        unsigned v = ex[i];
        unsigned j = i;
        while (j > 0 && ex[j - 1] < v) {
            ex[j] = ex[j - 1];
            --j;
        }
        ex[j] = v;
    }

    seq_t result = 1;
    uint64_t p = 1;
    for (unsigned i = 0; i < cnt && ex[i] > 0; ++i) {
        /* next prime */
        for (;;) {
            ++p;
            bool ok = true;
            for (uint64_t d = 2; d * d <= p; ++d) {
                if (p % d == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        for (unsigned j = 0; j < ex[i]; ++j) result *= (seq_t)p;
    }
    return result;
}
