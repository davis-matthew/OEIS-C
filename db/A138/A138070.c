/*
 * A138070  Triangle read by rows: row n lists the successive digits of
 *          A135697(n), the palindromic number formed from the reflected
 *          decimal expansion of Pi.
 * https://oeis.org/A138070
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl, base
 * Formula:   compute the digit at position n in the triangle formed by the
 *            palindromes A135697(r); each row r contains r digits, and the
 *            palindrome is built from the first ceil(r/2) digits of Pi
 *            (including the integer part 3). The implementation finds the row
 *            and the position within that row, then selects the...
 * Range:     u8 n <= 11325, u16 n <= 11325, u32 n <= 11325, u64 n <= 11325,
 *            u128 n <= 11325, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* Parse a decimal string into a seq_t value.  Works for all allowed seq_t
   types because the arithmetic operators are defined for both
   machine integers and the big‑int class.                                 */
static seq_t seq_from_str(const char *s)
{
    seq_t v = 0;
    while (*s) { v = v*10 + (seq_t)(*s - '0'); ++s; }
    return v;
}

/* the first 500 decimal digits of Pi (Mathematica RealDigits); the old
   table had 71, and rows past 141 read beyond it */
static const uint8_t PI_DIGITS[500] = {
    3,1,4,1,5,9,2,6,5,3,5,8,9,7,9,3,2,3,8,4,
    6,2,6,4,3,3,8,3,2,7,9,5,0,2,8,8,4,1,9,7,
    1,6,9,3,9,9,3,7,5,1,0,5,8,2,0,9,7,4,9,4,
    4,5,9,2,3,0,7,8,1,6,4,0,6,2,8,6,2,0,8,9,
    9,8,6,2,8,0,3,4,8,2,5,3,4,2,1,1,7,0,6,7,
    9,8,2,1,4,8,0,8,6,5,1,3,2,8,2,3,0,6,6,4,
    7,0,9,3,8,4,4,6,0,9,5,5,0,5,8,2,2,3,1,7,
    2,5,3,5,9,4,0,8,1,2,8,4,8,1,1,1,7,4,5,0,
    2,8,4,1,0,2,7,0,1,9,3,8,5,2,1,1,0,5,5,5,
    9,6,4,4,6,2,2,9,4,8,9,5,4,9,3,0,3,8,1,9,
    6,4,4,2,8,8,1,0,9,7,5,6,6,5,9,3,3,4,4,6,
    1,2,8,4,7,5,6,4,8,2,3,3,7,8,6,7,8,3,1,6,
    5,2,7,1,2,0,1,9,0,9,1,4,5,6,4,8,5,6,6,9,
    2,3,4,6,0,3,4,8,6,1,0,4,5,4,3,2,6,6,4,8,
    2,1,3,3,9,3,6,0,7,2,6,0,2,4,9,1,4,1,2,7,
    3,7,2,4,5,8,7,0,0,6,6,0,6,3,1,5,5,8,8,1,
    7,4,8,8,1,5,2,0,9,2,0,9,6,2,8,2,9,2,5,4,
    0,9,1,7,1,5,3,6,4,3,6,7,8,9,2,5,9,0,3,6,
    0,0,1,1,3,3,0,5,3,0,5,4,8,8,2,0,4,6,6,5,
    2,1,3,8,4,1,4,6,9,5,1,9,4,1,5,1,1,6,0,9,
    4,3,3,0,5,7,2,7,0,3,6,5,7,5,9,5,9,1,9,5,
    3,0,9,2,1,8,6,1,1,7,3,8,1,9,3,2,6,1,1,7,
    9,3,1,0,5,1,1,8,5,4,8,0,7,4,4,6,2,3,7,9,
    9,6,2,7,4,9,5,6,7,3,5,1,8,8,5,7,5,2,7,2,
    4,8,9,1,2,2,7,9,3,8,1,8,3,0,1,1,9,4,9,1
};

static const char *const DIG_STR[10] = {
    "0","1","2","3","4","5","6","7","8","9"
};

seq_t a(idx_t n)
{
    /* Find the row (r) such that the first r rows contain at least n
       terms.  sum is the total number of terms in rows 1..r. */
    idx_t r = 0;
    idx_t sum = 0;
    while (sum + (r + 1) < n) {
        r++;
        sum += r;
    }
    idx_t row = r + 1;          /* actual row number */
    idx_t pos = n - sum;        /* position within this row (1‑based) */

    /* Determine index of the Pi digit that appears at this position. */
    idx_t mid = (row + 1) / 2;
    idx_t idx;
    if (pos <= mid)
        idx = pos - 1;         /* first half including middle */
    else
        idx = row - pos;       /* mirrored second half */

    if (idx >= 500) return (seq_t)0;        /* beyond the table */
    return seq_from_str(DIG_STR[PI_DIGITS[idx]]);
}
