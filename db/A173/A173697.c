/*
 * A173697  a(n) = ceiling(A013984(n)/2).
 * https://oeis.org/A173697
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, less
 * Formula:   a(n) = ceiling(A013984(n)/2), where A013984(n) =
 *            A013984(n-2)+A013984(n-3)+...+A013984(n-7), A013984(0) = 1,
 *            A013984(1) = 0 (negative indices count as 0). Each A013984 term
 *            is kept as 2*h + p (p = 0 or 1), so no intermediate value is
 *            larger than about a(n)
 * Range:     u8 n <= 16, u16 n <= 27, u32 n <= 51, u64 n <= 99, u128 n <= 195,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    /* h[k], p[k] describe f(i-1-k) = 2*h[k] + p[k] for k = 0..6 */
    seq_t h[7];
    unsigned p[7];
    int k;
    for (k = 0; k < 7; ++k) { h[k] = 0; p[k] = 0; }

    seq_t hc = 0;      /* f(0) = 1 = 2*0 + 1 */
    unsigned pc = 1;
    if (n == 0) return hc + pc;

    h[0] = 0; p[0] = 1;  /* f(0) */
    for (idx_t i = 1; i <= n; ++i) {
        seq_t hv = 0;
        unsigned pv = 0;
        if (i != 1) {
            unsigned ps = 0;
            for (k = 1; k < 7; ++k) { hv += h[k]; ps += p[k]; }
            hv += (seq_t)(ps / 2);
            pv = ps % 2;
        }
        for (k = 6; k > 0; --k) { h[k] = h[k-1]; p[k] = p[k-1]; }
        h[0] = hv; p[0] = pv;
        hc = hv; pc = pv;
    }
    return hc + pc;
}
