/*
 * A377440  Lexicographically latest sequence of nonnegative integers such
 *          that for any n >= 0, A265263(n) = A265263(a(n)).
 * https://oeis.org/A377440
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = reversal of n within its class {m : A265263(m) =
 *            A265263(n)}, ordered increasingly (classes lie in one binary
 *            length); a(0)=0. Computed by scanning the length block
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A265263_f(uint64_t n)
{
    uint64_t res = 0;
    bool keep = true;
    for (int i = 63; i >= 0; --i) {
        if ((n >> i) & 1u) {
            if (keep) res |= (uint64_t)1 << i;
            keep = !keep;
        }
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t x = (uint64_t)n;
    int L = 0;
    while (L < 64 && (x >> L)) L++;
    uint64_t lo = (uint64_t)1 << (L - 1);
    uint64_t hi = (L == 64) ? UINT64_MAX : (((uint64_t)1 << L) - 1);
    uint64_t target = A265263_f(x);
    uint64_t total = 0, rank = 0;
    uint64_t m = lo;
    for (;;) {
        if (A265263_f(m) == target) {
            if (m < x) rank++;
            total++;
        }
        if (m == hi) break;
        m++;
    }
    uint64_t want = total - 1 - rank;
    uint64_t cnt = 0;
    m = lo;
    for (;;) {
        if (A265263_f(m) == target) {
            if (cnt == want) return (seq_t)m;
            cnt++;
        }
        if (m == hi) break;
        m++;
    }
    return (seq_t)x;
}
