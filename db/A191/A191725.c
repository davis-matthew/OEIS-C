/*
 * A191725  Dispersion of A047208, (numbers >1 and congruent to 0 or 4 mod 5),
 *          by antidiagonals.
 * https://oeis.org/A191725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(i,j) read by antidiagonals (T(1,1)=1, then T(1,2),
 *            T(2,1), ...), where T(i,1) is the i-th number >=1 that is 1,2 or
 *            3 mod 5, and T(i,j+1) = s(T(i,j)) with s(k) = 5*(k/2) for even k
 *            and 5*((k+1)/2)-1 for odd k (s = numbers >1 congruent to 0 or 4
 *            mod 5)
 * Range:     u8 n <= 21, u16 n <= 78, u32 n <= 300, u64 n <= 1176,
 *            u128 n <= 4753, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A191725_s(seq_t k)
{
    if ((k & 1) == 0)
        return (seq_t)5 * (k / 2);
    return (seq_t)5 * ((k + 1) / 2) - 1;
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t count = 0;
    while (count + d < n) {
        count += d;
        ++d;
    }
    idx_t t = n - count;      /* row, 1-based */
    idx_t j = d - t + 1;      /* column, 1-based */

    idx_t k = t - 1;
    seq_t val = (seq_t)(5 * (k / 3) + (k % 3) + 1);
    for (idx_t step = 1; step < j; ++step)
        val = A191725_s(val);
    return val;
}
