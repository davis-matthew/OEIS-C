/*
 * A130336  Record values in A130335.
 * https://oeis.org/A130336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = A130335(A130337(n)), where A130337(n) = min{ m :
 *            A130335(m) > a(n-1) }, a(1) = 1. * A130335(m) depends only on m
 *            mod 4 and on which odd primes divide m or m+1: * for k >= 2 the
 *            value k is ruled out by an odd prime p | m when k == 0,-1 (mod
 *            p), by an odd * prime p | m+1 when k == 0,1 (mod p...
 * Range:     u8 n <= 18, u16 n <= 18, u32 n <= 18, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef unsigned __int128 A130336_u128;

#define A130336_PLIM 8192

static unsigned char A130336_comp[A130336_PLIM + 1];
static bool A130336_sieved = false;

static int A130336_W, A130336_np;
static uint32_t *A130336_mod;
static uint64_t *A130336_mA, *A130336_mB, *A130336_need, *A130336_full, *A130336_cov;
static A130336_u128 A130336_best;

static void A130336_sieve(void)
{
    if (A130336_sieved) return;
    A130336_comp[0] = A130336_comp[1] = 1;
    for (uint32_t i = 2; i * i <= A130336_PLIM; i++)
        if (!A130336_comp[i])
            for (uint32_t j = i * i; j <= A130336_PLIM; j += i) A130336_comp[j] = 1;
    A130336_sieved = true;
}

static uint32_t A130336_inv(uint32_t a, uint32_t p)
{
    int64_t t = 0, nt = 1, rr = p, nr = a;
    while (nr) {
        int64_t q = rr / nr, tmp;
        tmp = t - q * nt; t = nt; nt = tmp;
        tmp = rr - q * nr; rr = nr; nr = tmp;
    }
    if (t < 0) t += p;
    return (uint32_t)t;
}

/* smallest n >= 2 with n == r (mod M) */
static A130336_u128 A130336_minn(A130336_u128 r, A130336_u128 M, bool big)
{
    if (r >= 2) return r;
    if (big) return ~(A130336_u128)0;
    A130336_u128 n = r;
    while (n < 2) n += M;
    return n;
}

static void A130336_dfs(int i, A130336_u128 M, bool big, A130336_u128 r)
{
    int W = A130336_W;
    uint64_t *cov = A130336_cov + (size_t)i * W;
    const uint64_t *nd = A130336_need + (size_t)i * W;
    bool complete = true, needfail = false;
    for (int w = 0; w < W; w++) {
        uint64_t unc = A130336_full[w] & ~cov[w];
        if (unc) complete = false;
        if (unc & nd[w]) needfail = true;
    }
    A130336_u128 lb = A130336_minn(r, M, big);
    if (lb >= A130336_best) return;
    if (complete) { A130336_best = lb; return; }
    if (needfail || i >= A130336_np) return;

    uint32_t p = A130336_mod[i];
    uint64_t *nc = cov + W;
    for (int c = 0; c < 2; c++) {
        const uint64_t *mk = (c == 0 ? A130336_mA : A130336_mB) + (size_t)i * W;
        bool gain = false;
        for (int w = 0; w < W; w++) {
            if (mk[w] & A130336_full[w] & ~cov[w]) gain = true;
            nc[w] = cov[w] | mk[w];
        }
        if (!gain) continue;
        uint32_t res = (c == 0) ? 0u : p - 1u;
        uint32_t rm = (uint32_t)(r % p);
        if (big) {
            if (rm != res) continue;
            A130336_dfs(i + 1, M, true, r);
        } else {
            uint32_t mm = (uint32_t)(M % p);
            uint32_t t = (uint32_t)(((uint64_t)((res + p - rm) % p) * A130336_inv(mm, p)) % p);
            A130336_u128 r2 = r + M * (A130336_u128)t;
            A130336_u128 M2 = M * (A130336_u128)p;
            A130336_dfs(i + 1, M2, M2 >= A130336_best, r2);
        }
    }
    memcpy(nc, cov, (size_t)W * sizeof(uint64_t));
    A130336_dfs(i + 1, M, big, r);
}

