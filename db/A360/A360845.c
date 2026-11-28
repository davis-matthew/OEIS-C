/*
 * A360845  Triangle read by rows: T(n,k) is the state of the k-th light after
 *          n steps of the light switch problem, 1 <= k <= A003418(n).
 * https://oeis.org/A360845
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = (Sum_{d|k, d<=n} 1) mod 2, row n has length lcm(1..n);
 *            a(idx) is read by rows
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A360845_gcd(uint64_t a, uint64_t b) {
    while (b) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n) {
    uint64_t row = 1;
    unsigned __int128 L = 1;
    unsigned __int128 cum = 0;
    unsigned __int128 target = (unsigned __int128)n;

    while (cum + L < target) {
        cum += L;
        row++;
        uint64_t g = A360845_gcd((uint64_t)(L % row), row);
        L = L / g * row;
    }

    uint64_t k = (uint64_t)(target - cum);
    uint64_t count = 0;
    for (uint64_t d = 1; d <= k / d; d++) {
        if (k % d == 0) {
            if (d <= row) count++;
            uint64_t d2 = k / d;
            if (d2 != d && d2 <= row) count++;
        }
    }
    return (seq_t)(count & 1);
}
