/*
 * A273493  a(n) = A245327(n) + A245328(n).
 * https://oeis.org/A273493
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = p+q where p/q = f(n) in lowest terms, f(1)=1,
 *            f(2n)=1/(f(n)+1), f(2n+1)=f(n)+1 (A245327(n)+A245328(n))
 * Range:     u8 n <= 2047, u16 n <= 4099, u32 n <= 4099, u64 n <= 4099,
 *            u128 n <= 4099, big any n
 * Validated: full, pass, 4099 terms through n = 4099 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t p = 1, q = 1;
    int top = 63;
    while (top > 0 && !((n >> top) & 1)) top--;
    for (int i = top - 1; i >= 0; i--) {
        if ((n >> i) & 1) {
            p = p + q;
        } else {
            seq_t np = q;
            q = p + q;
            p = np;
        }
    }
    return p + q;
}
