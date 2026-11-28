/*
 * A243073  Third-order Bulgarian solitaire operation on partition list
 *          A112798: a(1) = 1, a(n) = A000040(A001222(n)) *
 *          A243072(A064989(n)).
 * https://oeis.org/A243073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1, a(n) = A000040(A001222(n)) * A243072(A064989(n));
 *            unrolled, with m0=n, m_{i+1}=A064989(m_i), a(n) =
 *            p(Omega(m0))*p(Omega(m1))*p(Omega(m2))*m3 (p(0)=1)
 * Range:     u8 n <= 46, u16 n <= 3712, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t a243073_kth_prime(unsigned k)
{
    /* k-th prime, k>=1 small (<= 64); returns 1 for k == 0 */
    uint64_t c = 1;
    unsigned cnt = 0;
    if (k == 0) return 1;
    while (cnt < k) {
        uint64_t d;
        bool ok;
        c++;
        ok = true;
        for (d = 2; d * d <= c; d++)
            if (c % d == 0) { ok = false; break; }
        if (ok) cnt++;
    }
    return c;
}

/* returns Omega(m) and sets *next = A064989(m) */
static unsigned a243073_step(uint64_t m, uint64_t *next)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0, i;
    unsigned omg = 0;
    uint64_t res = 1;
    if (m <= 1) {
        *next = 1;
        return 0;
    }
    factor_u64(m, pr, ex, &cnt);
    for (i = 0; i < cnt; i++) {
        uint64_t p = pr[i], e = ex[i], q, k;
        omg += (unsigned)e;
        if (p == 2) continue;
        q = p - 1;
        while (!is_prime((idx_t)q)) q--;
        for (k = 0; k < e; k++) res *= q;
    }
    *next = res;
    return omg;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, nx;
    seq_t r = 1;
    int i;
    if (n <= 1) return (seq_t)1;
    for (i = 0; i < 3; i++) {
        unsigned o = a243073_step(m, &nx);
        r *= (seq_t)a243073_kth_prime(o);
        m = nx;
    }
    r *= (seq_t)m;
    return r;
}
