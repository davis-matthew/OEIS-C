/*
 * A191738  Dispersion of A047222, (numbers >1 and congruent to 0 or 2 or 3
 *          mod 5), by antidiagonals.
 * https://oeis.org/A191738
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(i,1) = i-th number >= 1 not congruent to 0, 2 or 3 mod 5
 *            (1,4,6,9,11,...), T(i,j+1) = s(T(i,j)) where s(k) =
 *            floor((5k+1)/3) is the k-th number >1 congruent to 0, 2 or 3 mod
 *            5 (A047222); a(n) reads T by antidiagonals, T(1,d), T(2,d-1),
 *            ..., T(d,1)
 * Range:     u8 n <= 56, u16 n <= 211, u32 n <= 904, u64 n <= 3656,
 *            u128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t cnt = 0;
    while (cnt + d < n) {
        cnt += d;
        ++d;
    }
    idx_t i = n - cnt;
    idx_t j = d - i + 1;

    seq_t x;
    if (i & 1)
        x = (seq_t)5 * (seq_t)((i - 1) / 2) + 1;
    else
        x = (seq_t)5 * (seq_t)(i / 2) - 1;

    for (idx_t k = 1; k < j; ++k) {
        /* (5x+1)/3 computed without overflowing: x = 3q + r */
        seq_t q = x / 3;
        seq_t r = x % 3;
        x = (seq_t)5 * q + ((seq_t)5 * r + 1) / 3;
    }

    return x;
}
