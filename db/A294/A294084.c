/*
 * A294084  Number of indecomposable intervals in the Tamari lattices.
 * https://oeis.org/A294084
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000260(n) - Sum_{k=1..n-1} A000260(k)*a(n-k), a(0) = 0,
 *            a(1) = 1; i.e. 1 - 1/F(x) where F(x) is the g.f. of A000260
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 13, u64 n <= 23, u128 n <= 44,
 *            big any n
 * Validated: full, pass, 1032 terms through n = 1031 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

static seq_t A000260_step(seq_t v, idx_t k)
{
    unsigned long long num = 8ULL * (4 * k + 1) * (2 * k - 1) * (4 * k - 1);
    unsigned long long den = 3ULL * (3 * k + 2) * (3 * k + 1) * (k + 1);
    while (den > 1) {
        unsigned long long g = gcd_u64(num, den);
        if (g > 1) {
            num /= g;
            den /= g;
            continue;
        }
        g = gcd_u64((unsigned long long)(v % (seq_t)den), den);
        if (g <= 1)
            break;
        v /= (seq_t)g;
        den /= g;
    }
    return v * (seq_t)num;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    idx_t N = n;
    seq_t *f = mem_new(seq_t, (size_t)N + 1);
    seq_t *r = mem_new(seq_t, (size_t)N + 1);
    idx_t i, k;
    f[0] = 1;
    for (i = 1; i <= N; i++)
        f[i] = A000260_step(f[i - 1], i);
    r[0] = 0;
    for (i = 1; i <= N; i++) {
        seq_t s = 0;
        for (k = 1; k < i; k++)
            s += f[k] * r[i - k];
        r[i] = f[i] - s;
    }
    seq_t res = r[N];
    mem_free(f);
    mem_free(r);
    return res;
}
