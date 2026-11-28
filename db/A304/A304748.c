/*
 * A304748  Restricted growth sequence transform of A291759(n), formed from
 *          2-digits in ternary representation of A048673(n).
 * https://oeis.org/A304748
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of b(n), where b(n)
 *            = sum of 2^j over positions j (from least significant) with
 *            ternary digit 2 in A048673(n); A048673(n) = (A003961(n)+1)/2
 * Range:     u8 n <= 3499, u16 n <= 33442, u32 n <= 33516, u64 n <= 33536,
 *            u128 n <= 33141, big n <= 33148
 * Validated: full, timeout, 33148 terms through n = 33148 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

typedef struct { uint64_t key; uint64_t idx; } A304748_pair;

static int A304748_cmp(const void *x, const void *y)
{
    const A304748_pair *p = (const A304748_pair *)x;
    const A304748_pair *q = (const A304748_pair *)y;
    if (p->key != q->key) return p->key < q->key ? -1 : 1;
    if (p->idx != q->idx) return p->idx < q->idx ? -1 : 1;
    return 0;
}

static uint64_t A304748_key(uint64_t n)
{
    uint64_t m;
    if (n == 1) m = 1;
    else {
        uint64_t primes[64], exps[64];
        size_t cnt = 0;
        factor_u64(n, primes, exps, &cnt);
        uint64_t prod = 1;
        for (size_t i = 0; i < cnt; ++i) {
            uint64_t np = next_prime(primes[i]);
            for (uint64_t k = 0; k < exps[i]; ++k) prod *= np;
        }
        m = (prod + 1) / 2;
    }
    uint64_t r = 0;
    int pos = 0;
    while (m > 0) {
        if (m % 3 == 2) r |= ((uint64_t)1 << pos);
        m /= 3;
        pos++;
    }
    return r;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    A304748_pair *v = (A304748_pair *)malloc(N * sizeof(A304748_pair));
    unsigned char *isfirst = (unsigned char *)calloc(N + 1, 1);
    for (size_t i = 1; i <= N; ++i) {
        v[i - 1].key = A304748_key((uint64_t)i);
        v[i - 1].idx = i;
    }
    uint64_t target_key = v[N - 1].key;
    qsort(v, N, sizeof(A304748_pair), A304748_cmp);
    uint64_t firstidx = 0;
    for (size_t j = 0; j < N; ++j) {
        if (j == 0 || v[j].key != v[j - 1].key) {
            isfirst[v[j].idx] = 1;
            if (v[j].key == target_key) firstidx = v[j].idx;
        }
    }
    uint64_t c = 0;
    for (uint64_t i = 1; i <= firstidx; ++i) c += isfirst[i];
    free(v);
    free(isfirst);
    return (seq_t)c;
}
