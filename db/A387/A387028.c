/*
 * A387028  a(n) is the minimum value where A262690(k) >= n^2 for all k >=
 *          a(n).
 * https://oeis.org/A387028
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + max{k : A262690(k) = (n-1)^2}, found by searching k
 *            downward from 4*n^2 (a(n) <= 4*n^2); a(1) = 1
 * Range:     u8 n <= 12, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

static int A387028_two_squares(uint64_t m) {
    uint64_t p;
    while (m % 2 == 0) m /= 2;
    for (p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            if (p % 4 == 3 && (e & 1)) return 0;
        }
    }
    if (m > 1 && m % 4 == 3) return 0;
    return 1;
}

static int A387028_A002828(uint64_t m) {
    uint64_t r;
    if (m == 0) return 0;
    r = isqrt_u64(m);
    if (r * r == m) return 1;
    if (A387028_two_squares(m)) return 2;
    while (m % 4 == 0) m /= 4;
    if (m % 8 == 7) return 4;
    return 3;
}

/* true if A262690(k) == root*root (root >= 1) */
static int A387028_eq(uint64_t k, uint64_t root) {
    uint64_t r;
    int target = A387028_A002828(k) - 1;
    for (r = isqrt_u64(k); r >= root; r--) {
        if (A387028_A002828(k - r * r) == target) return r == root;
        if (r == 0) break;
    }
    return 0;
}

seq_t a(idx_t n) {
    uint64_t m, s, k;
    if (n <= 1) return (seq_t)1;
    m = (uint64_t)n - 1;
    s = m * m;
    for (k = 4 * (uint64_t)n * (uint64_t)n; k >= s; k--) {
        if (A387028_eq(k, m)) return (seq_t)(k + 1);
    }
    return (seq_t)(s + 1);
}
