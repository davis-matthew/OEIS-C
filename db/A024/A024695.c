/*
 * A024695  s(1)s(n) + s(2)s(n-1) + ... + s(k)s(n+1-k), where k = [ (n+1)/2 ],
 *          s = A014306.
 * https://oeis.org/A024695
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*s(n+1-i), k = floor((n+1)/2), s =
 *            A014306 (s(m)=0 if m = j(j+1)(j+2)/6, else 1)
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A024695_tet(idx_t m) {
    unsigned __int128 p = (unsigned __int128)m * (m + 1);
    p *= (m + 2);
    p /= 6;
    return (seq_t)p;
}

static int A024695_s(idx_t n) {
    if (n == 0 || n == 1 || n == 4 || n == 10 || n == 20) return 0;
    idx_t low = 0, high = 1;
    while ((unsigned __int128)A024695_tet(high) <= (unsigned __int128)n) high <<= 1;
    while (low <= high) {
        idx_t mid = low + ((high - low) >> 1);
        unsigned __int128 v = (unsigned __int128)A024695_tet(mid);
        if (v == (unsigned __int128)n) return 0;
        else if (v < (unsigned __int128)n) low = mid + 1;
        else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return 1;
}

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    idx_t cnt = 0;
    for (idx_t i = 1; i <= k; i++) {
        if (A024695_s(i) && A024695_s(n + 1 - i)) cnt++;
    }
    return (seq_t)cnt;
}
