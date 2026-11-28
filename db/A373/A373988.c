/*
 * A373988  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A373986(i) = A373986(j), for all i, j >= 1.
 * https://oeis.org/A373988
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A373986(n), where
 *            A373986(n) = S/gcd(S,P), S = Sum e*p#, P = Prod (p#)^e over p^e
 *            || n. Computed by a sieve over m = 1..L: each numerator is
 *            identified by its residues modulo three large primes (S mod M
 *            times q^-k for each removed prime power q^k), a...
 * Range:     u8 n <= 427, u16 n <= 83720, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>

#define NMOD 3
static const uint64_t MODS[NMOD] = {
    2305843009213693951ULL, /* 2^61 - 1 */
    4294967291ULL,          /* 2^32 - 5 */
    2147483647ULL           /* 2^31 - 1 */
};

static uint32_t *g_lab = NULL;
static size_t g_lim = 0;

static uint64_t A373988_mm(uint64_t x, uint64_t y, uint64_t m)
{
    return (uint64_t)((unsigned __int128)x * y % m);
}

static uint64_t A373988_pw(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A373988_mm(r, b, m);
        b = A373988_mm(b, b, m);
        e >>= 1;
    }
    return r;
}

static void A373988_build(size_t L)
{
    size_t i, j, m;
    int t;
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    for (i = 2; i <= L; ++i)
        if (spf[i] == 0)
            for (j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;

    size_t K = 0;
    for (i = 2; i <= L; ++i) if (spf[i] == i) ++K;
    uint32_t *pr = (uint32_t *)malloc((K + 1) * sizeof(uint32_t));
    uint32_t *pid = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    K = 0;
    for (i = 2; i <= L; ++i)
        if (spf[i] == i) { pid[i] = (uint32_t)K; pr[K++] = (uint32_t)i; }

    /* primorials and prime inverses modulo the fingerprint moduli */
    uint64_t *pmod = (uint64_t *)malloc((NMOD * K + 1) * sizeof(uint64_t));
    uint64_t *invq = (uint64_t *)malloc((NMOD * K + 1) * sizeof(uint64_t));
    for (t = 0; t < NMOD; ++t) {
        uint64_t M = MODS[t], r = 1;
        for (i = 0; i < K; ++i) {
            r = A373988_mm(r, pr[i], M);
            pmod[t * K + i] = r;
            invq[t * K + i] = A373988_pw(pr[i], M - 2, M);
        }
    }

    /* pm[T(j)+i] = (p_i)# mod p_j for i < j */
    size_t tot = (K >= 2) ? K * (K - 1) / 2 : 0;
    uint32_t *pm = (uint32_t *)malloc((tot + 1) * sizeof(uint32_t));
    for (j = 0; j < K; ++j) {
        size_t base = (j == 0) ? 0 : j * (j - 1) / 2;
        uint64_t r = 1;
        for (i = 0; i < j; ++i) {
            r = r * pr[i] % pr[j];
            pm[base + i] = (uint32_t)r;
        }
    }

    /* small primes q (q^2 <= L): primorials mod Qmax = largest q^T <= L */
    size_t ns = 0;
    while (ns < K && (uint64_t)pr[ns] * pr[ns] <= L) ++ns;
    uint64_t *Qm = (uint64_t *)malloc((ns + 1) * sizeof(uint64_t));
    uint64_t *stab = (uint64_t *)malloc((ns * K + 1) * sizeof(uint64_t));
    for (j = 0; j < ns; ++j) {
        uint64_t Q = pr[j];
        while (Q * pr[j] <= L) Q *= pr[j];
        Qm[j] = Q;
        uint64_t r = 1 % Q;
        for (i = 0; i < K; ++i) {
            r = r * pr[i] % Q;
            stab[j * K + i] = r;
        }
    }

    size_t H = 16;
    while (H < 2 * L + 2) H <<= 1;
    uint32_t *ht = (uint32_t *)calloc(H, sizeof(uint32_t));
    uint64_t *fpa = (uint64_t *)malloc((NMOD * (L + 2)) * sizeof(uint64_t));
    uint32_t *lab = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t cnt = 0;

    for (m = 1; m <= L; ++m) {
        size_t ix[32];
        uint32_t ex[32];
        size_t nf = 0, f;
        size_t tt = m;
        while (tt > 1) {
            uint32_t p = spf[tt];
            uint32_t e = 0;
            while (tt % p == 0) { tt /= p; ++e; }
            ix[nf] = pid[p];
            ex[nf] = e;
            ++nf;
        }
        uint64_t fp[NMOD] = {0, 0, 0};
        if (nf > 0) {
            for (t = 0; t < NMOD; ++t) {
                uint64_t M = MODS[t], s = 0;
                for (f = 0; f < nf; ++f)
                    s = (s + A373988_mm(ex[f], pmod[t * K + ix[f]], M)) % M;
                fp[t] = s;
            }
            size_t maxi = ix[nf - 1];
            for (j = 0; j <= maxi; ++j) {
                uint32_t q = pr[j];
                size_t base = (j == 0) ? 0 : j * (j - 1) / 2;
                uint64_t s = 0;
                uint32_t vp = 0;
                for (f = 0; f < nf; ++f) {
                    if (ix[f] < j)
                        s = (s + (uint64_t)ex[f] * pm[base + ix[f]]) % q;
                    else
                        vp += ex[f];
                }
                if (s != 0 || vp == 0) continue;
                uint32_t k;
                if (vp == 1 || j >= ns) {
                    k = 1;
                } else {
                    uint64_t Q = Qm[j], s2 = 0, qv = 1, r;
                    uint32_t u;
                    for (f = 0; f < nf; ++f)
                        s2 = (s2 + (uint64_t)ex[f] * stab[j * K + ix[f]]) % Q;
                    for (u = 0; u < vp && qv * q <= Q; ++u) qv *= q;
                    r = s2 % qv;
                    if (r == 0) k = u;
                    else { k = 0; while (r % q == 0) { r /= q; ++k; } }
                    if (k > vp) k = vp;
                }
                for (t = 0; t < NMOD; ++t) {
                    uint64_t iv = A373988_pw(invq[t * K + j], k, MODS[t]);
                    fp[t] = A373988_mm(fp[t], iv, MODS[t]);
                }
            }
        }

        uint64_t h = fp[0] * 0x9E3779B97F4A7C15ULL ^ (fp[1] * 0xC2B2AE3D27D4EB4FULL) ^ (fp[2] + 0x165667B19E3779F9ULL);
        h ^= h >> 31;
        h *= 0xBF58476D1CE4E5B9ULL;
        h ^= h >> 29;
        size_t slot = (size_t)(h & (H - 1));
        bool found = false;
        while (ht[slot] != 0) {
            uint32_t lb = ht[slot];
            const uint64_t *g = fpa + NMOD * (size_t)lb;
            if (g[0] == fp[0] && g[1] == fp[1] && g[2] == fp[2]) {
                lab[m] = lb;
                found = true;
                break;
            }
            slot = (slot + 1) & (H - 1);
        }
        if (!found) {
            ++cnt;
            for (t = 0; t < NMOD; ++t) fpa[NMOD * (size_t)cnt + t] = fp[t];
            ht[slot] = cnt;
            lab[m] = cnt;
        }
    }

    free(spf); free(pr); free(pid); free(pmod); free(invq); free(pm);
    free(Qm); free(stab); free(ht); free(fpa);

    free(g_lab);
    g_lab = lab;
    g_lim = L;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N > g_lim) {
        size_t L = 2 * g_lim;
        if (L < N) L = N;
        if (L < 64) L = 64;
        A373988_build(L);
    }
    return (seq_t)g_lab[N];
}
