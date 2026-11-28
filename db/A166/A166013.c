/*
 * A166013  Inverse permutation to A138606.
 * https://oeis.org/A166013
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = inverse permutation of A138606: if n = 2j-1 is odd, a(n)
 *            is the position of the j-th odd number in A138606; if n = 2j is
 *            even, the position of the j-th even number. Found by walking the
 *            Fibonacci-sized groups (odd, even, odd, ...)
 * Range:     u8 n <= 223, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    int want_odd = (int)(m & 1) != 0;
    seq_t j = want_odd ? (m + 1) / 2 : m / 2;   /* rank among odds or evens */

    seq_t total = 0, used_odds = 0, used_evens = 0;
    seq_t f_prev = 0, f_cur = 1;
    int group_odd = 1;

    while (1) {
        seq_t size = f_cur;
        if (group_odd && want_odd) {
            if (j <= used_odds + size) return total + (j - used_odds);
        } else if (!group_odd && !want_odd) {
            if (j <= used_evens + size) return total + (j - used_evens);
        }
        total += size;
        if (group_odd) used_odds += size; else used_evens += size;
        seq_t nx = f_prev + f_cur;
        f_prev = f_cur;
        f_cur = nx;
        group_odd = !group_odd;
    }
}
