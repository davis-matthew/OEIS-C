/*
 * A383931  Minimal nonnegative integer which reaches a cycle after exactly n
 *          iterations of the modified Sisyphus function of order 5 (A375208).
 * https://oeis.org/A383931
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least m with exactly n iterations of A375208 to reach the
 *            cycle {613200,622110}; a(0)=613200. Computed by search: for
 *            increasing digit count d, enumerate class-count vectors (c0..c4)
 *            summing to d, and keep those whose image T = d||c0||..||c4
 *            reaches the cycle in exactly n-1 steps. Take the...
 * Range:     u8 none, u16 none, u32 n <= 8, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static uint64_t A383931_append(uint64_t res, uint64_t v) {
    uint64_t m = 10, t = v;
    while (t >= 10) { t /= 10; m *= 10; }
    return res * m + v;
}

static uint64_t A383931_f(uint64_t x) {
    uint64_t cnt[5] = {0, 0, 0, 0, 0}, d = 0;
    if (x == 0) { d = 1; cnt[0] = 1; }
    else {
        while (x > 0) { cnt[(x % 10) % 5]++; d++; x /= 10; }
    }
    uint64_t r = A383931_append(0, d);
    for (int k = 0; k < 5; k++) r = A383931_append(r, cnt[k]);
    return r;
}

static bool A383931_cyc(uint64_t x) { return x == 613200ULL || x == 622110ULL; }

static bool A383931_lvl(uint64_t T, idx_t target) {
    idx_t steps = 0;
    uint64_t x = T;
    while (!A383931_cyc(x)) {
        if (steps >= target) return false;
        x = A383931_f(x);
        steps++;
    }
    return steps == target;
}

/* Build minimal digit string for counts c with total d; returns false if invalid. */
static bool A383931_build(const uint64_t *c, uint64_t d, unsigned char *buf) {
    if (d == 1 && c[0] == 1) { buf[0] = 0; return true; }
    int first = -1;
    for (int k = 1; k < 5; k++) if (c[k] > 0) { first = k; break; }
    if (first < 0) return false;
    uint64_t pos = 0;
    buf[pos++] = (unsigned char)first;
    for (uint64_t i = 0; i < c[0]; i++) buf[pos++] = 0;
    for (int k = first; k < 5; k++) {
        uint64_t cc = c[k] - (k == first ? 1 : 0);
        for (uint64_t i = 0; i < cc; i++) buf[pos++] = (unsigned char)k;
    }
    return pos == d;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)613200;
    static unsigned char best[1100], cur[1100];
    for (uint64_t d = 1; d < 1000; d++) {
        bool have = false;
        uint64_t c[5];
        uint64_t dd = A383931_append(0, d);
        for (c[0] = 0; c[0] <= d; c[0]++)
        for (c[1] = 0; c[0] + c[1] <= d; c[1]++)
        for (c[2] = 0; c[0] + c[1] + c[2] <= d; c[2]++)
        for (c[3] = 0; c[0] + c[1] + c[2] + c[3] <= d; c[3]++) {
            c[4] = d - c[0] - c[1] - c[2] - c[3];
            uint64_t T = dd;
            for (int k = 0; k < 5; k++) T = A383931_append(T, c[k]);
            if (!A383931_lvl(T, n - 1)) continue;
            if (!A383931_build(c, d, cur)) continue;
            if (!have || memcmp(cur, best, (size_t)d) < 0) {
                memcpy(best, cur, (size_t)d);
                have = true;
            }
        }
        if (have) {
            seq_t res = 0;
            for (uint64_t i = 0; i < d; i++) res = res * 10 + (seq_t)best[i];
            return res;
        }
    }
    return 0;
}
