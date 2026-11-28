/*
 * A153112  a(0) = 0 and a(1)=a(2)=1; a(n) = a(a(n-1)) + a(n-a(n-1)) unless
 *          floor( sum_{i=0..n-1} a(i)/2) mod 16*A069705(n) = 1 in which case
 *          a(n) = A010882(n).
 * https://oeis.org/A153112
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(a(n-1)) + a(n-a(n-1)) unless floor((Sum_{i=0..n-1}
 *            a(i))/2) mod (16*A069705(n)) = 1, in which case a(n) =
 *            A010882(n); a(0) = 0, a(1) = a(2) = 1
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 84 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A069705_a(idx_t n)
{
    static const seq_t tbl[3] = {(seq_t)1, (seq_t)2, (seq_t)4};
    return tbl[n % 3];
}

static seq_t A010882_a(idx_t n)
{
    return (seq_t)(1 + (n % 3));
}

seq_t a(idx_t n)
{
    static seq_t *t = NULL;
    static idx_t cnt = 0, cap = 0;
    static seq_t sum = 0;

    if (cap < n + 1 || cap < 3) {
        idx_t nc = cap ? cap : 16;
        while (nc < n + 1) nc *= 2;
        t = mem_resize(seq_t, t, nc);
        cap = nc;
    }
    if (cnt == 0) {
        t[0] = (seq_t)0;
        t[1] = (seq_t)1;
        t[2] = (seq_t)1;
        cnt = 3;
        sum = (seq_t)2;
    }
    while (cnt <= n) {
        idx_t i = cnt;
        seq_t m = (seq_t)16 * A069705_a(i);
        seq_t half = sum / 2;
        seq_t v;
        if (half % m == (seq_t)1) {
            v = A010882_a(i);
        } else {
            long long p = (long long)t[i - 1];
            v = t[p] + t[(long long)i - p];
        }
        t[i] = v;
        sum += v;
        cnt++;
    }
    return t[n];
}
