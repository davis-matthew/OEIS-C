/*
 * A024367  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [ (n+1)/2 ],
 *          s = A023532, t = (Fibonacci numbers).
 * https://oeis.org/A024367
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*F(n+1-i), k = floor((n+1)/2), s =
 *            A023532 (s(i)=0 if 8i+9 is a perfect square, else 1), F =
 *            Fibonacci with F(1)=F(2)=1
 * Range:     u8 n <= 12, u16 n <= 23, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static int A024367_s(idx_t i)
{
    unsigned __int128 v = (unsigned __int128)8 * (unsigned __int128)i + 9;
    uint64_t lo = 0, hi = (uint64_t)1 << 34, r = 0;
    while (lo <= hi) {
        uint64_t mid = (lo + hi) >> 1;
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == v) return 0;
        if (sq < v) { r = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    (void)r;
    return 1;
}

seq_t a(idx_t n)
{
    seq_t *f = mem_new(seq_t, (size_t)n + 2);
    f[0] = 0;
    f[1] = 1;
    for (idx_t i = 2; i <= n; i++) f[i] = f[i - 1] + f[i - 2];
    idx_t k = (n + 1) / 2;
    seq_t sum = 0;
    for (idx_t i = 1; i <= k; i++) {
        if (A024367_s(i)) sum += f[n + 1 - i];
    }
    mem_free(f);
    return sum;
}
