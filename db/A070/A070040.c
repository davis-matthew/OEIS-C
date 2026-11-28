/*
 * A070040  Where records occur in A092419.
 * https://oeis.org/A070040
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = k - isqrt(k), where k is the n-th record position (as a
 *            nonsquare k) of A092419 (least prime p with Kronecker (k|p) =
 *            -1). The code finds each next record k by a wheel-based search
 *            for the smallest nonsquare k with (k|q) != -1 for all primes q
 *            <= current record value
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 16, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   is_prime_u64, isqrt_u64, jacobi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/isqrt_u64.h"
#include "../utils/jacobi.h"

static uint32_t *A070040_wh = 0;
static size_t A070040_whn = 0;
static uint64_t A070040_whM = 0;
static unsigned A070040_whlev = 0;
static uint8_t *A070040_whx[3] = {0, 0, 0};
static const unsigned A070040_EXQ[3] = {29, 31, 37};
static uint8_t A070040_exa[3][80];

static void A070040_qr_table(unsigned q, uint8_t *t)
{
    unsigned i;
    for (i = 0; i < q; i++) t[i] = 0;
    for (i = 1; i < q; i++) t[(i * i) % q] = 1;
    t[0] = 1;
}

static void A070040_build_wheel(unsigned w)
{
    uint64_t M = 8;
    size_t cnt = 0, i;
    unsigned q, j, t;
    uint8_t tab[64];
    uint32_t *cur = (uint32_t *)malloc(8 * sizeof(uint32_t));
    for (j = 0; j < 8; j++)
        if (j != 3 && j != 5) cur[cnt++] = j;
    for (q = 3; q <= w; q += 2) {
        size_t c2 = 0, p = 0;
        uint32_t *nl;
        if (!is_prime_u64(q)) continue;
        A070040_qr_table(q, tab);
        for (i = 0; i < cnt; i++)
            for (t = 0; t < q; t++) {
                uint64_t x = (uint64_t)cur[i] + (uint64_t)t * M;
                if (tab[x % q]) c2++;
            }
        nl = (uint32_t *)malloc((c2 ? c2 : 1) * sizeof(uint32_t));
        for (i = 0; i < cnt; i++)
            for (t = 0; t < q; t++) {
                uint64_t x = (uint64_t)cur[i] + (uint64_t)t * M;
                if (tab[x % q]) nl[p++] = (uint32_t)x;
            }
        free(cur);
        cur = nl;
        cnt = c2;
        M *= q;
    }
    if (A070040_wh) free(A070040_wh);
    A070040_wh = cur;
    A070040_whn = cnt;
    A070040_whM = M;
    A070040_whlev = w;
    for (j = 0; j < 3; j++) {
        if (A070040_whx[j]) { free(A070040_whx[j]); A070040_whx[j] = 0; }
    }
    if (w == 23) {
        for (j = 0; j < 3; j++) {
            unsigned qq = A070040_EXQ[j];
            uint8_t tt[40];
            A070040_qr_table(qq, tt);
            for (t = 0; t < 2 * qq; t++) A070040_exa[j][t] = tt[t % qq];
            A070040_whx[j] = (uint8_t *)malloc(cnt);
            for (i = 0; i < cnt; i++) A070040_whx[j][i] = (uint8_t)(cur[i] % qq);
        }
    }
}

static uint64_t A070040_find_next(uint64_t kcur, uint64_t F)
{
    unsigned w = (F < 23) ? (unsigned)F : 23;
    unsigned nex = 0, j, q;
    uint32_t *xp;
    size_t nxp = 0, i, startq;
    uint64_t M, b, base, best;
    uint64_t bm[3];
    if (A070040_whlev != w) A070040_build_wheel(w);
    M = A070040_whM;
    if (w == 23) {
        for (j = 0; j < 3; j++)
            if (A070040_EXQ[j] <= F) nex = j + 1;
    }
    startq = nex ? A070040_EXQ[nex - 1] + 2 : w + 2;
    xp = (uint32_t *)malloc((F / 2 + 4) * sizeof(uint32_t));
    for (q = (unsigned)startq; q <= F; q += 2)
        if (is_prime_u64(q)) xp[nxp++] = q;
    for (b = kcur / M;; b++) {
        base = b * M;
        for (j = 0; j < nex; j++) bm[j] = base % A070040_EXQ[j];
        best = 0;
        for (i = 0; i < A070040_whn; i++) {
            uint64_t k = base + A070040_wh[i];
            int ok = 1;
            size_t t;
            if (k <= kcur) continue;
            for (j = 0; j < nex; j++)
                if (!A070040_exa[j][bm[j] + A070040_whx[j][i]]) { ok = 0; break; }
            if (!ok) continue;
            if (best && k >= best) continue;
            for (t = 0; t < nxp; t++) {
                if (jacobi(k, xp[t]) == -1) { ok = 0; break; }
            }
            if (!ok) continue;
            {
                uint64_t r = isqrt_u64(k);
                if (r * r == k) continue;
            }
            best = k;
        }
        if (best) { free(xp); return best; }
    }
}

static uint64_t A070040_least_prime(uint64_t k)
{
    uint64_t p;
    if ((k & 1ull) && ((k & 7ull) == 3 || (k & 7ull) == 5)) return 2;
    for (p = 3;; p += 2) {
        if (!is_prime_u64(p)) continue;
        if (k % p == 0) continue;
        if (jacobi(k, p) == -1) return p;
    }
}

static uint64_t A070040_rec[256];
static uint64_t A070040_recF[256];
static int A070040_cnt = 0;

seq_t a(idx_t n)
{
    if (A070040_cnt == 0) {
        A070040_rec[0] = 2;
        A070040_recF[0] = 3;
        A070040_cnt = 1;
    }
    while ((idx_t)A070040_cnt < n && A070040_cnt < 255) {
        uint64_t k = A070040_find_next(A070040_rec[A070040_cnt - 1], A070040_recF[A070040_cnt - 1]);
        A070040_rec[A070040_cnt] = k;
        A070040_recF[A070040_cnt] = A070040_least_prime(k);
        A070040_cnt++;
    }
    {
        uint64_t k = A070040_rec[n - 1];
        return (seq_t)(k - isqrt_u64(k));
    }
}
