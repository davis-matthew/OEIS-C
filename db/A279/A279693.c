/*
 * A279693  Triangle read by rows in which row n lists the elements of the
 *          n-th row of A237048 and then the elements of the same row but in
 *          reverse order.
 * https://oeis.org/A279693
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row r of A237048 has L = floor((sqrt(8r+1)-1)/2) terms, with
 *            T(r,k) = 1 if r >= k(k+1)/2 and k divides r - k(k+1)/2, else 0.
 *            Row r of A279693 is T(r,1..L) followed by T(r,L..1)
 * Range:     u8 n <= 110, u16 n <= 110, u32 n <= 110, u64 n <= 110,
 *            u128 n <= 110, big any n
 * Validated: partial, pass, 110 terms through n = 110 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    idx_t row = 0, len = 0, next = 1, cum = 0;
    while (cum < n) {
        row++;
        if (row >= next) {
            len++;
            next = (len + 1) * (len + 2) / 2;
        }
        cum += 2 * len;
    }
    idx_t p = n - (cum - 2 * len);          /* 1..2*len */
    idx_t col = (p <= len) ? p : (2 * len + 1 - p);
    idx_t start = col * (col + 1) / 2;
    if (row < start)
        return (seq_t)0;
    return (seq_t)(((row - start) % col) == 0 ? 1 : 0);
}
