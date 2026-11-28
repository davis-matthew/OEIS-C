/*
 * A119314  Complement of A119313.
 * https://oeis.org/A119314
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with omega(m) <= 1 or (v_{p1}(m) >= 2 and p1^2 <
 *            p2), p1<p2 the two least prime factors of m (search by trial
 *            division)
 * Range:     u8 n <= 111, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A119314_member(uint64_t m)
{
    if (m <= 1) return true;
    uint64_t p1 = 0, e1 = 0, rem = m;
    uint64_t d;
    for (d = 2; d * d <= rem; d++) {
        if (rem % d == 0) { p1 = d; break; }
    }
    if (p1 == 0) return true;            /* prime */
    while (rem % p1 == 0) { rem /= p1; e1++; }
    if (rem == 1) return true;           /* prime power */
    uint64_t p2 = rem;
    for (d = p1 + 1; d * d <= rem; d++) {
        if (rem % d == 0) { p2 = d; break; }
    }
    return e1 >= 2 && p1 * p1 < p2;
}

seq_t a(idx_t n)
{
    static uint64_t last_n = 0, last_m = 0;
    uint64_t cnt, m;
    if (n == 0) return 0;
    if (last_n != 0 && last_n <= (uint64_t)n) { cnt = last_n; m = last_m; }
    else { cnt = 0; m = 0; }
    while (cnt < (uint64_t)n) {
        m++;
        if (A119314_member(m)) cnt++;
    }
    last_n = cnt;
    last_m = m;
    return (seq_t)m;
}
