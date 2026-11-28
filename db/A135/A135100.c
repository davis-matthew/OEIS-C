/*
 * A135100  Numbers which divide their digital sumorial (see A131383).
 * https://oeis.org/A135100
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   search. A131383(m) = m^2 - S(m), where S(m) = Sum_{j<=m} g(j)
 *            and g(j) = Sum_{b>=2, k>=1, b^k | j} (b-1) = sigma(j) - d(j) +
 *            Sum_{b^k|j, k>=2} (b-1). m is a term iff S(m) == 0 (mod m). g is
 *            computed with a segmented sieve
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A135100_B 65536
#define A135100_PLIM 65536

static uint32_t *A135100_primes = NULL;
static size_t A135100_np = 0;

static void A135100_init_primes(void)
{
    unsigned char *c = (unsigned char *)calloc(A135100_PLIM + 1, 1);
    A135100_primes = (uint32_t *)malloc(sizeof(uint32_t) * 7000);
    for (uint32_t i = 2; i <= A135100_PLIM; ++i) {
        if (!c[i]) {
            A135100_primes[A135100_np++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= A135100_PLIM; j += i) c[j] = 1;
        }
    }
    free(c);
}

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t lo = 1;
    static uint64_t S = 0;
    static uint32_t rem[A135100_B];
    static uint64_t sig[A135100_B];
    static uint32_t dv[A135100_B];
    static uint64_t pp[A135100_B];

    if (n == 0) return (seq_t)0;
    if (!A135100_primes) A135100_init_primes();

    while (cnt < n) {
        uint64_t hi = lo + A135100_B;        /* block [lo, hi) */
        uint64_t top = hi - 1;
        for (uint32_t i = 0; i < A135100_B; ++i) {
            rem[i] = (uint32_t)(lo + i);
            sig[i] = 1; dv[i] = 1; pp[i] = 0;
        }
        for (size_t t = 0; t < A135100_np; ++t) {
            uint64_t p = A135100_primes[t];
            if (p * p > top) break;
            uint64_t st = ((lo + p - 1) / p) * p;
            for (uint64_t m = st; m < hi; m += p) {
                uint32_t i = (uint32_t)(m - lo);
                uint32_t r = rem[i];
                uint64_t pk = 1, sum = 1;
                uint32_t e = 0;
                while (r % p == 0) { r /= (uint32_t)p; pk *= p; sum += pk; ++e; }
                rem[i] = r;
                sig[i] *= sum;
                dv[i] *= (e + 1);
            }
        }
        for (uint32_t i = 0; i < A135100_B; ++i) {
            if (rem[i] > 1) { sig[i] *= (uint64_t)rem[i] + 1; dv[i] *= 2; }
        }
        for (uint64_t b = 2; b * b <= top; ++b) {
            for (uint64_t pk = b * b; pk <= top; pk *= b) {
                uint64_t st = ((lo + pk - 1) / pk) * pk;
                for (uint64_t m = st; m < hi; m += pk) pp[m - lo] += b - 1;
                if (pk > top / b) break;
            }
        }
        for (uint32_t i = 0; i < A135100_B; ++i) {
            uint64_t m = lo + i;
            S += sig[i] - dv[i] + pp[i];
            if (S % m == 0) {
                if (cnt == cap) {
                    cap = cap ? cap * 2 : 64;
                    found = (uint64_t *)realloc(found, sizeof(uint64_t) * cap);
                }
                found[cnt++] = m;
            }
        }
        lo = hi;
    }
    return (seq_t)found[n - 1];
}
