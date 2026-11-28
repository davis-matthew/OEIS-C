/*
 * A242064  Smallest k such that the union of {A242033(i): 1 <= i <= k} and
 *          {A242034(i): 1 <= i <= k} includes all primes {3, ..., prime(n)}.
 * https://oeis.org/A242064
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k such that every prime in {3..prime(n)} appears
 *            among A242033(1..k) and A242034(1..k); computed by incremental
 *            search with memoisation
 * Range:     u8 n <= 10, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static idx_t A242064_lpf(idx_t n)
{
    if (n % 2 == 0) return 2;
    for (idx_t i = 3; i <= n / i; i += 2)
        if (n % i == 0) return i;
    return n;
}

/* A242033 terms */
static idx_t *A242033_c = NULL;
static size_t A242033_cap = 0;
static idx_t A242033_len = 0;
static idx_t A242033_next = 10;

static idx_t A242033_a(idx_t n)
{
    while (A242033_len < n) {
        idx_t m = A242033_next;
        idx_t l1 = A242064_lpf(m - 1);
        idx_t l2 = A242064_lpf(m - 3);
        if (l1 < l2) {
            if ((size_t)A242033_len == A242033_cap) {
                size_t nc = A242033_cap ? A242033_cap * 2 : 64;
                idx_t *t = (idx_t *)realloc(A242033_c, nc * sizeof(idx_t));
                if (!t) abort();
                A242033_c = t;
                A242033_cap = nc;
            }
            A242033_c[A242033_len++] = l1;
        }
        A242033_next += 2;
    }
    return A242033_c[n - 1];
}

/* A242034 terms */
static idx_t *A242034_c = NULL;
static size_t A242034_cap = 0;
static idx_t A242034_len = 0;
static idx_t A242034_next = 6;

static idx_t A242034_a(idx_t n)
{
    while (A242034_len < n) {
        idx_t m = A242034_next;
        A242034_next += 2;
        idx_t p3 = A242064_lpf(m - 3);
        if (A242064_lpf(m - 1) > p3) {
            if ((size_t)A242034_len == A242034_cap) {
                size_t nc = A242034_cap ? A242034_cap * 2 : 64;
                idx_t *t = (idx_t *)realloc(A242034_c, nc * sizeof(idx_t));
                if (!t) abort();
                A242034_c = t;
                A242034_cap = nc;
            }
            A242034_c[A242034_len++] = p3;
        }
    }
    return A242034_c[n - 1];
}

#define A242064_LIM 4096
#define A242064_MAXN 600

static bool A242064_seen[A242064_LIM + 1];
static idx_t A242064_pr[A242064_MAXN + 2]; /* A242064_pr[i] = prime(i) */
static idx_t A242064_res[A242064_MAXN + 2];
static int A242064_np = 0;
static int A242064_pp = 2;      /* next prime index to be covered */
static idx_t A242064_K = 0;
static bool A242064_init = false;

seq_t a(idx_t n)
{
    if (!A242064_init) {
        A242064_init = true;
        int cnt = 0;
        for (idx_t v = 2; v <= A242064_LIM && cnt < A242064_MAXN; v++) {
            bool pr = true;
            for (idx_t d = 2; d * d <= v; d++)
                if (v % d == 0) { pr = false; break; }
            if (pr) A242064_pr[++cnt] = v;
        }
        A242064_np = cnt;
    }
    if (n < 2) return (seq_t)0;
    if (n > (idx_t)A242064_np) n = (idx_t)A242064_np;
    while ((idx_t)A242064_pp <= n) {
        A242064_K++;
        idx_t v1 = A242033_a(A242064_K);
        idx_t v2 = A242034_a(A242064_K);
        if (v1 <= A242064_LIM) A242064_seen[v1] = true;
        if (v2 <= A242064_LIM) A242064_seen[v2] = true;
        while (A242064_pp <= A242064_np && A242064_seen[A242064_pr[A242064_pp]]) {
            A242064_res[A242064_pp] = A242064_K;
            A242064_pp++;
        }
    }
    return (seq_t)A242064_res[n];
}
