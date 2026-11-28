/*
 * A246208  Permutation of nonnegative integers: a(0) = 0, a(1) = 1, and for n
 *          > 1, if A117966(n) < 1, a(n) = 2*a(-(A117966(n))), otherwise a(n)
 *          = 1 + 2*a(A117966(n)-1).
 * https://oeis.org/A246208
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0, a(1)=1; for n>1, with v=A117966(n): a(n) = 2*a(-v) if
 *            v<1, else 1+2*a(v-1)
 * Range:     u8 n <= 27, u16 n <= 252, u32 n <= 2295, u64 n <= 6561,
 *            u128 n <= 6561, big any n
 * Validated: full, pass, 6562 terms through n = 6561 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static __int128 A117966_v(idx_t n)
{
    __int128 val = 0, p = 1;
    while (n > 0) {
        int d = (int)(n % 3);
        n /= 3;
        if (d == 1) val += p;
        else if (d == 2) val -= p;
        p *= 3;
    }
    return val;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    __int128 v = A117966_v(n);
    if (v < 1) {
        return (seq_t)2 * a((idx_t)(-v));
    } else {
        return (seq_t)1 + (seq_t)2 * a((idx_t)(v - 1));
    }
}
