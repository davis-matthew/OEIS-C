/*
 * A220117  First occurrence of n in A220115.
 * https://oeis.org/A220117
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = least k such that A000120(k) - A007895(k) = n (A220115(k)
 *            = n); computed by a linear search over k
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A220117_zeck(uint64_t k, const uint64_t *fib, int len)
{
    int cnt = 0;
    int i = len - 1;
    while (i >= 0 && k > 0) {
        if (fib[i] <= k) {
            k -= fib[i];
            cnt++;
            i -= 2;
        } else {
            i--;
        }
    }
    return cnt;
}

seq_t a(idx_t n)
{
    uint64_t fib[92];
    int len = 0;
    fib[0] = 1;
    fib[1] = 2;
    len = 2;
    while (len < 91) {
        fib[len] = fib[len - 1] + fib[len - 2];
        len++;
    }
    /* trim to fib values that fit comfortably (all < 2^64 for len<=91) */
    int target = (int)n;
    for (uint64_t k = 0;; k++) {
        int p = __builtin_popcountll((unsigned long long)k);
        if (p < target)
            continue;
        if (p == target && k == 0)
            return (seq_t)0;
        /* start of fibs at top: find the highest index with fib <= k */
        int top = len;
        while (top > 0 && fib[top - 1] > k)
            top--;
        int z = A220117_zeck(k, fib, top);
        if (p - z == target)
            return (seq_t)k;
    }
}
