/*
 * A122389  Smallest m such that A122388(m) = n.
 * https://oeis.org/A122389
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with (m^2 mod A122385(m)) = n, where
 *            A122385(m) = smallest k >= 1 with (m^2 mod k) = (k^2 mod m);
 *            found by a cached forward search over m
 * Range:     u8 n <= 1, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A122389_scanned = 0;
static uint64_t A122389_first[4096];
static unsigned char A122389_have[4096];

int dummy_A122389_unused;

seq_t a(idx_t n)
{
    if (n < 4096) {
        while (!A122389_have[n]) {
            uint64_t m = ++A122389_scanned;
            uint64_t sq = m * m;
            uint64_t k;
            for (k = 1; k <= m; ++k) {
                if (sq % k == (k * k) % m)
                    break;
            }
            uint64_t v = sq % k;
            if (v < 4096 && !A122389_have[v]) {
                A122389_have[v] = 1;
                A122389_first[v] = m;
            }
        }
        return (seq_t)A122389_first[n];
    }
    for (uint64_t m = 1;; ++m) {
        uint64_t sq = m * m;
        uint64_t k;
        for (k = 1; k <= m; ++k) {
            if (sq % k == (k * k) % m)
                break;
        }
        if (sq % k == (uint64_t)n)
            return (seq_t)m;
    }
}
