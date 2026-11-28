/*
 * A334873  a(n) = A329697(n) * A334204(n).
 * https://oeis.org/A334873
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A329697(n) * A334204(n) = A329697(n) *
 *            A329697(A163511(n))
 * Range:     u8 n <= 33006, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A329697_a(idx_t n0)
{
    uint64_t k = (uint64_t)n0;
    seq_t count = 0;
    for (;;) {
        while (k > 0 && (k & 1ULL) == 0) k >>= 1;
        if (k <= 1) break;
        uint64_t m = k, largest = 0;
        for (uint64_t f = 3; f <= m / f; f += 2) {
            if (m % f == 0) {
                largest = f;
                while (m % f == 0) m /= f;
            }
        }
        if (m > 1) largest = m;
        k = k - k / largest;
        count++;
    }
    return count;
}

static seq_t A334204_a(idx_t n)
{
    uint64_t pr[64];
    uint32_t e[64];
    int i, j, np = 0;
    uint64_t c;
    for (c = 2; np < 64; c++) {
        bool ok = true;
        for (j = 0; j < np && pr[j] * pr[j] <= c; j++)
            if (c % pr[j] == 0) { ok = false; break; }
        if (ok) pr[np++] = c;
    }
    for (i = 0; i < 64; i++) e[i] = 0;
    if (n == 0) return (seq_t)0;

    int r = 0;
    int prev = 0, bitpos = 1;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & 1) {
            e[r] += (uint32_t)(bitpos - prev - 1);
            prev = bitpos;
            r++;
        }
        bitpos++;
        tmp >>= 1;
    }
    e[r - 1] += 1;

    seq_t count = 0;
    for (;;) {
        int top = -1;
        for (i = 63; i >= 0; i--)
            if (e[i]) { top = i; break; }
        if (top <= 0) break;
        e[top]--;
        uint64_t m = pr[top] - 1;
        for (j = 0; j < top && m > 1; j++) {
            while (m % pr[j] == 0) { m /= pr[j]; e[j]++; }
        }
        count++;
    }
    return count;
}

seq_t a(idx_t n)
{
    return A329697_a(n) * A334204_a(n);
}
