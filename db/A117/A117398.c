/*
 * A117398  Matrix log of triangle A117396.
 * https://oeis.org/A117398
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Sum_{t=1..n-k} p(t), with p(1) = k+1 and, for t >= 2, *
 *            p(t) = (t-2)! * ( (t-1)*C(k+t,t) - C(k+t,t-1) ); T(n,n) = 0. *
 *            (A117396 = A^{-1}, A f = x(1-x)^{-1} o (1 - x^2 D) o x(1-x)
 *            acting on column * g.f.s, so log A117396 = (x(1-x))^{-1}
 *            Sum_{j>=1} (x^2 D)^j/j (x(1-x)).) * a(n) = T(r,c) re...
 * Range:     i8 n <= 27, i16 n <= 54, i32 n <= 105, i64 n <= 253,
 *            i128 n <= 665, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((idx_t)((r + 1) * (r + 2) / 2) <= n)
        ++r;
    idx_t c = n - r * (r + 1) / 2;
    if (c >= r)
        return (seq_t)0;

    idx_t e = r - c;
    seq_t K = (seq_t)c;
    seq_t S = K + 1;          /* p(1) */
    seq_t Bprev = K + 1;      /* C(k+1,1) */
    seq_t fact = 1;           /* (t-2)! */

    for (idx_t t = 2; t <= e; t++) {
        if (t >= 3)
            fact *= (seq_t)(t - 2);
        seq_t num = Bprev * (K + (seq_t)t);   /* = t*C(k+t,t) = (k+1)*C(k+t,t-1) */
        seq_t B = num / (seq_t)t;             /* C(k+t,t) */
        seq_t Bm = num / (K + 1);             /* C(k+t,t-1) */
        seq_t bracket = (seq_t)(t - 1) * B - Bm;
        S += fact * bracket;
        Bprev = B;
    }
    return S;
}
