/*
 * A049750  a(n) = Sum_{i=0..floor(n/2)} T(2i,n-2i), array T as in A049747.
 * https://oeis.org/A049750
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..floor(n/2)} T(2i,n-2i), where T(i,j) = 2 +
 *            #{(x,y): x,y>=1, gcd(x,y)=1, x^2+y^2 <= i^2+j^2} for (i,j) !=
 *            (0,0), and T(0,0) = 0. The coprime count is done by Moebius
 *            inversion
 * Range:     u8 n <= 10, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

static uint64_t A049750_isqrt(uint64_t x)
{
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > x) b >>= 2;
    while (b) {
        if (x >= r + b) { x -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

/* number of (x,y), x,y>=1, x^2+y^2 <= m */
static long long A049750_N(uint64_t m)
{
    long long s = 0;
    uint64_t X = A049750_isqrt(m);
    for (uint64_t x = 1; x <= X; ++x)
        s += (long long)A049750_isqrt(m - x * x);
    return s;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t sz = (size_t)n + 2;
    int *mu = (int *)calloc(sz, sizeof(int));
    unsigned char *comp = (unsigned char *)calloc(sz, 1);
    size_t *pr = (size_t *)malloc(sz * sizeof(size_t));
    size_t pc = 0;
    if (!mu || !comp || !pr) exit(EXIT_FAILURE);
    mu[1] = 1;
    for (size_t i = 2; i < sz; ++i) {
        if (!comp[i]) { pr[pc++] = i; mu[i] = -1; }
        for (size_t k = 0; k < pc && i * pr[k] < sz; ++k) {
            size_t v = i * pr[k];
            comp[v] = 1;
            if (i % pr[k] == 0) { mu[v] = 0; break; }
            mu[v] = -mu[i];
        }
    }
    seq_t total = 0;
    for (uint64_t i = 0; 2 * i <= (uint64_t)n; ++i) {
        uint64_t p = 2 * i, q = (uint64_t)n - 2 * i;
        uint64_t r2 = p * p + q * q;
        if (r2 == 0) continue;
        uint64_t R = A049750_isqrt(r2);
        long long cnt = 0;
        for (uint64_t d = 1; d <= R; ++d) {
            if (mu[d] == 0) continue;
            cnt += mu[d] * A049750_N(r2 / (d * d));
        }
        total += (seq_t)(cnt + 2);
    }
    free(mu); free(comp); free(pr);
    return total;
}
