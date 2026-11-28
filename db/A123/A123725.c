/*
 * A123725  Numerators of fractional partial quotients appearing in a
 *          continued fraction for the power series Sum_{n>=0} x^(2^n -
 *          1)/(n+1)^s.
 * https://oeis.org/A123725
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  cofr, frac, sign
 * Formula:   a(n) = (A007814(n) + 2) * (-1)^A073089(n+1) for n >= 1, a(0) = 1
 * Range:     i8 n <= 65537, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A073089_a(idx_t n)
{
    if (n == 1U)
        return (seq_t)0;
    for (;;) {
        if ((n & 3ULL) == 0)
            return (seq_t)1;
        if ((n & 3ULL) == 2)
            return (seq_t)0;
        unsigned mod8 = (unsigned)(n & 7ULL);
        if (mod8 == 3)
            return (seq_t)1;
        if (mod8 == 7)
            return (seq_t)0;
        unsigned mod16 = (unsigned)(n & 15ULL);
        if (mod16 == 5)
            return (seq_t)1;
        if (mod16 == 13)
            return (seq_t)0;
        n = ((n - 1ULL) >> 1) + 1ULL;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) {
        return (seq_t)1;
    }
    idx_t m = n;
    unsigned e = 0;
    while ((m & 1ULL) == 0ULL) {
        m >>= 1;
        e++;
    }
    seq_t v = (seq_t)e + 2;
    if (A073089_a(n + 1) != (seq_t)0)
        v = -v;
    return v;
}
