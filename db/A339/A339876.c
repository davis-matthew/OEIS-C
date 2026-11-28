/*
 * A339876  a(n) = A336466(A122111(n)).
 * https://oeis.org/A339876
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A336466(A122111(n)); A336466 is completely multiplicative
 *            with A336466(p) = A000265(p-1), so a(n) = product over the parts
 *            k of the conjugate of the partition of prime indices of n of
 *            A000265(prime(k)-1)
 * Range:     u8 n <= 12004, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, ipow_idx, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"
#include "../utils/prime_pi.h"

static uint64_t a339876_nth_prime(uint64_t k)
{
    if (k == 1) return 2;
    uint64_t cnt = 1, p = 3;
    for (;;) {
        bool ok = true;
        for (uint64_t d = 3; d * d <= p; d += 2) {
            if (p % d == 0) { ok = false; break; }
        }
        if (ok) {
            ++cnt;
            if (cnt == k) return p;
        }
        p += 2;
    }
}

static uint64_t a339876_f(uint64_t p)
{
    uint64_t m = p - 1;
    while (m > 0 && (m & 1) == 0) m >>= 1;
    return m;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t pcnt = 0;
    factor_u64((uint64_t)n, primes, exps, &pcnt);

    idx_t indices[128];
    size_t cnt = 0;
    for (size_t i = 0; i < pcnt; ++i) {
        idx_t idx = (idx_t)prime_pi((idx_t)primes[i]);
        for (uint64_t e = 0; e < exps[i]; ++e)
            indices[cnt++] = idx;
    }
    if (cnt == 0) return (seq_t)1;

    /* insertion sort */
    for (size_t i = 1; i < cnt; ++i) {
        idx_t v = indices[i];
        size_t j = i;
        while (j > 0 && indices[j - 1] > v) {
            indices[j] = indices[j - 1];
            --j;
        }
        indices[j] = v;
    }

    seq_t result = (seq_t)1;
    idx_t remaining = (idx_t)cnt;
    idx_t last_part = 1;
    size_t pos = 0;
    while (pos < cnt) {
        idx_t current = indices[pos];
        size_t freq = 0;
        while (pos < cnt && indices[pos] == current) {
            ++freq;
            ++pos;
        }
        idx_t length = current - last_part + 1;
        uint64_t pr = a339876_nth_prime((uint64_t)remaining);
        seq_t base = (seq_t)a339876_f(pr);
        result *= ipow_idx(base, length);
        remaining -= (idx_t)freq;
        last_part = current + 1;
    }
    return result;
}
