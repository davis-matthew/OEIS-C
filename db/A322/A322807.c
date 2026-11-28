/*
 * A322807  Lexicographically earliest such sequence a that a(i) = a(j) =>
 *          f(i) = f(j) for all i, j, where f(n) = -1 if n is an odd prime,
 *          and f(n) = A285330(n) for all other numbers.
 * https://oeis.org/A322807
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/sieve: f(n) = -1 if n is an odd prime, else A285330(n)
 *            (A048675(n) if n squarefree, else A285328(n) = max k < n with
 *            rad(k) = rad(n)); a(n) = number of distinct f-values whose first
 *            occurrence is <= the first occurrence of f(n) (restricted growth
 *            labeling of f over 1..n)
 * Range:     u8 n <= 374, u16 n <= 40030, u32 n <= 39296, u64 n <= 39783,
 *            u128 n <= 39956, big n <= 39327
 * Validated: full, timeout, 39327 terms through n = 39327 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct { uint64_t tag; uint64_t v; uint64_t i; } A322807_pr;

static int A322807_cmp(const void *x, const void *y)
{
    const A322807_pr *p = (const A322807_pr *)x, *q = (const A322807_pr *)y;
    if (p->tag != q->tag) return p->tag < q->tag ? -1 : 1;
    if (p->v != q->v) return p->v < q->v ? -1 : 1;
    if (p->i != q->i) return p->i < q->i ? -1 : 1;
    return 0;
}

static void A322807_rec(size_t pos, uint64_t prod, const uint64_t *primes, size_t cnt,
                        uint64_t N, uint64_t *best)
{
    if (pos == cnt) {
        if (prod < N && prod > *best) *best = prod;
        return;
    }
    uint64_t p = primes[pos];
    uint64_t cur = prod;
    for (;;) {
        if (cur > (N - 1) / p) break;
        cur *= p;
        A322807_rec(pos + 1, cur, primes, cnt, N, best);
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    uint32_t *spf = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t *pix = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t pc = 0;
    for (size_t i = 2; i <= N; ++i) {
        if (spf[i] == 0) {
            pix[i] = ++pc;
            for (size_t j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }

    A322807_pr *arr = (A322807_pr *)malloc(N * sizeof(A322807_pr));
    for (size_t m = 1; m <= N; ++m) {
        uint64_t tag = 0, v = 0;
        if (m > 1) {
            uint64_t primes[32], exps[32];
            size_t cnt = 0;
            size_t r = m;
            while (r > 1) {
                uint32_t p = spf[r];
                uint64_t e = 0;
                while (r % p == 0) { r /= p; ++e; }
                primes[cnt] = p; exps[cnt] = e; ++cnt;
            }
            bool sqfree = true;
            for (size_t i = 0; i < cnt; ++i)
                if (exps[i] > 1) { sqfree = false; break; }
            if (cnt == 1 && exps[0] == 1 && primes[0] % 2 == 1) {
                tag = 2; v = 0;
            } else if (sqfree) {
                bool big = false;
                uint64_t sum = 0;
                for (size_t i = 0; i < cnt; ++i) {
                    uint32_t pi = pix[primes[i]];
                    if (pi > 63) { big = true; break; }
                    sum += (uint64_t)1 << (pi - 1);
                }
                if (big) { tag = 1; v = (uint64_t)m; }
                else { tag = 0; v = sum; }
            } else {
                uint64_t best = 0;
                A322807_rec(0, 1, primes, cnt, (uint64_t)m, &best);
                if (best == 0) best = 1;
                tag = 0; v = best;
            }
        }
        arr[m - 1].tag = tag;
        arr[m - 1].v = v;
        arr[m - 1].i = m;
    }
    uint64_t ttag = arr[N - 1].tag, tv = arr[N - 1].v;
    qsort(arr, N, sizeof(A322807_pr), A322807_cmp);
    uint64_t first = 0;
    for (size_t k = 0; k < N; ++k)
        if (arr[k].tag == ttag && arr[k].v == tv) { first = arr[k].i; break; }
    uint64_t label = 0;
    for (size_t k = 0; k < N; ++k) {
        if (k == 0 || arr[k].v != arr[k - 1].v || arr[k].tag != arr[k - 1].tag) {
            if (arr[k].i <= first) label++;
        }
    }
    free(arr);
    free(spf);
    free(pix);
    return (seq_t)label;
}
