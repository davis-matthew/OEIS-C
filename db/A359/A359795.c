/*
 * A359795  Dirichlet inverse of function f(n) = 1 + A048675(n), where
 *          A048675(n) is fully additive with a(p) = 2^(1-PrimePi(p)).
 * https://oeis.org/A359795
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, and for n > 1, a(n) = -Sum_{d|n, d<n} (1+A048675(n/d))
 *            * a(d), where A048675(p^e) = e * 2^(PrimePi(p)-1), fully
 *            additive. Computed over the divisor lattice of n (exponent
 *            vectors)
 * Range:     i8 n <= 18, i16 n <= 52, i32 n <= 130, i64 n <= 310,
 *            i128 n <= 718, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   factor_u64, mem, pow2, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/pow2.h"
#include "../utils/prime_pi.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t k = 0;
    if (n == 1) return 1;
    factor_u64((uint64_t)n, pr, ex, &k);

    seq_t w[64];
    size_t stride[64];
    size_t tau = 1;
    for (size_t t = 0; t < k; ++t) {
        idx_t pi = (idx_t)(long long)prime_pi((idx_t)pr[t]);
        w[t] = pow2(pi - 1);
        stride[t] = tau;
        tau *= (size_t)(ex[t] + 1);
    }

    int *dig = (int *)malloc(sizeof(int) * tau * k);
    seq_t *fv = mem_new(seq_t, tau);
    seq_t *av = mem_new(seq_t, tau);

    for (size_t i = 0; i < tau; ++i) {
        seq_t s = 1;
        for (size_t t = 0; t < k; ++t) {
            int d = (int)((i / stride[t]) % (size_t)(ex[t] + 1));
            dig[i * k + t] = d;
            s += w[t] * d;
        }
        fv[i] = s;
    }

    av[0] = 1;
    for (size_t i = 1; i < tau; ++i) {
        seq_t s = 0;
        for (size_t j = 0; j < i; ++j) {
            bool ok = true;
            for (size_t t = 0; t < k; ++t) {
                if (dig[j * k + t] > dig[i * k + t]) { ok = false; break; }
            }
            if (ok) s += fv[i - j] * av[j];
        }
        av[i] = -s;
    }

    seq_t res = av[tau - 1];
    free(dig);
    mem_free(fv);
    mem_free(av);
    return res;
}
