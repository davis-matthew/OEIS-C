/*
 * A301875  Expansion of Product_{k>=1} 1/(1 - x^k)^A007434(k).
 * https://oeis.org/A301875
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>=1} 1/(1 - x^k)^A007434(k), where
 *            1/(1-x^k)^b = Sum_{j>=0} binomial(b+j-1, j) x^(j*k); the factors
 *            are multiplied in one at a time. Every term in the sums is
 *            nonnegative and at most a(n), so no intermediate value overflows
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 29, u64 n <= 68, u128 n <= 164,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

static seq_t A007434_a(idx_t n) {
    if (n == 1) return 1;
    seq_t result = 1;
    idx_t temp = n;
    for (idx_t p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            idx_t e = 0;
            while (temp % p == 0) { e++; temp /= p; }
            seq_t p_seq = (seq_t)p;
            seq_t p_squared = p_seq * p_seq;
            seq_t p_power = 1;
            for (idx_t i = 0; i < 2*e - 2; i++) p_power *= p_seq;
            result *= p_power * (p_squared - 1);
        }
    }
    if (temp > 1) {
        seq_t p_seq = (seq_t)temp;
        result *= (p_seq * p_seq - 1);
    }
    return result;
}

static seq_t *A301875_cache = 0;
static size_t A301875_len = 0; /* number of valid entries */

static void A301875_build(size_t N) {
    seq_t *f = mem_new(seq_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    f[0] = 1;
    for (size_t k = 1; k <= N; k++) {
        seq_t b = A007434_a((idx_t)k);
        size_t J = N / k;
        /* c[j] = binomial(b+j-1, j), computed without overflow beyond c[j] */
        c[0] = 1;
        for (size_t j = 1; j <= J; j++) {
            seq_t jj = (seq_t)j;
            seq_t g = gcd(c[j - 1], jj);
            seq_t q = jj / g;
            c[j] = (c[j - 1] / g) * ((b + jj - 1) / q);
        }
        for (size_t i = N; i >= k; i--) {
            seq_t s = f[i];
            size_t j = 1;
            for (size_t t = i - k;; t -= k, j++) {
                s += f[t] * c[j];
                if (t < k) break;
            }
            f[i] = s;
            if (i == k) break;
        }
    }
    mem_free(c);
    if (A301875_cache) mem_free(A301875_cache);
    A301875_cache = f;
    A301875_len = N + 1;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    if (N >= A301875_len) {
        size_t M = N < 64 ? 64 : N;
        if (M < 2 * A301875_len && 2 * A301875_len <= 1200) M = 2 * A301875_len;
        A301875_build(M);
    }
    return A301875_cache[N];
}
