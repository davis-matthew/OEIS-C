/*
 * A043335  Duplicate of A023708.
 * https://oeis.org/A043335
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th positive integer with exactly three 0's in base 4
 *            (digit-by-digit unranking by counting suffixes)
 * Range:     i8 n <= 1, i16 n <= 16, i32 n <= 16, i64 n <= 16, i128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A043335_u128;

static A043335_u128 A043335_pow3(unsigned e)
{
    A043335_u128 r = 1;
    for (unsigned i = 0; i < e; ++i) r *= 3;
    return r;
}

static A043335_u128 A043335_comb(unsigned n, unsigned k)
{
    if (k > n) return 0;
    if (k == 0) return 1;
    if (k == 1) return n;
    if (k == 2) return (A043335_u128)n * (n - 1) / 2;
    return (A043335_u128)n * (n - 1) * (n - 2) / 6;
}

/* number of strings of length p over {0,1,2,3} with exactly z zeros */
static A043335_u128 A043335_suffix(unsigned p, unsigned z)
{
    if (z > p) return 0;
    return A043335_comb(p, z) * A043335_pow3(p - z);
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    A043335_u128 cum = 0;
    unsigned L = 4;
    for (;;) {
        A043335_u128 cnt = A043335_comb(L - 1, 3) * A043335_pow3(L - 3);
        if (cum + cnt >= (A043335_u128)n) break;
        cum += cnt;
        ++L;
    }

    A043335_u128 local = (A043335_u128)n - cum - 1;
    unsigned remZ = 3;
    seq_t result = 0;

    for (unsigned pos = 0; pos < L; ++pos) {
        unsigned remP = L - pos - 1;
        for (unsigned d = (pos == 0 ? 1 : 0); d <= 3; ++d) {
            unsigned used = (d == 0) ? 1 : 0;
            if (remZ < used) continue;
            unsigned nz = remZ - used;
            A043335_u128 s = A043335_suffix(remP, nz);
            if (local < s) {
                result = result * 4 + (seq_t)d;
                remZ = nz;
                break;
            }
            local -= s;
        }
    }
    return result;
}
