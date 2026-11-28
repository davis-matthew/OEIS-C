/*
 * A162282  Values of sigma(n) for n in A162279.
 * https://oeis.org/A162282
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma(A162279(n)); computed by a divisor sieve, grouping
 *            numbers by (sigma, tau) and listing sigma for each group with at
 *            least 2 members, in increasing order of sigma then tau
 * Range:     u8 n <= 16, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef struct {
    uint64_t s;
    uint32_t t;
} A162282_pair;

static seq_t *A162282_seq = NULL;
static idx_t A162282_len = 0;

static int A162282_cmp(const void *p1, const void *p2)
{
    const A162282_pair *x = (const A162282_pair *)p1;
    const A162282_pair *y = (const A162282_pair *)p2;
    if (x->s != y->s) return x->s < y->s ? -1 : 1;
    if (x->t != y->t) return x->t < y->t ? -1 : 1;
    return 0;
}

static void A162282_pre(void)
{
    const uint64_t LIM = 2000000ULL;
    uint64_t *sg = (uint64_t *)calloc((size_t)LIM + 1, sizeof(uint64_t));
    uint32_t *tu = (uint32_t *)calloc((size_t)LIM + 1, sizeof(uint32_t));
    if (!sg || !tu) abort();
    for (uint64_t i = 1; i <= LIM; ++i)
        for (uint64_t j = i; j <= LIM; j += i) {
            sg[j] += i;
            tu[j] += 1;
        }
    size_t cnt = 0;
    for (uint64_t n = 1; n <= LIM; ++n)
        if (sg[n] <= LIM) ++cnt;
    A162282_pair *v = (A162282_pair *)malloc(cnt * sizeof(A162282_pair));
    if (!v) abort();
    size_t k = 0;
    for (uint64_t n = 1; n <= LIM; ++n)
        if (sg[n] <= LIM) {
            v[k].s = sg[n];
            v[k].t = tu[n];
            ++k;
        }
    free(sg);
    free(tu);
    qsort(v, cnt, sizeof(A162282_pair), A162282_cmp);

    size_t cap = 1024, len = 0;
    seq_t *out = mem_new(seq_t, cap);
    if (!out) abort();
    for (size_t i = 0; i < cnt;) {
        size_t j = i + 1;
        while (j < cnt && v[j].s == v[i].s && v[j].t == v[i].t) ++j;
        if (j - i >= 2) {
            if (len == cap) {
                cap <<= 1;
                seq_t *tmp = mem_resize(seq_t, out, cap);
                if (!tmp) abort();
                out = tmp;
            }
            out[len++] = (seq_t)v[i].s;
        }
        i = j;
    }
    free(v);
    A162282_seq = out;
    A162282_len = (idx_t)len;
}

seq_t a(idx_t n)
{
    if (!A162282_seq) A162282_pre();
    if (n == 0 || n > A162282_len) return 0;
    return A162282_seq[n - 1];
}
