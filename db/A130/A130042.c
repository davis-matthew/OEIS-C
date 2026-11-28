/*
 * A130042  A130041(n) is the a(n)-th composite number.
 * https://oeis.org/A130042
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A065855(A130041(n)); A130041(n) is the k-th number with
 *            tau = tau(n)+1, where k is the rank of n among numbers with tau
 *            = tau(n) (found by search); then count composites X - pi(X) - 1
 * Range:     u8 n <= 9, u16 n <= 21, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static idx_t A130042_tau(idx_t m)
{
    idx_t t = 1;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            t *= (e + 1);
        }
    }
    if (m > 1) t *= 2;
    return t;
}

static bool A130042_isprime(idx_t m)
{
    if (m < 2) return false;
    for (idx_t p = 2; p * p <= m; ++p)
        if (m % p == 0) return false;
    return true;
}

/* Lucy_Hedgehog prime counting */
static idx_t A130042_pi(idx_t N)
{
    if (N < 2) return 0;
    idx_t r = 1;
    while ((r + 1) * (r + 1) <= N) ++r;
    idx_t *lo = (idx_t *)malloc((size_t)(r + 2) * sizeof(idx_t));
    idx_t *hi = (idx_t *)malloc((size_t)(r + 2) * sizeof(idx_t));
    if (!lo || !hi) abort();
    for (idx_t i = 1; i <= r; ++i) { lo[i] = i - 1; hi[i] = N / i - 1; }
    for (idx_t p = 2; p <= r; ++p) {
        if (lo[p] == lo[p - 1]) continue;
        idx_t pc = lo[p - 1];
        idx_t p2 = p * p;
        idx_t end = N / p2;
        if (end > r) end = r;
        for (idx_t i = 1; i <= end; ++i) {
            idx_t d = i * p;
            idx_t val = (d <= r) ? hi[d] : lo[N / d];
            hi[i] -= val - pc;
        }
        for (idx_t i = r; i >= p2; --i)
            lo[i] -= lo[i / p] - pc;
    }
    idx_t res = hi[1];
    free(lo);
    free(hi);
    return res;
}

seq_t a(idx_t n)
{
    idx_t d = A130042_tau(n);
    idx_t r = 0;
    for (idx_t m = 2; m <= n; ++m)
        if (A130042_tau(m) == d) ++r;

    idx_t D = d + 1;
    idx_t X = 0;
    if (A130042_isprime(D)) {
        idx_t p = 1;
        idx_t cnt = 0;
        while (cnt < r) {
            ++p;
            if (A130042_isprime(p)) ++cnt;
        }
        X = 1;
        for (idx_t i = 0; i + 1 < D; ++i) X *= p;
    } else {
        idx_t cnt = 0;
        idx_t m = 1;
        while (cnt < r) {
            ++m;
            if (A130042_tau(m) == D) ++cnt;
        }
        X = m;
    }
    idx_t pi = A130042_pi(X);
    return (seq_t)X - (seq_t)pi - 1;
}
