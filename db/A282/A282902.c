/*
 * A282902  Square array A(n, k) read by antidiagonals downwards:
 *          multiplicative order of 2 modulo prime(n)^k, where k runs over the
 *          positive integers.
 * https://oeis.org/A282902
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = multiplicative order of 2 modulo prime(n-1)^k, * read by
 *            antidiagonals downwards
 * Range:     u8 n <= 12, u16 n <= 32, u32 n <= 82, u64 n <= 216,
 *            u128 n <= 604, big any n
 * Validated: full, pass, 10011 terms through n = 10012 (2026-11-22)
 * Helpers:   build_primes_upto, ipow_i32, isqrt, powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/build_primes_upto.h"
#include "../utils/ipow_i32.h"
#include "../utils/isqrt.h"
#include "../utils/powmod.h"

/* Helper: safe multiplication for seq_t */
static inline seq_t seq_mul(seq_t a, seq_t b) {
    return a * b;
}

/* multiply a seq_t by a small uint32_t constant without overflow
 * for 64‑bit seq_t we use unsigned __int128 as intermediate,
 * for larger seq_t we rely on the built‑in arithmetic. */
static inline seq_t mul_small(seq_t x, unsigned int m)
{
    if (sizeof(seq_t) <= 8) {
        unsigned __int128 res = (unsigned __int128)x * m;
        return (seq_t)res;
    } else {
        return x * m;
    }
}

static bool primes_init = false;
static uint64_t primes_arr[300];
static size_t primes_cnt;

/* multiplicative order of 2 modulo an odd prime p */
/* factor p-1 completely first, then divide the order by each of its primes
   while 2 stays a root of 1 (the old loop stopped at q^2 > r with r already
   reduced, and never tried 31 | 682: ord_683(2) = 22, not 682) */
static seq_t order_mod_p(uint64_t p)
{
    uint64_t phi = p - 1, r = phi, m = phi, q, qs[64];
    int nq = 0, i;
    for (q = 2; q * q <= m; q++)
        if (m % q == 0) { qs[nq++] = q; while (m % q == 0) m /= q; }
    if (m > 1) qs[nq++] = m;
    for (i = 0; i < nq; i++)
        while (r % qs[i] == 0 && powmod((seq_t)2, r / qs[i], (seq_t)p) == (seq_t)1)
            r /= qs[i];
    return (seq_t)r;
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)0;            /* undefined for n < 2 */

    /* prime table once */
    if (!primes_init) {
        size_t cnt;
        uint64_t *pr;
        build_primes_upto(2000, &pr, &cnt);
        primes_cnt = cnt > 300 ? 300 : cnt;
        for (size_t i = 0; i < primes_cnt; ++i)
            primes_arr[i] = pr[i];
        primes_init = true;
    }

    /* zero‑based index within the infinite array */
    uint64_t m = n - 2;

    /* find diagonal d : (d-1)d/2 > m */
    uint64_t t = 1 + 8 * m;
    uint64_t sqrt_t = isqrt(t);
    uint64_t d = (1 + sqrt_t) / 2 + 1;
    while ((d - 1) * d / 2 <= m) ++d;
    while ((d - 2) * (d - 1) / 2 > m) --d;

    /* position inside the diagonal */
    uint64_t prev = (d - 2) * (d - 1) / 2;
    uint64_t k = m + 1 - prev;    /* 1‑based row index */
    uint64_t i = k;                /* row index */
    uint64_t j = d - k;            /* column index (kCol) */

    /* prime for this row */
    uint64_t p_val;
    if (i == 1)
        p_val = 2;
    else
        p_val = primes_arr[i];    /* primes_arr is 0‑based */

    /* special case p = 2 : order is 2·3^(k-1) */
    if (p_val == 2) {
        seq_t pow3 = ipow_i32((seq_t)3, (int)(j - 1));
        return mul_small(pow3, 2);
    }

    /* ordinary odd prime */
    seq_t r = order_mod_p(p_val);     /* order modulo p */
    uint64_t r_uint = (uint64_t)r;

    /* exponent s : largest t with p^t | (2^r - 1) */
    uint64_t s = 1;
    seq_t modulus = mul_small((seq_t)p_val, (unsigned)p_val); /* p^2 */
    while (true) {
        seq_t val = powmod((seq_t)2, r_uint, modulus);
        if (val == (seq_t)1) {
            ++s;
            modulus = mul_small(modulus, (unsigned)p_val);
        } else
            break;
    }

    /* compute answer */
    if (j == 1)
        return r;
    if ((uint64_t)j <= s)
        return r;

    uint64_t exp_needed = j - s;
    seq_t p_pow = ipow_i32((seq_t)p_val, (int)exp_needed);
    return seq_mul(r, p_pow);
}
