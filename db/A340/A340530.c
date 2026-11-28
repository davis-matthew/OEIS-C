/*
 * A340530  Irregular triangle read by rows T(n,k) in which row n has length
 *          is A000070(n-1) and every column k is A006218, (n >= 1, k >= 1).
 * https://oeis.org/A340530
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(m) = A006218(A176206(m)); row n of A176206 lists n-k repeated
 *            p(k) times for k=0..n-1, where p = A000041
 * Range:     u8 n <= 94, u16 n <= 94, u32 n <= 94, u64 n <= 94, u128 n <= 94,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 94 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A340530_MAXK 300

static uint64_t A340530_isqrt(uint64_t n) {
    if (n == 0) return 0;
    uint64_t x = n;
    uint64_t y = (x + 1) / 2;
    while (y < x) {
        x = y;
        y = (x + n / x) / 2;
    }
    return x;
}

static seq_t A340530_A006218(uint64_t n) {
    if (n == 0) return 0;
    uint64_t s = A340530_isqrt(n);
    seq_t result = 0;
    for (uint64_t i = 1; i <= s; i++) {
        result += (seq_t)(n / i);
    }
    result = result * 2 - (seq_t)s * (seq_t)s;
    return result;
}

seq_t a(idx_t n) {
    static int init = 0;
    static uint64_t p[A340530_MAXK + 1];
    static uint64_t sp[A340530_MAXK + 1];
    if (!init) {
        p[0] = 1;
        for (int i = 1; i <= A340530_MAXK; i++) {
            int64_t total = 0;
            for (int k = 1;; k++) {
                int p1 = k * (3 * k - 1) / 2;
                int p2 = k * (3 * k + 1) / 2;
                if (p1 > i) break;
                int sign = (k & 1) ? 1 : -1;
                total += sign * (int64_t)p[i - p1];
                if (p2 <= i) total += sign * (int64_t)p[i - p2];
            }
            p[i] = (uint64_t)total;
        }
        sp[0] = p[0];
        for (int i = 1; i <= A340530_MAXK; i++) sp[i] = sp[i - 1] + p[i];
        init = 1;
    }

    uint64_t m = (uint64_t)n - 1;
    int row = 1;
    while (m >= sp[row - 1]) {
        m -= sp[row - 1];
        row++;
    }
    int k = 0;
    while (m >= p[k]) {
        m -= p[k];
        k++;
    }
    return A340530_A006218((uint64_t)(row - k));
}
