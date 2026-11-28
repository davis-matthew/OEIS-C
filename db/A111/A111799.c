/*
 * A111799  Triangle T(h, w) = number of rotes of height h and wayage w.
 * https://oeis.org/A111799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(h,w) = f(s(h-1),w) - f(s(h-2),w) with f(k,w) = C(k,w)*k^w,
 *            s(-1)=0, s(0)=1, s(1)=2, s(2)=9, s(3)=10^9 (s(h) =
 *            (s(h-1)+1)^s(h-1)); T(0,0)=1; rows are flattened with
 *            w=1..s(h-1) for h>=1
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A111799_f(seq_t k, idx_t w)
{
    /* C(k,w) * k^w */
    if ((seq_t)w > k) return (seq_t)0;
    seq_t c = 1;
    for (idx_t i = 0; i < w; i++) {
        c = c * (k - (seq_t)i) / ((seq_t)i + 1);
    }
    seq_t r = c;
    for (idx_t i = 0; i < w; i++) r = r * k;
    return r;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    seq_t k, kp;
    idx_t w;
    if (n == 2) { k = 1; kp = 0; w = 1; }
    else if (n <= 4) { k = 2; kp = 1; w = n - 2; }
    else if (n <= 13) { k = 9; kp = 2; w = n - 4; }
    else {
        k = 1000000000; kp = 9; w = n - 13;
        if (w > 1000000000ULL) return (seq_t)0;
    }
    return A111799_f(k, w) - A111799_f(kp, w);
}
