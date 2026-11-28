/*
 * A245175  Second differences of A038580.
 * https://oeis.org/A245175
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = b(n+2) - 2*b(n+1) + b(n), where b(k) = A038580(k) =
 *            prime(prime(prime(k)))
 * Range:     i8 n <= 15, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A245175_pr = NULL;
static size_t A245175_cnt = 0;
static size_t A245175_lim = 0;

static void A245175_rebuild(size_t limit)
{
    uint8_t *comp = (uint8_t *)calloc(limit + 1, 1);
    if (!comp) abort();
    for (size_t i = 2; i * i <= limit; ++i)
        if (!comp[i])
            for (size_t j = i * i; j <= limit; j += i) comp[j] = 1;
    size_t c = 0;
    for (size_t i = 2; i <= limit; ++i) if (!comp[i]) ++c;
    uint64_t *np = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
    if (!np) abort();
    size_t k = 0;
    for (size_t i = 2; i <= limit; ++i) if (!comp[i]) np[k++] = i;
    free(comp);
    free(A245175_pr);
    A245175_pr = np;
    A245175_cnt = c;
    A245175_lim = limit;
}

static uint64_t A245175_prime(uint64_t k)
{
    if (k == 0) return 0;
    if (A245175_cnt < k) {
        size_t limit = A245175_lim ? A245175_lim : 1024;
        while (1) {
            limit *= 2;
            A245175_rebuild(limit);
            if (A245175_cnt >= k) break;
        }
    }
    return A245175_pr[k - 1];
}

static uint64_t A038580_b(uint64_t n)
{
    uint64_t p1 = A245175_prime(n);
    uint64_t p2 = A245175_prime(p1);
    return A245175_prime(p2);
}

seq_t a(idx_t n)
{
    seq_t b0 = (seq_t)A038580_b((uint64_t)n);
    seq_t b1 = (seq_t)A038580_b((uint64_t)n + 1);
    seq_t b2 = (seq_t)A038580_b((uint64_t)n + 2);
    return b2 - 2 * b1 + b0;
}
