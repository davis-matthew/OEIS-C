/*
 * A195573  Hypotenuses of primitive Pythagorean triples in A195571 and
 *          A195572.
 * https://oeis.org/A195573
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 102*a(n-3) - a(n-6) for n>=7, a(1)=1, a(2)=41, a(3)=61,
 *            a(4)=101, a(5)=4181, a(6)=6221
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    static const seq_t init[6] = {
        (seq_t)1, (seq_t)41, (seq_t)61, (seq_t)101, (seq_t)4181, (seq_t)6221
    };
    if (n <= 6)
        return init[(int)(n - 1)];

    seq_t buf[6];
    for (int i = 0; i < 6; ++i)
        buf[i] = init[i];

    seq_t t = 0;
    for (idx_t k = 7; k <= n; ++k)
    {
        t = buf[3] * (seq_t)102 - buf[0];
        for (int i = 0; i < 5; ++i)
            buf[i] = buf[i + 1];
        buf[5] = t;
    }
    return t;
}
