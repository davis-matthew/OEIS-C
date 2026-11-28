/*
 * A387160  Terms of the form prime * m^2 in A351554.
 * https://oeis.org/A387160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k = p*m^2 (p prime, exactly one odd exponent) with
 *            A351555(k) = 0. Search by enumeration: for each m, p = 2 or p+1
 *            = 2^a * t where t is smooth over the odd primes dividing m and
 *            their next primes (otherwise an odd prime of p+1 would be a bad
 *            factor of sigma(k)); each candidate is chec...
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 28, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   is_prime_u64, isqrt_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/next_prime.h"
#include "../utils/is_prime_u64.h"
#include "../utils/isqrt_u64.h"

static uint64_t *A387160_terms = NULL;
static size_t A387160_cnt = 0, A387160_cap = 0;
static uint64_t A387160_L = 0;

static uint32_t *A387160_spf = NULL;
static uint64_t A387160_SL = 0;

/* current m context */
static uint64_t A387160_mr[20];
static unsigned A387160_mf[20];
static uint64_t A387160_mnp[20];
static int A387160_mc = 0;
static uint64_t A387160_m = 0;
static uint64_t A387160_X = 0;
static uint64_t A387160_S[48];
static int A387160_ns = 0;

static uint64_t A387160_nextp_small(uint64_t r)
{
    uint64_t x = r + 1;
    while (x <= A387160_SL && A387160_spf[x] != x) x++;
    if (x > A387160_SL) return next_prime(r);
    return x;
}

static void A387160_push(uint64_t k)
{
    if (A387160_cnt == A387160_cap) {
        size_t nc = A387160_cap ? A387160_cap * 2 : 256;
        A387160_terms = (uint64_t *)realloc(A387160_terms, nc * sizeof(uint64_t));
        A387160_cap = nc;
    }
    A387160_terms[A387160_cnt++] = k;
}

static void A387160_candidate(uint64_t p, uint64_t pnext)
{
    uint64_t P[24], N[24], T[50];
    unsigned E[24], V[50];
    int np = 0, nt = 0, i, j;
    int pidx = -1;
    for (i = 0; i < A387160_mc; i++) {
        P[np] = A387160_mr[i];
        E[np] = 2 * A387160_mf[i];
        N[np] = A387160_mnp[i];
        if (P[np] == p) pidx = np;
        np++;
    }
    if (pidx >= 0) E[pidx] += 1;
    else { P[np] = p; E[np] = 1; N[np] = pnext; pidx = np; np++; }

    T[nt++] = 2;
    for (i = 0; i < np; i++) { if (P[i] != 2) T[nt++] = P[i]; T[nt++] = N[i]; }
    for (i = 0; i < nt; i++) V[i] = 0;

    /* process p's piece first for early rejection */
    for (int ord = 0; ord < np; ord++) {
        int idx = (ord == 0) ? pidx : (ord <= pidx ? ord - 1 : ord);
        uint64_t q = P[idx], s = 1, pe = 1;
        for (unsigned e = 0; e < E[idx]; e++) { pe *= q; s += pe; }
        for (j = 0; j < nt && s > 1; j++) {
            uint64_t t = T[j];
            while (s % t == 0) { s /= t; V[j]++; }
        }
        if (s != 1) return;
    }
    for (j = 1; j < nt; j++) {
        if (V[j] == 0) continue;
        uint64_t q = T[j];
        if (q == 2) continue;
        bool inN = false;
        for (i = 0; i < np; i++) if (N[i] == q) { inN = true; break; }
        if (inN) continue;
        unsigned ek = 0;
        for (i = 0; i < np; i++) if (P[i] == q) { ek = E[i]; break; }
        if (ek != V[j]) return;
    }
    A387160_push(p * A387160_m * A387160_m);
}

static void A387160_process(uint64_t t)
{
    uint64_t X = A387160_X;
    for (uint64_t v = 2 * t; v - 1 <= X; v *= 2) {
        uint64_t p = v - 1;
        if (p >= 3 && is_prime_u64(p))
            A387160_candidate(p, next_prime(p));
        if (v > X) break;
    }
}

static void A387160_dfs(int idx, uint64_t t, uint64_t lim)
{
    A387160_process(t);
    for (int i = idx; i < A387160_ns; i++) {
        uint64_t q = A387160_S[i];
        if (t > lim / q) break;
        uint64_t nt = t * q;
        for (;;) {
            A387160_dfs(i + 1, nt, lim);
            if (nt > lim / q) break;
            nt *= q;
        }
    }
}

static void A387160_compute(uint64_t L)
{
    uint64_t M = isqrt_u64(L / 2) + 1;
    uint64_t SL = M + 2000;
    uint32_t *spf = (uint32_t *)calloc((size_t)SL + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= SL; i++) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            for (uint64_t j = i * i; j <= SL; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    A387160_spf = spf;
    A387160_SL = SL;
    A387160_cnt = 0;

    for (uint64_t m = 1; 2 * m * m <= L; m++) {
        uint64_t x = m;
        int c = 0;
        while (x > 1) {
            uint64_t r = spf[x];
            unsigned f = 0;
            while (x % r == 0) { x /= r; f++; }
            A387160_mr[c] = r;
            A387160_mf[c] = f;
            A387160_mnp[c] = A387160_nextp_small(r);
            c++;
        }
        A387160_mc = c;
        A387160_m = m;
        A387160_X = L / (m * m);

        /* p = 2 */
        A387160_candidate(2, 3);

        if (3 * m * m <= L) {
            int ns = 0;
            for (int i = 0; i < c; i++) {
                uint64_t cand[2];
                cand[0] = A387160_mr[i];
                cand[1] = A387160_mnp[i];
                for (int z = 0; z < 2; z++) {
                    uint64_t q = cand[z];
                    if (q == 2) continue;
                    bool dup = false;
                    for (int y = 0; y < ns; y++) if (A387160_S[y] == q) { dup = true; break; }
                    if (!dup) A387160_S[ns++] = q;
                }
            }
            for (int i = 1; i < ns; i++) {
                uint64_t v = A387160_S[i];
                int j = i - 1;
                while (j >= 0 && A387160_S[j] > v) { A387160_S[j + 1] = A387160_S[j]; j--; }
                A387160_S[j + 1] = v;
            }
            A387160_ns = ns;
            A387160_dfs(0, 1, (A387160_X + 1) / 2);
        }
    }
    free(spf);
    A387160_spf = NULL;

    /* sort terms */
    for (size_t i = 1; i < A387160_cnt; i++) {
        uint64_t v = A387160_terms[i];
        size_t j = i;
        while (j > 0 && A387160_terms[j - 1] > v) { A387160_terms[j] = A387160_terms[j - 1]; j--; }
        A387160_terms[j] = v;
    }
    A387160_L = L;
}

seq_t a(idx_t n)
{
    if (A387160_L == 0) A387160_compute((uint64_t)1 << 20);
    while (A387160_cnt < (size_t)n && A387160_L < ((uint64_t)1 << 61))
        A387160_compute(A387160_L * 4);
    return (seq_t)A387160_terms[n - 1];
}
