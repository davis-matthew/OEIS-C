/*
 * A023699  Numbers with a single 2 in their ternary expansion.
 * https://oeis.org/A023699
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = the nth positive integer whose base‑3 expansion contains
 *            exactly one digit 2
 * Range:     u8 n <= 85, u16 n <= 6144, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 7856
 * Validated: full, timeout, 7856 terms through n = 7856 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static int has_single_two(seq_t x)
{
    idx_t twos = 0;
    while (x)
    {
        if ((x % (seq_t)3) == (seq_t)2)
        {
            ++twos;
            if (twos > 1)
                return 0;
        }
        x /= (seq_t)3;
    }
    return twos == 1;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    idx_t count = 0;
    seq_t val = 1;
    while (1)
    {
        if (has_single_two(val))
        {
            ++count;
            if (count == n)
                return val;
        }
        ++val;
    }
}
