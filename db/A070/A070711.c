/*
 * A070711  Duplicate of A070492.
 * https://oeis.org/A070711
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n^3 mod 30
 * Range:     i8 n <= 77, i16 n <= 77, i32 n <= 77, i64 n <= 77, i128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A070492_a(idx_t n)
{
    unsigned long long r = n % 30ULL;
    r = (r * r * r) % 30ULL;
    return (seq_t)r;
}

seq_t a(idx_t n)
{
    return A070492_a(n);
}
