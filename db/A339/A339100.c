/*
 * A339100  a(n) = GCD({(2*n-k)*T(n,k)+(k+1)*T(n,k+1), k=0..n}), where T(n,k)
 *          stands for A214406 (the second-order Eulerian numbers of type B).
 * https://oeis.org/A339100
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd over k of (2n-k) T(n,k) + (k+1) T(n,k+1), T = A214406;
 *            big: rows computed exactly; fixed widths: 2^v2(n) prod p^e_p over
 *            primes p with (p-1) | n, e_p exact from the row mod p^K when p
 *            divides n/(p-1)
 * Range:     u8 n <= 11, u16 n <= 35, u32 n <= 119, u64 n <= 419,
 *            u128 n <= 1201, big any n
 * Validated: full, pass, 1201 terms through n = 1201 (2026-11-22)
 * Helpers:   mem, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#ifdef __cplusplus

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

/* big: the rows of A214406 in seq_t and the gcd taken exactly */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, m, k;
    seq_t *row = mem_new(seq_t, N + 2), *nx = mem_new(seq_t, N + 2), g = 0;
    row[0] = 1;
    for (m = 1; m <= N; m++) {
        for (k = 0; k <= m; k++) {
            seq_t v = 0;
            if (k >= 1) v += (seq_t)(4 * m - 2 * k - 1) * row[k - 1];
            if (k <= m - 1) v += (seq_t)(2 * k + 1) * row[k];
            nx[k] = v;
        }
        for (k = 0; k <= m; k++) row[k] = nx[k];
    }
    for (k = 0; k <= N; k++) {
        seq_t t = (seq_t)(2 * N - k) * row[k];
        if (k + 1 <= N) t += (seq_t)(k + 1) * row[k + 1];
        g = gcd(g, t);
    }
    mem_free(row);
    mem_free(nx);
    return g;
}

#else
/* fixed widths: a(n) = 2^v2(n) prod_{p >= 3, (p-1) | n} p^e_p (the original
   closed form, which matches the b-file), with e_p computed exactly where
   the closed form is unsure (p >= 5, p | n/(p-1)) */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include <stdlib.h>

/* exact p-adic valuation of a(n), from the row of A214406 taken mod p^K:
   v_p(gcd) = min over k of v_p((2n-k) T(n,k) + (k+1) T(n,k+1)), capped at K */
static unsigned A339100_vp_gcd(uint64_t n, uint64_t p)
{
    uint64_t M = 1, m, k;
    unsigned K = 0, best;
    unsigned __int128 *row, *nx;
    while (M <= ((uint64_t)1 << 62) / p) { M *= p; K++; }
    row = (unsigned __int128 *)calloc(n + 2, sizeof(unsigned __int128));
    nx = (unsigned __int128 *)calloc(n + 2, sizeof(unsigned __int128));
    if (!row || !nx) exit(EXIT_FAILURE);
    row[0] = 1;
    for (m = 1; m <= n; m++) {
        for (k = 0; k <= m; k++) {
            unsigned __int128 v = 0;
            if (k >= 1) v += (unsigned __int128)((4 * m - 2 * k - 1) % M) * row[k - 1];
            if (k <= m - 1) v += (unsigned __int128)((2 * k + 1) % M) * row[k];
            nx[k] = v % M;
        }
        for (k = 0; k <= m; k++) row[k] = nx[k];
    }
    best = K;
    for (k = 0; k <= n; k++) {
        unsigned __int128 t = (unsigned __int128)((2 * n - k) % M) * row[k] % M;
        unsigned c = 0;
        if (k + 1 <= n) t = (t + (unsigned __int128)((k + 1) % M) * row[k + 1]) % M;
        while (t != 0 && t % p == 0 && c < K) { t /= p; c++; }
        if (t == 0) c = K;
        if (c < best) best = c;
    }
    free(row); free(nx);
    return best;
}

#define PRIME_CAP 200000   /* sufficient for n up to ~1e5 */

static bool primes_inited = false;
static size_t prime_count = 0;
static uint64_t primes[PRIME_CAP];

static void init_primes(void)
{
    if (primes_inited) return;
    bool is_comp[PRIME_CAP];
    for (size_t i = 0; i < PRIME_CAP; ++i) is_comp[i] = false;
    is_comp[0] = is_comp[1] = true;
    for (size_t i = 2; i < PRIME_CAP; ++i) {
        if (!is_comp[i]) {
            primes[prime_count++] = (uint64_t)i;
            if (i * i < PRIME_CAP) {
                for (size_t j = i * i; j < PRIME_CAP; j += i)
                    is_comp[j] = true;
            }
        }
    }
    primes_inited = true;
}

seq_t a(idx_t n)
{
    /* The problem statement allows n starting from 1; if n==0, return 0. */
    if (n == 0) return (seq_t)0;

    init_primes();

    seq_t result = (seq_t)1;
    /* v2(n) */
    size_t v2 = 0;
    idx_t tmp = n;
    while ((tmp & 1ULL) == 0ULL) {
        ++v2;
        tmp >>= 1;
    }
    for (size_t i = 0; i < v2; ++i)
        result *= (seq_t)2;

    /* odd part of n */
    idx_t odd_part = tmp;   /* n after removing all factors of 2 */

    /* For every prime p ≥ 3 with p-1 | n */
    for (size_t i = 0; i < prime_count; ++i) {
        uint64_t p = primes[i];
        if (p < 3ULL) continue;
        uint64_t pm1 = p - 1ULL;
        if (pm1 > (uint64_t)n) break;
        if ((uint64_t)n % pm1 != 0ULL) continue;
        /* compute exponent e_p */
        unsigned exp = 1;
        if (p == 3ULL) {
            /* e_3 is 1 iff 2|n; we already know n even (since we removed 2's), so keep 1 */
        } else { /* p >= 5 */
            idx_t t = n / pm1;   /* integer division */
            if (t % p == 0ULL)
                exp = A339100_vp_gcd((uint64_t)n, p);   /* was 2: a(294) needs 7^3 */
        }
        for (unsigned k = 0; k < exp; ++k)
            result *= (seq_t)p;
    }
    return result;
}

#endif
