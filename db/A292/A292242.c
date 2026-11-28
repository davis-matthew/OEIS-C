/*
 * A292242  Number of trailing 2-digits in ternary representation of
 *          A254103(n).
 * https://oeis.org/A292242
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007949(1+A254103(n)); A254103(0)=0,
 *            A254103(2n)=3*A254103(n)-1,
 *            A254103(2n+1)=floor(3*(1+A254103(n))/2)
 * Range:     u8 n <= 63, u16 n <= 2047, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A292242_A254103(idx_t n)
{
    seq_t v = 0;
    if (n == 0) return v;
    int h = 63;
    while (!((n >> h) & 1)) h--;
    for (int i = h; i >= 0; i--) {
        if ((n >> i) & 1) {
            v = ((seq_t)3 * (v + (seq_t)1)) / (seq_t)2;
        } else {
            v = (seq_t)3 * v - (seq_t)1;
        }
    }
    return v;
}

seq_t a(idx_t n)
{
    seq_t w = A292242_A254103(n) + (seq_t)1;
    seq_t count = 0;
    while (w % 3 == 0) {
        count++;
        w /= 3;
    }
    return count;
}
