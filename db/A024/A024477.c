/*
 * A024477  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [ (n+1)/2 ],
 *          s = (Lucas numbers), t = A014306.
 * https://oeis.org/A024477
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} L(i)*t(n+1-i), k = floor((n+1)/2), L = Lucas
 *            numbers (L(1)=1, L(2)=3, L(i)=L(i-1)+L(i-2)), t = A014306
 *            (t(m)=0 if m = j(j+1)(j+2)/6, else 1)
 * Range:     u8 n <= 19, u16 n <= 42, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A014306_t(idx_t m) {
    idx_t j = 0;
    for (;;) {
        unsigned __int128 p = (unsigned __int128)j * (j + 1) * (j + 2) / 6;
        if (p == (unsigned __int128)m) return 0;
        if (p > (unsigned __int128)m) return 1;
        j++;
    }
}

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    seq_t cur = 1, nxt = 3; /* L(1), L(2) */
    seq_t sum = 0;
    for (idx_t i = 1; i <= k; i++) {
        if (A014306_t(n + 1 - i)) sum += cur;
        seq_t tmp = cur + nxt;
        cur = nxt;
        nxt = tmp;
    }
    return sum;
}
