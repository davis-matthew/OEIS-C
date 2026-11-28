/*
 * A138538  Numbers m such that A043555(m) = A043555(m^2).
 * https://oeis.org/A138538
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th (0-indexed) m >= 0 with A043555(m) = A043555(m^2),
 *            found by a linear search
 * Range:     u8 n <= 34, u16 n <= 766, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static unsigned A043555_runs(uint64_t n)
{
    if (n == 0)
        return 1;
    unsigned prev = 3, runs = 0;
    while (n != 0) {
        unsigned d = (unsigned)(n % 3);
        if (d != prev) {
            ++runs;
            prev = d;
        }
        n /= 3;
    }
    return runs;
}

seq_t a(idx_t n)
{
    static uint64_t last_m = 0;
    static uint64_t last_n = 0;
    static bool have = false;

    uint64_t m, cnt;
    if (have && n >= last_n) {
        m = last_m;
        cnt = last_n;
    } else {
        m = 0;
        cnt = 0;
        /* m = 0 is the first term */
    }
    /* invariant: m is the cnt-th term (0-indexed) if have, or m=0 start */
    if (!(have && n >= last_n)) {
        /* m = 0 qualifies: runs(0)=1, runs(0)=1 */
        have = true;
        last_m = 0;
        last_n = 0;
    }
    while (cnt < n) {
        ++m;
        if (A043555_runs(m) == A043555_runs(m * m))
            ++cnt;
    }
    last_m = m;
    last_n = cnt;
    return (seq_t)m;
}
