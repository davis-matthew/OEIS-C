/*
 * A043362  Duplicate of A023735.
 * https://oeis.org/A043362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th number with exactly two 3's in base 5 (A043362 =
 *            A023735); computed by combinatorial unranking by digit length
 * Range:     i8 n <= 12, i16 n <= 18, i32 n <= 18, i64 n <= 18, i128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

typedef unsigned __int128 A043362_u128;

static A043362_u128 A043362_ways(int r, int t) {
    if (t < 0 || t > r) return 0;
    A043362_u128 c;
    if (t == 0) c = 1;
    else if (t == 1) c = (A043362_u128)r;
    else c = (A043362_u128)r * (A043362_u128)(r - 1) / 2;
    for (int i = 0; i < r - t; i++) c *= 4;
    return c;
}

seq_t a(idx_t n) {
    A043362_u128 k = (A043362_u128)n;
    int L = 2;
    for (;; L++) {
        A043362_u128 total = 0;
        for (int d = 1; d <= 4; d++)
            total += A043362_ways(L - 1, 2 - (d == 3 ? 1 : 0));
        if (k > total) k -= total;
        else break;
    }
    seq_t val = 0;
    int t = 2;
    for (int pos = 0; pos < L; pos++) {
        int r = L - 1 - pos;
        int d = (pos == 0) ? 1 : 0;
        for (; d <= 4; d++) {
            A043362_u128 c = A043362_ways(r, t - (d == 3 ? 1 : 0));
            if (k <= c) break;
            k -= c;
        }
        if (d == 3) t--;
        val = val * 5 + d;
    }
    return val;
}
