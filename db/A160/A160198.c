/*
 * A160198  a(n) = min(A122458(n), A159885(n)).
 * https://oeis.org/A160198
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = min(A122458(n), A159885(n)); computed by iterating f(x) =
 *            odd part of 3x+1 from 2n+1 until f^k(x) < 2n+1 or
 *            popcount(f^k(x)) <= popcount(n)
 * Range:     u8 n <= 36, u16 n <= 526, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static int A160198_pop(seq_t x)
{
    int c = 0;
    while (x) {
        x &= x - 1;
        ++c;
    }
    return c;
}

seq_t a(idx_t n)
{
    seq_t start = (seq_t)n * 2 + 1;
    int pc_n = A160198_pop((seq_t)n);
    seq_t x = start;
    seq_t k = 0;

    while (x >= start && A160198_pop(x) > pc_n) {
        seq_t t = x * 3 + 1;
        while ((t & 1) == 0) t >>= 1;
        x = t;
        ++k;
    }
    return k;
}
