/*
 * A192341  Coefficient of x in the reduction of n-th polynomial at A158985 by
 *          x^2->x+1.
 * https://oeis.org/A192341
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   with p(1)=x+1 and p(k+1)=p(k)^2+1 reduced by x^2->x+1,
 *            p(k)=u(k)+v(k)x: u(k+1)=u^2+v^2+1, v(k+1)=2uv+v^2, u(1)=v(1)=1;
 *            a(n)=v(n)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

typedef seq_t A192341_t;

seq_t a(idx_t n)
{
    seq_t u = 1, v = 1;
    for (idx_t i = 1; i < n; ++i) {
        seq_t nu = u * u + v * v + 1;
        seq_t nv = 2 * u * v + v * v;
        u = nu;
        v = nv;
    }
    return v;
}
