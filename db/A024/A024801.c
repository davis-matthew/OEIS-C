/*
 * A024801  Position of n^2 + 5 in A000408.
 * https://oeis.org/A024801
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k <= n^2+5 with k in A000408 (sum of three
 *            nonzero squares); k is counted iff k = 4^a*m with m % 8 != 7 and
 *            m not in {1,2,5,10,13,25,37,58,85,130}
 * Range:     u8 n <= 18, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A024801_ok(uint64_t m) {
    static const uint64_t ex[10] = {1,2,5,10,13,25,37,58,85,130};
    int i;
    while (m % 4 == 0) m /= 4;
    if (m % 8 == 7) return 0;
    for (i = 0; i < 10; i++) if (m == ex[i]) return 0;
    return 1;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n * (uint64_t)n + 5, k, c = 0;
    for (k = 1; k <= N; k++) if (A024801_ok(k)) c++;
    return (seq_t)c;
}
