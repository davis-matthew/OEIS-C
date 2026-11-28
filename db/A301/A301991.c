/*
 * A301991  Terms of A301857 where both A301857(n) and its counterpart are
 *          composite.
 * https://oeis.org/A301991
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. For v = 1, 4, 8, 12, ... find the least j with
 *            A023900(j) = +v and the least k with A023900(k) = -v. If
 *            gcd(j,k) = 1, the pair gives the A301857 term min(j,k). Keep it
 *            when both j and k are composite
 * Range:     u8 n <= 1, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A301991_terms = 0;
static uint64_t A301991_tcnt = 0, A301991_tcap = 0;
static uint64_t A301991_lastv = 0;

static uint64_t A301991_cand[1024];
static int A301991_nc;
static uint64_t A301991_best[2];

static int A301991_isprime(uint64_t p)
{
    if (p < 2) return 0;
    if (p % 2 == 0) return p == 2;
    for (uint64_t d = 3; d * d <= p; d += 2)
        if (p % d == 0) return 0;
    return 1;
}

static int A301991_composite(uint64_t x)
{
    return x > 1 && !A301991_isprime(x);
}

static uint64_t A301991_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void A301991_upd(int par, uint64_t x)
{
    if (A301991_best[par] == 0 || x < A301991_best[par]) A301991_best[par] = x;
}

static void A301991_dfs(int idx, uint64_t rem, uint64_t prod, int par)
{
    if (rem == 1) {
        A301991_upd(par, prod);
        A301991_upd(par ^ 1, prod * 2);
        return;
    }
    for (int i = idx; i < A301991_nc; i++) {
        uint64_t d = A301991_cand[i] - 1;
        if (d > rem) break;
        if (rem % d == 0)
            A301991_dfs(i + 1, rem / d, prod * A301991_cand[i], par ^ 1);
    }
}

/* returns min(j,k) if the minimal pair is coprime and both composite, else 0 */
static uint64_t A301991_solve(uint64_t v)
{
    A301991_nc = 0;
    for (uint64_t d = 1; d * d <= v; d++) {
        if (v % d) continue;
        uint64_t e[2];
        e[0] = d; e[1] = v / d;
        for (int t = 0; t < 2; t++) {
            if (t == 1 && e[1] == e[0]) continue;
            uint64_t dd = e[t];
            if (dd < 2 || (dd & 1)) continue;
            if (!A301991_isprime(dd + 1)) continue;
            if (A301991_nc < 1024) A301991_cand[A301991_nc++] = dd + 1;
        }
    }
    for (int i = 1; i < A301991_nc; i++) {
        uint64_t x = A301991_cand[i];
        int k = i - 1;
        while (k >= 0 && A301991_cand[k] > x) { A301991_cand[k + 1] = A301991_cand[k]; k--; }
        A301991_cand[k + 1] = x;
    }
    A301991_best[0] = A301991_best[1] = 0;
    A301991_dfs(0, v, 1, 0);
    uint64_t j = A301991_best[0], k = A301991_best[1];
    if (j == 0 || k == 0) return 0;
    if (A301991_gcd(j, k) != 1) return 0;
    if (!A301991_composite(j) || !A301991_composite(k)) return 0;
    return j < k ? j : k;
}

static void A301991_add(uint64_t t)
{
    if (A301991_tcnt >= A301991_tcap) {
        A301991_tcap = A301991_tcap ? A301991_tcap * 2 : 256;
        A301991_terms = (uint64_t *)realloc(A301991_terms, A301991_tcap * sizeof(uint64_t));
    }
    A301991_terms[A301991_tcnt++] = t;
}

seq_t a(idx_t n)
{
    while (A301991_tcnt < (uint64_t)n) {
        if (A301991_lastv == 0) A301991_lastv = 1;
        else if (A301991_lastv == 1) A301991_lastv = 4;
        else A301991_lastv += 4;
        uint64_t r = A301991_solve(A301991_lastv);
        if (r) A301991_add(r);
    }
    return (seq_t)A301991_terms[(uint64_t)n - 1];
}
