/*
 * A331130  a(n) = Sum_{i=1..n} u_3(i)*u_3(i+1), where u_3(n) = A034836(n).
 * https://oeis.org/A331130
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} u_3(i)*u_3(i+1), u_3 = A034836; u_3(m) = (np
 *            + 3*nsq + 2*ntp)/6 from the exponents of m's prime factorisation
 * Range:     u8 n <= 47, u16 n <= 2414, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A034836_u(uint64_t n)
{
    uint64_t t = n;
    seq_t np = 1, nsq = 1, ntp = 1;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            unsigned e = 0;
            do { t /= p; ++e; } while (t % p == 0);
            np *= (seq_t)((e + 2) * (e + 1) / 2);
            nsq *= (seq_t)(e / 2 + 1);
            if (e % 3 != 0) ntp = 0;
        }
    }
    if (t > 1) {
        np *= (seq_t)3;
        nsq *= (seq_t)1;
        ntp = 0;
    }
    return (np + (seq_t)3 * nsq + (seq_t)2 * ntp) / (seq_t)6;
}

static seq_t *cum_tab = NULL;
static idx_t cum_max = 0;
static seq_t u_last = 1; /* u(cum_max+1) */

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > cum_max) {
        seq_t *nt = mem_resize(seq_t, cum_tab, (size_t)(n + 1));
        if (!nt) return 0;
        cum_tab = nt;
        if (cum_max == 0) {
            cum_tab[0] = 0;
            u_last = A034836_u(1);
        }
        for (idx_t i = cum_max + 1; i <= n; ++i) {
            seq_t un = A034836_u((uint64_t)i + 1);
            cum_tab[i] = cum_tab[i - 1] + u_last * un;
            u_last = un;
        }
        cum_max = n;
    }
    return cum_tab[n];
}
