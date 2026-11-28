/*
 * A054199  Binomial transform of A000046 (1, 1, 1, 1, 2, 3, 5, 8, 14, 21, 39,
 *          62, 112, ...).
 * https://oeis.org/A054199
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*A000046(k), with A000046 as in
 *            the OEIS entry
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 23, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem, pow2_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/pow2_u64.h"
#include "../utils/mem.h"

static seq_t A000046_divpow2(unsigned long long k, unsigned long long m, unsigned long long *rem)
{
    seq_t q = 0;
    unsigned long long r = 1, i;
    if (r >= m) { r -= m; q = 1; }
    for (i = 0; i < k; i++) {
        r <<= 1;
        q += q;
        if (r >= m) { r -= m; q += 1; }
    }
    *rem = r;
    return q;
}

static int A000046_mobius(unsigned long long x)
{
    int m = 1;
    unsigned long long p;
    for (p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            x /= p;
            if (x % p == 0) return 0;
            m = -m;
        }
    }
    if (x > 1) m = -m;
    return m;
}

static seq_t A000046_a(idx_t n)
{
    if (n == 0) return 1;
    unsigned long long N = (unsigned long long)n;
    unsigned long long m4 = 4ULL * N;
    seq_t qpos = 0, qneg = 0, spos = 0, sneg = 0;
    long long R = 0;
    unsigned long long d;
    for (d = 1; d <= N; d++) {
        if (N % d) continue;
        if (d & 1) {
            int mu = A000046_mobius(d);
            if (mu != 0) {
                unsigned long long r;
                seq_t q = A000046_divpow2(N / d, m4, &r);
                if (mu > 0) { qpos += q; R += (long long)r; }
                else { qneg += q; R -= (long long)r; }
            }
        }
        {
            int mu = A000046_mobius(N / d);
            if (mu > 0) spos += pow2_u64(d / 2);
            else if (mu < 0) sneg += pow2_u64(d / 2);
        }
    }
    long long c = R / (long long)(2ULL * N);
    seq_t s = spos - sneg;
    long long odd = (long long)(s & 1);
    seq_t s_half = s / 2;
    long long ch = (c + odd) / 2;
    seq_t res = qpos + s_half;
    if (ch > 0) res += (seq_t)(unsigned long long)ch;
    res -= qneg;
    if (ch < 0) res -= (seq_t)(unsigned long long)(-ch);
    return res;
}

seq_t a(idx_t n)
{
    unsigned long long N = (unsigned long long)n;
    unsigned long long k, j;
    seq_t *row = mem_new(seq_t, N + 1);
    seq_t total = 0;
    row[0] = 1;
    for (k = 1; k <= N; k++) {
        for (j = k; j >= 1; j--) {
            row[j] = row[j] + row[j - 1];
        }
    }
    for (k = 0; k <= N; k++) {
        total += row[k] * A000046_a((idx_t)k);
    }
    mem_free(row);
    return total;
}
