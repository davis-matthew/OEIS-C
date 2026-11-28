/*
 * A279341  a(1) = 0, a(2) = 1, for n > 2, if A079559(n) = 0, a(n) =
 *          2*a(A256992(n)), otherwise a(n) = 1 + 2*a(A256992(n)).
 * https://oeis.org/A279341
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=0, a(2)=1; for n>2, a(n) = 2*a(A256992(n)) + (1 if n is in
 *            A005187 else 0), where A005187(k)=2k-popcount(k)
 * Range:     u8 n <= 130, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A279341_f(idx_t k) {
    idx_t p = 0, t = k;
    while (t) { p += t & 1; t >>= 1; }
    return 2 * k - p;
}

seq_t a(idx_t n) {
    int bits[128];
    int cnt = 0;
    while (n > 2) {
        idx_t lo = 1, hi = n;
        while (lo < hi) {
            idx_t mid = lo + (hi - lo) / 2;
            if (A279341_f(mid) >= n) hi = mid; else lo = mid + 1;
        }
        idx_t k = lo;
        if (A279341_f(k) == n) {
            bits[cnt++] = 1;
            n = k;
        } else {
            bits[cnt++] = 0;
            n = n - (k - 1);
        }
    }
    seq_t r = (n == 2) ? (seq_t)1 : (seq_t)0;
    while (cnt > 0) {
        --cnt;
        r = r * 2 + (seq_t)bits[cnt];
    }
    return r;
}