/* least n >= 2 with A130335(n) > v */
static A130336_u128 A130336_search(uint32_t v)
{
    uint32_t top = v + 1 < 3 ? 3 : v + 1;
    int np = 1;
    for (uint32_t q = 3; q <= top; q += 2) if (!A130336_comp[q]) np++;
    int W = (int)((v + 1) / 64 + 1);
    A130336_W = W; A130336_np = np;
    A130336_mod = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)np);
    A130336_mA = (uint64_t *)calloc((size_t)np * W, sizeof(uint64_t));
    A130336_mB = (uint64_t *)calloc((size_t)np * W, sizeof(uint64_t));
    A130336_need = (uint64_t *)calloc((size_t)(np + 1) * W, sizeof(uint64_t));
    A130336_full = (uint64_t *)calloc((size_t)W, sizeof(uint64_t));
    A130336_cov = (uint64_t *)calloc((size_t)(np + 2) * W, sizeof(uint64_t));

    int idx = 0;
    A130336_mod[idx++] = 4;
    for (uint32_t q = 3; q <= top; q += 2) if (!A130336_comp[q]) A130336_mod[idx++] = q;

    for (uint32_t k = 2; k <= v; k++) A130336_full[k >> 6] |= (uint64_t)1 << (k & 63);
    for (int i = 0; i < np; i++) {
        uint32_t p = A130336_mod[i];
        for (uint32_t k = 2; k <= v; k++) {
            uint32_t km = k % p;
            if (km == 0 || km == p - 1) A130336_mA[(size_t)i * W + (k >> 6)] |= (uint64_t)1 << (k & 63);
            if (km == 0 || km == 1)     A130336_mB[(size_t)i * W + (k >> 6)] |= (uint64_t)1 << (k & 63);
        }
    }
    for (int w = 0; w < W; w++) A130336_need[(size_t)np * W + w] = A130336_full[w];
    for (int i = np - 1; i >= 0; i--)
        for (int w = 0; w < W; w++)
            A130336_need[(size_t)i * W + w] = A130336_need[(size_t)(i + 1) * W + w]
                & ~(A130336_mA[(size_t)i * W + w] | A130336_mB[(size_t)i * W + w]);

    A130336_u128 B = (A130336_u128)1 << 12;
    for (;;) {
        A130336_best = B;
        memset(A130336_cov, 0, (size_t)W * sizeof(uint64_t));
        A130336_dfs(0, 1, false, 0);
        if (A130336_best < B) break;
        if (B > ((A130336_u128)1 << 110)) break;
        B <<= 6;
    }
    A130336_u128 res = A130336_best;
    free(A130336_mod); free(A130336_mA); free(A130336_mB);
    free(A130336_need); free(A130336_full); free(A130336_cov);
    return res;
}

/* A130335(N) for N >= 2 */
static uint64_t A130336_f(A130336_u128 N)
{
    uint32_t n4 = (uint32_t)(N % 4);
    for (uint64_t k = 2; k < A130336_PLIM; k++) {
        bool forb = false;
        uint32_t k4 = (uint32_t)(k % 4);
        if (n4 == 0 && (k4 == 0 || k4 == 3)) forb = true;
        if (n4 == 3 && (k4 == 0 || k4 == 1)) forb = true;
        for (uint32_t p = 3; !forb && p <= k + 1; p += 2) {
            if (A130336_comp[p]) continue;
            uint32_t km = (uint32_t)(k % p);
            uint32_t nm = (uint32_t)(N % p);
            if (nm == 0 && (km == 0 || km == p - 1)) forb = true;
            else if (nm == p - 1 && (km == 0 || km == 1)) forb = true;
        }
        if (!forb) return k;
    }
    return 0;
}

seq_t a(idx_t n)
{
    static uint64_t rec[256];
    static int cnt = 0;
    A130336_sieve();
    if (n == 0) return 0;
    if (cnt == 0) { rec[1] = 1; cnt = 1; }
    while ((idx_t)cnt < n && cnt < 255) {
        uint32_t v = (uint32_t)rec[cnt];
        A130336_u128 N = A130336_search(v);
        rec[cnt + 1] = A130336_f(N);
        cnt++;
    }
    return (seq_t)rec[n];
}
