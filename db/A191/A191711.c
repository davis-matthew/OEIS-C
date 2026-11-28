/*
 * A191711  Dispersion of A001068, (numbers >1 and congruent to 0, 1, 2, or 3
 *          mod 5), by antidiagonals.
 * https://oeis.org/A191711
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(i,1) = 1 if i=1, else 5i-6; T(i,j+1) = b(T(i,j)) with b(m) =
 *            floor(5(m+1)/4) (A001068 without its terms 0 and 1); read by
 *            antidiagonals: a(n) = T(i,j), where the antidiagonal order is
 *            T(1,1); T(1,2),T(2,1); T(1,3),T(2,2),T(3,1);
 * Range:     u8 n <= 124, u16 n <= 824, u32 n <= 4098, u64 n <= 5050,
 *            u128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A191711_b(seq_t m)
{
    seq_t t = m + 1;
    return (t / 4) * 5 + ((t % 4) * 5) / 4;
}

seq_t a(idx_t n)
{
    idx_t k = 1;
    idx_t prev = 0;
    while (prev + k < n) {
        prev += k;
        k++;
    }
    idx_t idx = n - prev;      /* 1-based position in antidiagonal: row i */
    idx_t i = idx;
    idx_t j = k - idx + 1;     /* column */

    seq_t v;
    if (i == 1)
        v = 1;
    else
        v = (seq_t)i * 5 - 6;

    for (idx_t s = 1; s < j; s++)
        v = A191711_b(v);
    return v;
}
