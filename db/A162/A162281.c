/*
 * A162281  Values of sigma_0(n) for n in A162279.
 * https://oeis.org/A162281
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000005(A162279(n)); computed by a divisor sieve up to
 *            2000000, grouping numbers by (sigma, tau) and listing groups in
 *            order of increasing sigma, then tau
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint64_t sigma;
    uint32_t tau;
    uint32_t n;
} A162281_triple;

static uint32_t *A162281_vals = NULL;
static uint64_t A162281_len = 0;

static int A162281_cmp(const void *p1, const void *p2)
{
    const A162281_triple *x = (const A162281_triple *)p1;
    const A162281_triple *y = (const A162281_triple *)p2;
    if (x->sigma != y->sigma) return (x->sigma < y->sigma) ? -1 : 1;
    if (x->tau != y->tau) return (x->tau < y->tau) ? -1 : 1;
    if (x->n != y->n) return (x->n < y->n) ? -1 : 1;
    return 0;
}

static void A162281_precompute(void)
{
    const uint64_t LIMIT = 2000000ULL;
    uint64_t *sg = (uint64_t *)calloc((size_t)LIMIT + 1, sizeof(uint64_t));
    uint32_t *ta = (uint32_t *)calloc((size_t)LIMIT + 1, sizeof(uint32_t));
    if (!sg || !ta) abort();
    for (uint64_t i = 1; i <= LIMIT; ++i)
        for (uint64_t j = i; j <= LIMIT; j += i) {
            sg[j] += i;
            ta[j] += 1;
        }
    A162281_triple *t = (A162281_triple *)malloc((size_t)LIMIT * sizeof(A162281_triple));
    if (!t) abort();
    for (uint64_t n = 1; n <= LIMIT; ++n) {
        t[n - 1].sigma = sg[n];
        t[n - 1].tau = ta[n];
        t[n - 1].n = (uint32_t)n;
    }
    free(sg);
    free(ta);
    qsort(t, (size_t)LIMIT, sizeof(A162281_triple), A162281_cmp);

    size_t cap = 1024, len = 0;
    uint32_t *out = (uint32_t *)malloc(cap * sizeof(uint32_t));
    if (!out) abort();
    for (uint64_t i = 0; i < LIMIT; ) {
        uint64_t j = i + 1;
        while (j < LIMIT && t[j].sigma == t[i].sigma && t[j].tau == t[i].tau)
            ++j;
        if (j - i >= 2) {
            if (len == cap) {
                cap <<= 1;
                uint32_t *tmp = (uint32_t *)realloc(out, cap * sizeof(uint32_t));
                if (!tmp) abort();
                out = tmp;
            }
            out[len++] = t[i].tau;
        }
        i = j;
    }
    free(t);
    A162281_vals = out;
    A162281_len = (uint64_t)len;
}

seq_t a(idx_t n)
{
    if (!A162281_vals) A162281_precompute();
    if (n == 0 || n > A162281_len) return (seq_t)0;
    return (seq_t)A162281_vals[n - 1];
}
