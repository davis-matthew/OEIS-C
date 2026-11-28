/*
 * A022801  n-th Lucas number (A000204(n)) + n-th non-Lucas number
 *          (A090946(n+1)).
 * https://oeis.org/A022801
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A000204(n) + A090946(n+1), with A000204(n) = A000204(n-1)
 *            + A000204(n-2), A000204(1) = 1, A000204(2) = 3; A090946(m) =
 *            m-th non-Lucas number, with 0 as the first term and Lucas
 *            numbers 1, 3, 4, 7, ... removed (found by shifting the count
 *            past each Lucas number)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A022801_lucas(idx_t n)
{
    seq_t x = 2;
    seq_t y = 1;
    idx_t i;
    if (n == 0) return x;
    for (i = 1; i < n; i++) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return y;
}

/* m-th non-Lucas number, m >= 1 (a(1) = 0) */
static seq_t A022801_nonlucas(seq_t m)
{
    seq_t v = m - 1;
    seq_t p = 1;
    seq_t c = 3;
    /* p = 1 is the first Lucas number (excluded), then 3, 4, 7, ... */
    if (p <= v) v++;
    while (c <= v) {
        seq_t nx;
        v++;
        nx = p + c;
        if (nx < c) break; /* overflow guard */
        p = c;
        c = nx;
    }
    return v;
}

seq_t a(idx_t n)
{
    return A022801_lucas(n) + A022801_nonlucas((seq_t)n + 1);
}
