/*
 * A166101  Integers k such that A166100(k)/A005408(k) is not an integer.
 * https://oeis.org/A166101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (3*t^2 - 1)/2, where t runs through the odd numbers whose
 *            prime factors are all 3 or primes == 2 (mod 3), in increasing
 *            order (i.e. 2k+1 = 3*t^2). Computed by searching t upward
 * Range:     u8 n <= 4, u16 n <= 40, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: full, pass, 92 terms through n = 92 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* t odd: every prime factor p of t satisfies p == 3 or p == 2 (mod 3) */
static bool A166101_good_t(uint64_t t) {
    while (t % 3 == 0) t /= 3;
    for (uint64_t p = 5; p * p <= t; p += 2) {
        if (t % p == 0) {
            if (p % 3 != 2) return false;
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1 && t % 3 != 2) return false;
    return true;
}

#define A166101_CAP 65536
static uint64_t A166101_ts[A166101_CAP];
static uint64_t A166101_cnt = 0;
static uint64_t A166101_nextt = 1;

seq_t a(idx_t n)
{
    uint64_t t = 0;
    if (n <= A166101_cnt) {
        t = A166101_ts[n - 1];
    } else {
        uint64_t c = A166101_cnt;
        uint64_t tt = A166101_nextt;
        for (;;) {
            if (A166101_good_t(tt)) {
                c++;
                if (c <= A166101_CAP && c == A166101_cnt + 1) {
                    A166101_ts[c - 1] = tt;
                    A166101_cnt = c;
                    A166101_nextt = tt + 2;
                }
                if (c == (uint64_t)n) { t = tt; break; }
            }
            tt += 2;
        }
    }
    seq_t v = (seq_t)t;
    v = v * v * 3;
    return (v - 1) / 2;
}
