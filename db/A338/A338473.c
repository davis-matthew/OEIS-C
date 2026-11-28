/*
 * A338473  Numbers that can be written as the sum of two brilliant numbers
 *          (A078972).
 * https://oeis.org/A338473
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number k that equals x + y for brilliant numbers x,
 *            y (A078972); computed by sieve with doubling limit
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

static int A338473_digits(uint64_t x)
{
    int d = 0;
    while (x) { ++d; x /= 10; }
    return d;
}

static uint64_t *A338473_terms = NULL;
static size_t A338473_cnt = 0;

static void A338473_build(uint64_t L)
{
    uint64_t H = L / 2 + 1;
    char *comp = (char *)calloc(H + 1, 1);
    uint64_t *pr = (uint64_t *)malloc((H + 1) * sizeof(uint64_t));
    size_t np = 0;
    uint64_t i, p;
    if (!comp || !pr) abort();
    for (p = 2; p <= H; ++p) {
        if (!comp[p]) {
            pr[np++] = p;
            for (i = p * p; i <= H; i += p) comp[i] = 1;
        }
    }
    char *isb = (char *)calloc(L + 1, 1);
    if (!isb) abort();
    for (size_t a = 0; a < np; ++a) {
        int da = A338473_digits(pr[a]);
        if (pr[a] * pr[a] > L) break;
        for (size_t b = a; b < np; ++b) {
            uint64_t m = pr[a] * pr[b];
            if (m > L) break;
            if (A338473_digits(pr[b]) != da) break;
            isb[m] = 1;
        }
    }
    uint64_t *br = (uint64_t *)malloc((L + 1) * sizeof(uint64_t) / 2 + 16);
    size_t nb = 0;
    for (i = 1; i <= L; ++i)
        if (isb[i]) br[nb++] = i;
    char *mark = (char *)calloc(L + 1, 1);
    if (!mark) abort();
    for (size_t a = 0; a < nb; ++a) {
        for (size_t b = a; b < nb; ++b) {
            uint64_t s = br[a] + br[b];
            if (s > L) break;
            mark[s] = 1;
        }
    }
    size_t c = 0;
    for (i = 1; i <= L; ++i) if (mark[i]) ++c;
    free(A338473_terms);
    A338473_terms = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
    if (!A338473_terms) abort();
    c = 0;
    for (i = 1; i <= L; ++i) if (mark[i]) A338473_terms[c++] = i;
    A338473_cnt = c;
    free(mark); free(br); free(isb); free(pr); free(comp);
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    if (n < 1) return (seq_t)0;
    while (A338473_cnt < (size_t)n) {
        L = (L == 0) ? 256 : L * 2;
        A338473_build(L);
    }
    return (seq_t)A338473_terms[n - 1];
}
