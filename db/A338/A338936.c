/*
 * A338936  Primes in A338935.
 * https://oeis.org/A338936
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A338935(A338930(n)); search over k for Sum_{d|k} (d^2 mod
 *            k) prime, memoized
 * Range:     u8 n <= 15, u16 n <= 782, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   build_spf, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/build_spf.h"
#include "../utils/is_prime_u64.h"

static void A338935_rec(int idx, uint64_t cur, uint64_t n,
                        const uint64_t *primes, const int *exps,
                        int k, uint64_t *sum)
{
    if (idx == k) {
        *sum += (uint64_t)(((unsigned __int128)cur * cur) % n);
        return;
    }
    uint64_t c = cur;
    for (int e = 0; e <= exps[idx]; ++e) {
        A338935_rec(idx + 1, c, n, primes, exps, k, sum);
        c *= primes[idx];
    }
}

seq_t a(idx_t n)
{
    static uint64_t *vals = NULL;
    static size_t len = 0, cap = 0;
    static idx_t *spf = NULL;
    static uint64_t spf_limit = 0;
    static uint64_t last = 0;

    while (len < (size_t)n) {
        ++last;
        if (last > spf_limit) {
            uint64_t nl = spf_limit * 2;
            if (nl < 4096) nl = 4096;
            build_spf((idx_t)nl, &spf);
            spf_limit = nl;
        }
        uint64_t primes[32];
        int exps[32];
        int k = 0;
        uint64_t tmp = last;
        while (tmp > 1) {
            uint64_t p = (uint64_t)spf[tmp];
            int e = 0;
            while (tmp % p == 0) { tmp /= p; ++e; }
            primes[k] = p;
            exps[k] = e;
            ++k;
        }
        uint64_t sum = 0;
        A338935_rec(0, 1, last, primes, exps, k, &sum);
        if (is_prime_u64(sum)) {
            if (len == cap) {
                cap = cap ? cap * 2 : 256;
                vals = (uint64_t *)realloc(vals, cap * sizeof(uint64_t));
                if (!vals) exit(1);
            }
            vals[len++] = sum;
        }
    }
    return (seq_t)vals[(size_t)n - 1];
}
