/*
 * A344993  Number of polygons formed when every pair of vertices of a row of
 *          n adjacent congruent rectangles are joined by an infinite line.
 * https://oeis.org/A344993
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*n*(n+1) + 2*Sum_{i=2..n} (n+1-i)*(2*n+2-i)*phi(i)
 * Range:     u8 n <= 4, u16 n <= 20, u32 n <= 343, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Here phi(i) is Euler's totient function. */

#include <stdint.h>
#include <stdlib.h>

/* phi(i) for 0 <= i < phi_len, as plain integers, re-sieved into a doubling
   array (the old code copied into a fresh new[] array each time and leaked
   the old one, and kept appending to its prime list: out of memory at 9436) */
static uint64_t *phi_cache = NULL;
static size_t phi_len = 0;

static void ensure_phi_upto(idx_t n)
{
    size_t L, i, k, np = 0;
    uint64_t *pr;
    if (phi_len >= (size_t)n + 1) return;
    L = 2 * phi_len;
    if (L < (size_t)n + 1) L = (size_t)n + 1;
    free(phi_cache);
    phi_cache = (uint64_t *)malloc(L * sizeof(uint64_t));
    pr = (uint64_t *)malloc(L * sizeof(uint64_t));
    if (!phi_cache || !pr) abort();
    for (i = 0; i < L; i++) phi_cache[i] = 0;
    if (L > 1) phi_cache[1] = 1;
    for (i = 2; i < L; i++) {                  /* linear sieve */
        if (phi_cache[i] == 0) { phi_cache[i] = i - 1; pr[np++] = i; }
        for (k = 0; k < np && i * pr[k] < L; k++) {
            if (i % pr[k] == 0) { phi_cache[i * pr[k]] = phi_cache[i] * pr[k]; break; }
            phi_cache[i * pr[k]] = phi_cache[i] * (pr[k] - 1);
        }
    }
    free(pr);
    phi_len = L;
}

/* OEIS sequence A344993 */
seq_t a(idx_t n)
{
    if (n == 0)
        return 0;

    ensure_phi_upto(n);

    seq_t sum = 0;
    for (idx_t i = 2; i <= n; ++i) {
        seq_t term = (seq_t)(n + 1 - i) * (seq_t)(2 * n + 2 - i);
        term *= (seq_t)phi_cache[i];
        sum += term;
    }

    seq_t result = 2 * sum + 2 * (seq_t)n * (seq_t)(n + 1);
    return result;
}
