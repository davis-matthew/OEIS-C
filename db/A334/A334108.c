/*
 * A334108  a(n) = A331410(A122111(n)).
 * https://oeis.org/A334108
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A331410(A122111(n)) = A331410(A322865(n)); computed on
 *            the prime factorization of A322865(n) (no big numbers): repeat k
 *            -> k + k/p, p = largest prime factor, until k is a power of 2;
 *            a(n) = number of steps
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, nth_prime, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"
#include "../utils/nth_prime.h"

seq_t a(idx_t n)
{
    uint64_t primes[64];
    uint64_t exps[64];
    size_t pcnt = 0;
    uint64_t indices[128];
    size_t idx_cnt = 0;
    size_t i, j, pos;
    uint64_t ex[400];
    int top = 0;
    uint64_t steps = 0;

    if (n <= 1) return (seq_t)0;

    for (i = 0; i < 400; ++i) ex[i] = 0;

    factor_u64((uint64_t)n, primes, exps, &pcnt);
    for (i = 0; i < pcnt; ++i) {
        uint64_t idx = prime_pi_u64(primes[i]);
        uint64_t e;
        for (e = 0; e < exps[i]; ++e)
            indices[idx_cnt++] = idx;
    }
    if (idx_cnt == 0) return (seq_t)0;

    for (i = 1; i < idx_cnt; ++i) {
        uint64_t v = indices[i];
        j = i;
        while (j > 0 && indices[j - 1] > v) {
            indices[j] = indices[j - 1];
            --j;
        }
        indices[j] = v;
    }

    {
        uint64_t remaining = (uint64_t)idx_cnt;
        uint64_t last_part = 1;
        pos = 0;
        while (pos < idx_cnt) {
            uint64_t current = indices[pos];
            uint64_t freq = 0;
            uint64_t length;
            while (pos < idx_cnt && indices[pos] == current) {
                ++freq;
                ++pos;
            }
            length = current - last_part + 1;
            if (remaining > 1 && length > 0) {
                uint64_t p = nth_prime((idx_t)remaining);
                ex[p] += length;
                if ((int)p > top) top = (int)p;
            }
            remaining -= freq;
            last_part = current + 1;
        }
    }

    for (;;) {
        int p, m;
        while (top > 2 && ex[top] == 0) --top;
        if (top <= 2) break;
        p = top;
        ex[p]--;
        m = p + 1;
        {
            int d;
            for (d = 3; d * d <= m; d += 2) {
                while (m % d == 0) { ex[d]++; m /= d; }
            }
            while (m % 2 == 0) m /= 2;
            if (m > 1) ex[m]++;
        }
        ++steps;
    }
    return (seq_t)steps;
}
