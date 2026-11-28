/*
 * A151994  For k=A079523(n),n>=2, let {S_k} be the minimal recursive sequence
 *          beginning with k similar to N with respect to property of integer
 *          to be or not to be in A079523. Then a(n) is the point of
 *          confluence of {S_k} with {S_5}.
 * https://oeis.org/A151994
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   search. S_k(1) = k, and S_k(i+1) is the smallest integer >
 *            S_k(i) that is in A079523 exactly when i+1 is in A079523. Step
 *            S_k and S_5 together, index by index, and return the first
 *            common value at the same index, with k = A079523(n)
 * Range:     u8 n <= 10, u16 n <= 10, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A151994_inA(seq_t v) {
    int c = 0;
    while ((v & 1) != 0) { c++; v >>= 1; }
    return c & 1;
}

static int A151994_inAidx(idx_t v) {
    int c = 0;
    while ((v & 1) != 0) { c++; v >>= 1; }
    return c & 1;
}

static seq_t A151994_next(seq_t v, idx_t i) {
    int want = A151994_inAidx(i);
    do {
        v++;
    } while (A151994_inA(v) != want);
    return v;
}

seq_t a(idx_t n) {
    idx_t found = 0, x = 1;
    for (;; ++x) {
        if (A151994_inAidx(x)) {
            ++found;
            if (found == n) break;
        }
    }
    seq_t p = 5, q = (seq_t)x;
    idx_t i = 1;
    while (p != q) {
        ++i;
        p = A151994_next(p, i);
        q = A151994_next(q, i);
    }
    return p;
}
