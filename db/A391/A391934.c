/*
 * A391934  Irregular triangle T(n, k) = Sum_{i=1..1+n} (A003415(k) mod
 *          prime(i))*A002110(i-1), with n >= 0, and 0 <= k < A002110(n), read
 *          by rows.
 * https://oeis.org/A391934
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = Sum_{i=1..n+1} (A003415(k) mod prime(i))*A002110(i-1),
 *            rows n>=0, 0<=k<A002110(n), read by rows
 * Range:     u8 n <= 42, u16 n <= 2562, u32 n <= 32588, u64 n <= 32588,
 *            u128 n <= 32588, big any n
 * Validated: full, pass, 32589 terms through n = 32588 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A391934_deriv(uint64_t m) {
    if (m < 2) return 0;
    uint64_t result = 0, rem = m, p;
    for (p = 2; p * p <= rem; p++) {
        int e = 0;
        while (rem % p == 0) { e++; rem /= p; }
        if (e > 0) result += (m / p) * (uint64_t)e;
    }
    if (rem > 1) result += m / rem;
    return result;
}

seq_t a(idx_t n) {
    static const uint64_t pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    uint64_t idx = (uint64_t)n;
    int row = 0;
    uint64_t P = 1; /* A002110(row) */
    while (idx >= P) {
        idx -= P;
        P *= pr[row];
        row++;
    }
    uint64_t d = A391934_deriv(idx);
    seq_t res = 0;
    uint64_t prim = 1; /* A002110(i-1) */
    int i;
    for (i = 0; i <= row; i++) {
        res += (seq_t)(d % pr[i]) * (seq_t)prim;
        prim *= pr[i];
    }
    return res;
}
