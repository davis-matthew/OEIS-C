/*
 * A317389  a(0) = 0, a(1) = a(2) = 1; for n >= 3, a(n) =
 *          freq(a(g(n)),n)*freq(a(n-g(n)),n) where g = A000195 and freq(i, j)
 *          is the number of times i appears in the terms a(0) .. a(j-1).
 * https://oeis.org/A317389
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(0)=0, a(1)=a(2)=1; a(n) = freq(a(g(n)),n)*freq(a(n-g(n)),n),
 *            g(n)=floor(log(n)) (A000195); computed iteratively with a hash
 *            of value counts
 * Range:     u8 n <= 403, u16 n <= 22030, u32 n <= 65536, u64 n <= 65536,
 *            u128 n <= 65536, big any n
 * Validated: full, pass, 65537 terms through n = 65536 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

#define A195_FL 8
#define A195_IL 3
#define A195_L (A195_FL + A195_IL)
#define A195_KMAX 44

static uint64_t a195_thr[A195_KMAX + 1];
static int a195_ready = 0;

static void a195_mul(uint32_t *r, const uint32_t *x, const uint32_t *y)
{
    uint32_t t[2 * A195_L];
    int i, j;
    memset(t, 0, sizeof(t));
    for (i = 0; i < A195_L; i++) {
        uint64_t carry = 0;
        for (j = 0; j < A195_L; j++) {
            uint64_t cur = (uint64_t)x[i] * y[j] + t[i + j] + carry;
            t[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        t[i + A195_L] = (uint32_t)carry;
    }
    for (i = 0; i < A195_L; i++)
        r[i] = t[i + A195_FL];
}

static void a195_add(uint32_t *r, const uint32_t *x)
{
    uint64_t carry = 0;
    int i;
    for (i = 0; i < A195_L; i++) {
        uint64_t cur = (uint64_t)r[i] + x[i] + carry;
        r[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
}

static void a195_div_small(uint32_t *r, uint32_t d)
{
    uint64_t rem = 0;
    int i;
    for (i = A195_L - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | r[i];
        r[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static void a195_init(void)
{
    uint32_t e[A195_L], term[A195_L], p[A195_L];
    uint32_t j;
    int k;
    memset(e, 0, sizeof(e));
    memset(term, 0, sizeof(term));
    term[A195_FL] = 1;
    for (j = 1; j <= 80; j++) {
        a195_add(e, term);
        a195_div_small(term, j);
    }
    memset(p, 0, sizeof(p));
    p[A195_FL] = 1;
    for (k = 1; k <= A195_KMAX; k++) {
        a195_mul(p, p, e);
        a195_thr[k] = ((uint64_t)p[A195_FL + 1] << 32) | p[A195_FL];
    }
    a195_ready = 1;
}

static uint64_t A000195_g(uint64_t n)
{
    int k;
    uint64_t c = 0;
    if (!a195_ready)
        a195_init();
    for (k = 1; k <= A195_KMAX; k++) {
        if (n > a195_thr[k])
            c++;
        else
            break;
    }
    return c;
}

/* open-addressing hash: value -> count */
static uint64_t *h_key = NULL;
static uint64_t *h_cnt = NULL;
static unsigned char *h_used = NULL;
static size_t h_cap = 0, h_size = 0;

static uint64_t h_mix(uint64_t x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    return x;
}

static void h_insert_raw(uint64_t k, uint64_t c)
{
    size_t i = (size_t)(h_mix(k) & (h_cap - 1));
    while (h_used[i] && h_key[i] != k)
        i = (i + 1) & (h_cap - 1);
    if (!h_used[i]) {
        h_used[i] = 1;
        h_key[i] = k;
        h_cnt[i] = 0;
        h_size++;
    }
    h_cnt[i] += c;
}

static void h_grow(void)
{
    size_t oc = h_cap, i;
    uint64_t *ok = h_key, *oct = h_cnt;
    unsigned char *ou = h_used;
    h_cap = oc ? oc * 2 : 1024;
    h_key = (uint64_t *)calloc(h_cap, sizeof(uint64_t));
    h_cnt = (uint64_t *)calloc(h_cap, sizeof(uint64_t));
    h_used = (unsigned char *)calloc(h_cap, 1);
    h_size = 0;
    for (i = 0; i < oc; i++)
        if (ou[i])
            h_insert_raw(ok[i], oct[i]);
    free(ok);
    free(oct);
    free(ou);
}

static void h_add(uint64_t k)
{
    if ((h_size + 1) * 2 > h_cap)
        h_grow();
    h_insert_raw(k, 1);
}

static uint64_t h_get(uint64_t k)
{
    size_t i;
    if (!h_cap)
        return 0;
    i = (size_t)(h_mix(k) & (h_cap - 1));
    while (h_used[i]) {
        if (h_key[i] == k)
            return h_cnt[i];
        i = (i + 1) & (h_cap - 1);
    }
    return 0;
}

static seq_t *terms = NULL;
static size_t have = 0, capt = 0;

static void push(seq_t v)
{
    if (have == capt) {
        size_t nc = capt ? capt * 2 : 1024;
        terms = mem_resize(seq_t, terms, nc);
        capt = nc;
    }
    terms[have++] = v;
    h_add((uint64_t)(unsigned long long)v);
}

seq_t a(idx_t n)
{
    while (have <= (size_t)n) {
        size_t m = have;
        if (m == 0)
            push((seq_t)0);
        else if (m <= 2)
            push((seq_t)1);
        else {
            uint64_t g = A000195_g((uint64_t)m);
            seq_t x = terms[g];
            seq_t y = terms[m - g];
            uint64_t f1 = h_get((uint64_t)(unsigned long long)x);
            uint64_t f2 = h_get((uint64_t)(unsigned long long)y);
            push((seq_t)f1 * (seq_t)f2);
        }
    }
    return terms[n];
}
