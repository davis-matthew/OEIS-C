/*
 * A191741  Dispersion of A047217, (numbers >1 and congruent to 0 or 1 or 2
 *          mod 5), by antidiagonals.
 * https://oeis.org/A191741
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(i,1) = 1 if i=1, else 5*floor((i-2)/2) + 3 + (i-2)%2; T(i,j+1)
 *            = s(T(i,j)) with s(m) = 5*floor((m+1)/3) + (m+1)%3 (the m-th
 *            number >1 that is 0,1,2 mod 5); a(n) = T(i,j) read by
 *            antidiagonals: i = t, j = d-t+1
 * Range:     u8 n <= 46, u16 n <= 210, u32 n <= 903, u64 n <= 3656,
 *            u128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A047217_a(idx_t n)
{
    idx_t t = n - 1;
    idx_t k = t / 3;
    idx_t r = t % 3;
    return (seq_t)5 * (seq_t)k + (seq_t)r;
}

static seq_t col_start(idx_t i)
{
    if (i == 1) return (seq_t)1;
    idx_t k = i - 2;
    return (seq_t)5 * (seq_t)(k / 2) + (seq_t)3 + (seq_t)(k % 2);
}

/* m-th term of S = numbers >1 congruent to 0,1,2 mod 5; S(m) = A047217(m+2) */
static seq_t next_s(seq_t m)
{
    seq_t y = m + 1;
    return (seq_t)5 * (y / 3) + (y % 3);
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t count = 0;
    while (count + d < n) {
        count += d;
        ++d;
    }
    idx_t t = n - count;
    idx_t i = t;
    idx_t j = d - t + 1;

    seq_t val = col_start(i);
    for (idx_t step = 1; step < j; ++step)
        val = next_s(val);
    return val;
}
