/*
 * A191739  Dispersion of A008854, (numbers >1 and congruent to 0 or 1 or 4
 *          mod 5), by antidiagonals.
 * https://oeis.org/A191739
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   dispersion of s(n)=A008854(n+2) (numbers >1 congruent to 0,1,4
 *            mod 5), read by antidiagonals: T(i,1) = i-th positive integer
 *            not in s (1, then those = 2,3 mod 5), T(i,j+1) = s(T(i,j)); a(n)
 *            = T(i,j) with the antidiagonal order
 *            (1,1),(1,2),(2,1),(1,3),(2,2),(3,1),
 * Range:     u8 n <= 45, u16 n <= 190, u32 n <= 861, u64 n <= 3655,
 *            u128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A008854_s(seq_t x)
{
    /* s(x) = A008854(x+2): 5*floor((x+1)/3) + {0,1,4}[(x+1) mod 3] */
    seq_t m1 = x + 1;
    seq_t base = 5 * (m1 / 3);
    seq_t r = m1 % 3;
    if (r == 0) return base;
    if (r == 1) return base + 1;
    return base + 4;
}

static seq_t A191739_row_start(idx_t i)
{
    if (i == 1) return 1;
    idx_t k = i - 2;
    return (seq_t)5 * (seq_t)(k / 2) + 2 + (seq_t)(k % 2);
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

    seq_t val = A191739_row_start(i);
    for (idx_t step = 1; step < j; ++step)
        val = A008854_s(val);
    return val;
}
