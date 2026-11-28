/*
 * A289618  a(n) = A289617(n) - A046645(n) = A005187(A001222(n)) - A046645(n).
 * https://oeis.org/A289618
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005187(A001222(n)) - A046645(n), where A005187(m) =
 *            Sum_{k>=0} floor(m/2^k) and A046645(n) = Sum_{p^e||n} (2e -
 *            popcount(e))
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n < 1) return 0;
    uint64_t m = (uint64_t)n;
    uint64_t omega = 0;
    seq_t sub = 0;
    for (uint64_t d = 2; d * d <= m; ++d) {
        if (m % d == 0) {
            uint64_t e = 0;
            while (m % d == 0) {
                m /= d;
                ++e;
            }
            omega += e;
            uint64_t pc = 0, t = e;
            while (t) { t &= t - 1; ++pc; }
            sub += (seq_t)(2 * e - pc);
        }
    }
    if (m > 1) {
        omega += 1;
        sub += (seq_t)1;
    }
    seq_t total = 0;
    uint64_t p = omega;
    while (p > 0) {
        total += (seq_t)p;
        p >>= 1;
    }
    return total - sub;
}
