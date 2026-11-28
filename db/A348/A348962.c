/*
 * A348962  Exponential harmonic numbers of type 1 (A348961) that are not
 *          squarefree.
 * https://oeis.org/A348962
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th non-squarefree k with esigma(k) | k*d_e(k)
 *            (esigma=A051377, d_e=A049419)
 * Range:     u8 n <= 1, u16 n <= 118, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint32_t *A348962_spf = NULL;
static uint64_t A348962_lim = 0;

static void A348962_build(uint64_t limit)
{
    if (A348962_spf) free(A348962_spf);
    A348962_spf = (uint32_t *)malloc((limit + 1) * sizeof(uint32_t));
    if (!A348962_spf) exit(1);
    A348962_lim = limit;
    for (uint64_t i = 0; i <= limit; ++i) A348962_spf[i] = 0;
    for (uint64_t i = 2; i <= limit; ++i) {
        if (A348962_spf[i] == 0) {
            A348962_spf[i] = (uint32_t)i;
            if (i <= limit / i)
                for (uint64_t j = i * i; j <= limit; j += i)
                    if (A348962_spf[j] == 0) A348962_spf[j] = (uint32_t)i;
        }
    }
}

static unsigned A348962_tau(unsigned e)
{
    unsigned c = 0;
    for (unsigned d = 1; d <= e; ++d)
        if (e % d == 0) c++;
    return c;
}

static bool A348962_test(uint64_t k)
{
    if (k > A348962_lim) {
        uint64_t nl = A348962_lim ? A348962_lim * 2 : 1024;
        while (nl < k) nl *= 2;
        A348962_build(nl);
    }
    uint64_t t = k;
    seq_t esig = 1;
    seq_t de = 1;
    bool nsf = false;
    while (t > 1) {
        uint64_t p = A348962_spf[t];
        unsigned e = 0;
        while (t % p == 0) { t /= p; e++; }
        if (e > 1) nsf = true;
        de *= (seq_t)A348962_tau(e);
        seq_t s = 0, pw = 1;
        for (unsigned f = 1; f <= e; ++f) {
            pw *= (seq_t)p;
            if (e % f == 0) s += pw;
        }
        esig *= s;
    }
    if (!nsf) return false;
    seq_t rhs = (seq_t)k * de;
    return (rhs % esig) == 0;
}

static seq_t *A348962_terms = NULL;
static size_t A348962_cnt = 0, A348962_cap = 0;
static uint64_t A348962_next = 2;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A348962_cnt < (size_t)n) {
        if (A348962_test(A348962_next)) {
            if (A348962_cnt >= A348962_cap) {
                size_t nc = A348962_cap ? A348962_cap * 2 : 64;
                seq_t *tmp = mem_resize(seq_t, A348962_terms, nc);
                if (!tmp) exit(1);
                A348962_terms = tmp;
                A348962_cap = nc;
            }
            A348962_terms[A348962_cnt++] = (seq_t)A348962_next;
        }
        ++A348962_next;
    }
    return A348962_terms[n - 1];
}
