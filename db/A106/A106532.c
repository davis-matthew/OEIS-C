/*
 * A106532  Where records occur in A106530.
 * https://oeis.org/A106532
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n-th record (strict new maximum) of A106530
 *            (lcm of Zeckendorf parts); computed by scanning m = 1,2,... and
 *            memoizing record positions
 * Range:     u8 n <= 11, u16 n <= 22, u32 n <= 42, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static seq_t A106532_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t A106532_lcmz(idx_t mi)
{
    seq_t rem = (seq_t)mi;
    seq_t fib[96];
    size_t cnt = 0;
    fib[cnt++] = 1;
    fib[cnt++] = 2;
    seq_t f1 = 1, f2 = 2;
    while (1) {
        seq_t nx = f1 + f2;
        if (nx > rem || nx < f2) break;
        fib[cnt++] = nx;
        f1 = f2;
        f2 = nx;
    }
    seq_t l = 0;
    for (size_t i = cnt; i-- > 0; ) {
        if (rem >= fib[i]) {
            rem -= fib[i];
            if (l == 0) {
                l = fib[i];
            } else {
                seq_t g = A106532_gcd(l, fib[i]);
                l = (l / g) * fib[i];
            }
        }
    }
    return l;
}

#define A106532_MAX 20000

static idx_t A106532_pos[A106532_MAX];
static size_t A106532_count = 0;
static idx_t A106532_m = 0;
static seq_t A106532_best = 0;

seq_t a(idx_t n)
{
    while (A106532_count < (size_t)n && A106532_count < A106532_MAX) {
        A106532_m++;
        seq_t v = A106532_lcmz(A106532_m);
        if (v > A106532_best) {
            A106532_best = v;
            A106532_pos[A106532_count++] = A106532_m;
        }
    }
    return (seq_t)A106532_pos[n - 1];
}
