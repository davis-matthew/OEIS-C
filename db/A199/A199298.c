/*
 * A199298  Number of nonseparable self-complementary graphs on n nodes.
 * https://oeis.org/A199298
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000171(n) - A000171(n-4) for n >= 4; a(2) = a(3) = 0
 * Range:     u8 n <= 11, u16 n <= 15, u32 n <= 19, u64 n <= 27, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 33 (2026-11-21)
 * Helpers:   gcd_i64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/gcd_i64.h"

static seq_t A171_Q, A171_R, A171_MF;
static long long *A171_parts;
static long long A171_m;
static int A171_odd;

static void A171_rec(long long rem, long long maxp, long long np, long long gsum,
                     long long lastmult, seq_t z)
{
    if (rem == 0) {
        long long e = 2 * A171_m - 2 * np + 4 * gsum + (A171_odd ? np : 0);
        seq_t q = 0, r = 1;
        long long i;
        if (r >= z) { q = 1; r = 0; }
        for (i = 0; i < e; i++) {
            q += q;
            r += r;
            if (r >= z) { r -= z; q += 1; }
        }
        A171_Q += q;
        if (r != 0) A171_R += r * (A171_MF / z);
        return;
    }
    {
        long long j = rem < maxp ? rem : maxp;
        for (; j >= 1; j--) {
            long long g = 0, i, mult;
            for (i = 0; i < np; i++) g += gcd_i64(j, A171_parts[i]);
            mult = (np > 0 && A171_parts[np - 1] == j) ? lastmult + 1 : 1;
            A171_parts[np] = j;
            A171_rec(rem - j, j, np + 1, gsum + g, mult, z * (seq_t)j * (seq_t)mult);
        }
    }
}

static seq_t A000171_a(idx_t n)
{
    long long i;
    seq_t res;
    if (n % 4 == 2 || n % 4 == 3) return 0;
    A171_m = (long long)(n / 4);
    A171_odd = (n % 4 == 1);
    A171_MF = 1;
    for (i = 2; i <= A171_m; i++) A171_MF *= (seq_t)i;
    A171_Q = 0;
    A171_R = 0;
    A171_parts = (long long *)malloc(sizeof(long long) * (size_t)(A171_m + 1));
    A171_rec(A171_m, A171_m, 0, 0, 0, (seq_t)1);
    free(A171_parts);
    res = A171_Q + A171_R / A171_MF;
    return res;
}

seq_t a(idx_t n)
{
    if (n < 4) return 0;
    return A000171_a(n) - A000171_a(n - 4);
}
