/*
 * A331075  a(n) = Sum_{k = 1..n} [u_3(k)*u_3(n+1-k)], where u_3 = A034836.
 * https://oeis.org/A331075
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} u(k)*u(n+1-k), u = A034836; u(m) = (np +
 *            3*nsq + 2*ntp)/6 from the exponent signature of m
 * Range:     u8 n <= 40, u16 n <= 1078, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint64_t A331075_u(uint64_t n)
{
    uint64_t np = 1, nsq = 1, ntp = 1;
    uint64_t t = n;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            uint64_t e = 0;
            do { t /= p; ++e; } while (t % p == 0);
            np *= (e + 2) * (e + 1) / 2;
            nsq *= e / 2 + 1;
            if (e % 3 != 0) ntp = 0;
        }
    }
    if (t > 1) {
        np *= 3;
        nsq *= 1;
        ntp = 0;
    }
    return (np + 3 * nsq + 2 * ntp) / 6;
}

static seq_t *A331075_tab = NULL;
static idx_t A331075_max = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > A331075_max) {
        seq_t *p = mem_resize(seq_t, A331075_tab, (size_t)(n + 1));
        if (!p) return (seq_t)0;
        A331075_tab = p;
        for (idx_t k = A331075_max + 1; k <= n; ++k)
            A331075_tab[k] = (seq_t)A331075_u((uint64_t)k);
        A331075_max = n;
    }
    seq_t s = 0;
    for (idx_t k = 1; k <= n; ++k)
        s += A331075_tab[k] * A331075_tab[n + 1 - k];
    return s;
}
