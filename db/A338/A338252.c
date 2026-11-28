/*
 * A338252  Nonpositive values in A317050, in order of appearance and negated.
 * https://oeis.org/A338252
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = -A317050(A053754(n+1)); A053754(n+1) is the n-th positive
 *            integer with an even number of binary digits (a(0)=0), and
 *            A317050(m) is the Gray code of m read in base -2
 * Range:     u8 n <= 170, u16 n <= 10922, u32 n <= 10922, u64 n <= 10922,
 *            u128 n <= 10922, big any n
 * Validated: full, pass, 10923 terms through n = 10922 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A053754_a(idx_t n)
{
    if (n == 1) return 0;
    idx_t r = n - 2;
    unsigned t = 1;
    while (1) {
        unsigned ex = 2 * t - 1;
        if (ex >= 63) return r;
        idx_t block = ((idx_t)1) << ex;
        if (r < block) return block + r;
        r -= block;
        ++t;
    }
}

static seq_t A338252_negated_A317050(idx_t m)
{
    idx_t gray = m ^ (m >> 1);
    seq_t pos = 0, neg = 0;
    seq_t base = 1;
    unsigned i = 0;
    while (gray) {
        if (gray & 1) {
            if (i & 1) neg += base;
            else pos += base;
        }
        base *= 2;
        gray >>= 1;
        i++;
    }
    /* negated value: -(pos - neg) */
    return neg - pos;
}

seq_t a(idx_t n)
{
    return A338252_negated_A317050(A053754_a(n + 1));
}
