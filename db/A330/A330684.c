/*
 * A330684  Square roots of the positions of records in A050377, number of
 *          ways to factor n into "Fermi-Dirac primes" (A050376).
 * https://oeis.org/A330684
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000196(A330687(n)): the n-th k at which h(k) =
 *            A050377(k^2) = Product F[2*e_i] (k = Product p_i^e_i, F[0]=1,
 *            F[e] = Sum_{j=0..floor(e/2)} F[j]) sets a new record. Search:
 *            Pareto frontier (k, h(k)) built prime by prime up to a bound L,
 *            with L enlarged until at least n records are found
 * Range:     u8 n <= 13, u16 n <= 41, u32 n <= 99, u64 n <= 285,
 *            u128 n <= 713, big any n
 * Validated: full, pass, 1004 terms through n = 1004 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t *A330684_P = NULL;
static size_t A330684_Pn = 0, A330684_Pcap = 0;

static void A330684_ensure_primes(size_t cnt)
{
    while (A330684_Pn < cnt) {
        uint64_t c = A330684_Pn ? A330684_P[A330684_Pn - 1] + 1 : 2;
        for (;; ++c) {
            bool ok = c >= 2;
            for (uint64_t d = 2; ok && d * d <= c; ++d)
                if (c % d == 0) ok = false;
            if (ok) break;
        }
        if (A330684_Pn == A330684_Pcap) {
            size_t nc = A330684_Pcap ? A330684_Pcap * 2 : 64;
            uint64_t *np = (uint64_t *)mem_new(uint64_t, nc);
            for (size_t i = 0; i < A330684_Pn; ++i) np[i] = A330684_P[i];
            if (A330684_P) mem_free(A330684_P);
            A330684_P = np;
            A330684_Pcap = nc;
        }
        A330684_P[A330684_Pn++] = c;
    }
}

static seq_t *A330684_rec = NULL;
static size_t A330684_rn = 0;
static seq_t A330684_L = 0;
static bool A330684_fail = false;

static size_t A330684_bits(seq_t x)
{
    size_t b = 0;
    while (x > 0) { x >>= 1; ++b; }
    return b;
}

static void A330684_compute(seq_t L)
{
    size_t bl = A330684_bits(L);
    size_t NF = 2 * bl + 4;
    seq_t *F = mem_new(seq_t, NF);
    seq_t *S = mem_new(seq_t, NF);
    F[0] = 1; S[0] = 1;
    for (size_t e = 1; e < NF; ++e) {
        F[e] = S[e / 2];
        S[e] = S[e - 1] + F[e];
    }
    mem_free(S);

    size_t cap = 16, cn = 1;
    seq_t *ck = mem_new(seq_t, cap), *ch = mem_new(seq_t, cap);
    ck[0] = 1; ch[0] = 1;

    seq_t prim = 1;
    for (size_t i = 0;; ++i) {
        A330684_ensure_primes(i + 1);
        seq_t p = (seq_t)A330684_P[i];
        if (prim > L / p) break;
        prim *= p;

        size_t sn = cn;
        seq_t *sk = mem_new(seq_t, sn), *sh = mem_new(seq_t, sn);
        for (size_t j = 0; j < sn; ++j) { sk[j] = ck[j]; sh[j] = ch[j]; }

        seq_t pe = 1;
        for (size_t e = 1;; ++e) {
            if (pe > L / p) break;
            pe *= p;
            seq_t fv = F[2 * e];
            seq_t lim = L / pe;
            size_t bn = 0;
            while (bn < sn && sk[bn] <= lim) ++bn;
            if (bn == 0) break;
            size_t ncap = cn + bn;
            seq_t *nk = mem_new(seq_t, ncap), *nh = mem_new(seq_t, ncap);
            size_t x = 0, y = 0, m = 0;
            seq_t best = 0;
            while (x < cn || y < bn) {
                seq_t kk, hh;
                if (y >= bn) { kk = ck[x]; hh = ch[x]; ++x; }
                else {
                    seq_t bk = sk[y] * pe;
                    if (x < cn && ck[x] < bk) { kk = ck[x]; hh = ch[x]; ++x; }
                    else { kk = bk; hh = sh[y] * fv; ++y; }
                }
                if (hh > best) {
                    best = hh;
                    nk[m] = kk; nh[m] = hh; ++m;
                }
            }
            mem_free(ck); mem_free(ch);
            ck = nk; ch = nh; cn = m;
        }
        mem_free(sk); mem_free(sh);
    }
    mem_free(F);

    if (A330684_rec) mem_free(A330684_rec);
    A330684_rec = mem_new(seq_t, cn + 1);
    for (size_t j = 0; j < cn; ++j) A330684_rec[j] = ck[j];
    A330684_rn = cn;
    mem_free(ck); mem_free(ch);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (!A330684_fail && (idx_t)A330684_rn < n) {
        seq_t L;
        if (A330684_L == 0) {
            L = 200;
        } else {
            seq_t mx = (seq_t)0 - 1;
            if (A330684_L == mx) { A330684_fail = true; break; }
            L = A330684_L;
            size_t s = A330684_bits(L) / 2 + 8;
            for (size_t t = 0; t < s; ++t) {
                seq_t d = (seq_t)(L << 1);
                if ((seq_t)(d >> 1) != L) { L = mx; break; }
                L = d;
            }
        }
        A330684_L = L;
        A330684_compute(L);
    }
    if ((idx_t)A330684_rn < n) return 0;
    return A330684_rec[(size_t)(n - 1)];
}
