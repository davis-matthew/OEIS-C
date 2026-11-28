/*
 * A387903  Smallest k for which A386776(k) = n.
 * https://oeis.org/A387903
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{ k : A386776(k) = n }, found by searching upward over
 *            * the k with tau(k) >= n (needed, because A386776(k) <= tau(k)).
 *            The bound B * grows by 4x each round. Candidates are listed by a
 *            pruned DFS over prime * factorizations and checked in increasing
 *            order. * A386776(k) is counted using:...
 * Range:     u8 n <= 12, u16 n <= 53, u32 n <= 377, u64 n <= 377,
 *            u128 n <= 377, big any n
 * Validated: full, pass, 377 terms through n = 377 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *A387903_pr = NULL;
static size_t A387903_npr = 0;
static uint64_t *A387903_cand = NULL;
static size_t A387903_nc = 0, A387903_capc = 0;
static uint64_t A387903_B = 0, A387903_tgt = 0;

static uint64_t A387903_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 4294967295ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static void A387903_sieve(uint64_t L)
{
    char *s = (char *)calloc((size_t)(L + 1), 1);
    size_t cnt = 0, cap = 1024;
    free(A387903_pr);
    A387903_pr = (uint32_t *)malloc(cap * sizeof(uint32_t));
    for (uint64_t i = 2; i <= L; ++i) {
        if (s[i]) continue;
        if (cnt == cap) {
            cap *= 2;
            A387903_pr = (uint32_t *)realloc(A387903_pr, cap * sizeof(uint32_t));
        }
        A387903_pr[cnt++] = (uint32_t)i;
        for (uint64_t j = i * i; j <= L; j += i) s[j] = 1;
    }
    free(s);
    A387903_npr = cnt;
}

static void A387903_push(uint64_t v)
{
    if (A387903_nc == A387903_capc) {
        A387903_capc = A387903_capc ? 2 * A387903_capc : 4096;
        A387903_cand = (uint64_t *)realloc(A387903_cand,
                                           A387903_capc * sizeof(uint64_t));
    }
    A387903_cand[A387903_nc++] = v;
}

static void A387903_dfs(size_t start, uint64_t cur, uint64_t tau)
{
    if (tau >= A387903_tgt) A387903_push(cur);
    for (size_t j = start; j < A387903_npr; ++j) {
        uint64_t p = A387903_pr[j];
        uint64_t R = A387903_B / cur;
        if (p > R) break;
        if (tau < A387903_tgt) {
            unsigned k = 0;
            uint64_t t = 1;
            while (t <= R / p) { t *= p; ++k; }
            if (k < 40 && (tau << k) < A387903_tgt) break;
        }
        uint64_t c = cur, e = 0;
        while (c <= A387903_B / p) {
            c *= p; ++e;
            A387903_dfs(j + 1, c, tau * (e + 1));
        }
    }
}

static const uint64_t A387903_sp[16] =
    {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
static uint64_t A387903_best;

static void A387903_mdfs(int i, uint64_t cur, uint64_t tau, int maxe, uint64_t t)
{
    if (tau >= t) { if (cur < A387903_best) A387903_best = cur; return; }
    if (i >= 16) return;
    uint64_t c = cur;
    for (int e = 1; e <= maxe; ++e) {
        if (c > A387903_best / A387903_sp[i]) break;
        c *= A387903_sp[i];
        A387903_mdfs(i + 1, c, tau * (uint64_t)(e + 1), e, t);
    }
}

static uint64_t A387903_pw(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    if (m <= 4294967295ULL) {
        while (e) {
            if (e & 1) r = r * b % m;
            b = b * b % m;
            e >>= 1;
        }
    } else {
        while (e) {
            if (e & 1) r = (uint64_t)((unsigned __int128)r * b % m);
            b = (uint64_t)((unsigned __int128)b * b % m);
            e >>= 1;
        }
    }
    return r;
}

static int A387903_cmp(const void *x, const void *y)
{
    uint64_t a1 = *(const uint64_t *)x, b1 = *(const uint64_t *)y;
    return a1 < b1 ? -1 : (a1 > b1 ? 1 : 0);
}

/* returns 1 iff A386776(N) == tgt */
static int A387903_eval(uint64_t N, uint64_t tgt)
{
    uint64_t q[64], Q[64], lam[64], Nm[64];
    unsigned e[64], f[64];
    int k = 0;
    uint64_t rem = N;
    for (size_t i = 0; i < A387903_npr; ++i) {
        uint64_t p = A387903_pr[i];
        if (p * p > rem) break;
        if (rem % p == 0) {
            unsigned c = 0; uint64_t pe = 1;
            while (rem % p == 0) { rem /= p; ++c; pe *= p; }
            q[k] = p; e[k] = c; Q[k] = pe; ++k;
        }
    }
    if (rem > 1) { q[k] = rem; e[k] = 1; Q[k] = rem; ++k; }

    uint64_t tau = 1;
    for (int i = 0; i < k; ++i) {
        tau *= (uint64_t)(e[i] + 1);
        lam[i] = (Q[i] / q[i]) * (q[i] - 1);
        Nm[i] = N % lam[i];
        f[i] = 0;
    }
    if (tau < tgt) return 0;

    uint64_t good = 0, bad = 0, d = 1;
    for (;;) {
        int ok = 1;
        if (d != N) {
            for (int i = 0; i < k && ok; ++i)
                if (f[i] && (uint64_t)f[i] * d < e[i]) ok = 0;
            for (int i = 0; i < k && ok; ++i) {
                if (f[i]) continue;
                uint64_t E = (Nm[i] + lam[i] - d % lam[i]) % lam[i];
                if (A387903_pw(d, E, Q[i]) != 1) ok = 0;
            }
        }
        if (ok) { if (++good > tgt) return 0; }
        else { ++bad; if (tau - bad < tgt) return 0; }

        int i = 0;
        while (i < k) {
            if (f[i] < e[i]) { f[i]++; d *= q[i]; break; }
            d /= Q[i]; f[i] = 0; ++i;
        }
        if (i == k) break;
    }
    return good == tgt;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t tgt = (uint64_t)n;
    A387903_tgt = tgt;

    A387903_best = UINT64_MAX;
    A387903_mdfs(0, 1, 1, 60, (tgt + 1) / 2);
    uint64_t Mhalf = A387903_best;
    if (Mhalf == 0) Mhalf = 1;

    uint64_t prevB = 0, B = 256;
    for (;;) {
        A387903_B = B;
        uint64_t L1 = B / Mhalf, L2 = A387903_isqrt(B);
        uint64_t Lp = (L1 > L2 ? L1 : L2) + 2;
        A387903_sieve(Lp);
        A387903_nc = 0;
        A387903_dfs(0, 1, 1);
        if (A387903_nc > 1)
            qsort(A387903_cand, A387903_nc, sizeof(uint64_t), A387903_cmp);
        for (size_t i = 0; i < A387903_nc; ++i) {
            uint64_t c = A387903_cand[i];
            if (c <= prevB) continue;
            if (A387903_eval(c, tgt)) return (seq_t)c;
        }
        prevB = B;
        B *= 4;
    }
}
