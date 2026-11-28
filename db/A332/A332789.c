/*
 * A332789  First differences of the iterated Beatty sequence A007069.
 * https://oeis.org/A332789
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007069(n+1) - A007069(n), where A007069(n) =
 *            floor(sqrt(2)*floor(sqrt(2)*n))
 * Range:     u8 n <= 7, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A332789_isqrt(seq_t x) {
    if (x == 0) return 0;
    seq_t guess = x;
    seq_t next;
    while (1) {
        next = (guess + x / guess) / 2;
        if (next >= guess) break;
        guess = next;
    }
    return guess;
}

static seq_t A332789_A007069(seq_t n) {
    seq_t m1 = A332789_isqrt((seq_t)2 * n * n);
    seq_t m2 = A332789_isqrt((seq_t)2 * m1 * m1);
    return m2;
}

seq_t a(idx_t n) {
    seq_t k = (seq_t)n;
    return A332789_A007069(k + 1) - A332789_A007069(k);
}
