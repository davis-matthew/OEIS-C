/*
 * A324812  Numbers k such that A156552(k) is a square.
 * https://oeis.org/A324812
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (ascending) such that A156552(k) is a square,
 *            where A156552(k) = Sum_{p_i^e || k} 2^(P_i)*(2^e-1) with P_i =
 *            (i-1) + (number of prime factors of k, with multiplicity,
 *            smaller than p_i). Computed by a sieve scan over k with a
 *            quadratic-residue filter
 * Range:     u8 n <= 34, u16 n <= 3399, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A324812_pw(uint64_t b, uint64_t e, uint64_t q) {
    uint64_t r = 1; b %= q;
    while (e) { if (e & 1) r = r * b % q; b = b * b % q; e >>= 1; }
    return r;
}

static bool A324812_issq(const uint32_t *idx, const uint32_t *ex, int cnt) {
    static const unsigned qs[] = {3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,
        101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,181,191,193,197,199,211,223,227,229,233};
    static unsigned char tab[256][256];
    static bool init = false;
    if (!init) {
        for (unsigned j = 0; j < sizeof(qs)/sizeof(qs[0]); j++) {
            unsigned q = qs[j];
            for (unsigned x = 0; x < q; x++) tab[j][(x * x) % q] = 1;
        }
        init = true;
    }
    uint32_t P[40];
    uint32_t cum = 0;
    bool small = true;
    for (int t = 0; t < cnt; t++) {
        P[t] = idx[t] - 1 + cum;
        cum += ex[t];
        if (P[t] + ex[t] >= 62) small = false;
    }
    if (small) {
        uint64_t m = 0;
        for (int t = 0; t < cnt; t++) m += ((uint64_t)1 << P[t]) * (((uint64_t)1 << ex[t]) - 1);
        uint64_t r = (uint64_t)__builtin_sqrt((double)m);
        while (r * r > m) r--;
        while ((r + 1) * (r + 1) <= m) r++;
        return r * r == m;
    }
    for (unsigned j = 0; j < sizeof(qs)/sizeof(qs[0]); j++) {
        uint64_t q = qs[j], m = 0;
        for (int t = 0; t < cnt; t++) {
            uint64_t term = A324812_pw(2, P[t], q) * ((A324812_pw(2, ex[t], q) + q - 1) % q) % q;
            m = (m + term) % q;
        }
        if (!tab[j][m]) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    static uint64_t *found = 0;
    static size_t nfound = 0;
    static uint64_t lim = 0;
    if (n >= 1 && n <= nfound) return (seq_t)found[n - 1];
    uint64_t L = lim ? lim : (1u << 16);
    for (;;) {
        if (found) { free(found); found = 0; }
        uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
        uint32_t *pid = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
        found = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
        nfound = 0;
        uint32_t pc = 0;
        for (uint64_t i = 2; i <= L; i++) {
            if (!spf[i]) {
                spf[i] = (uint32_t)i; pid[i] = ++pc;
                if (i * i <= L)
                    for (uint64_t j = i * i; j <= L; j += i) if (!spf[j]) spf[j] = (uint32_t)i;
            }
        }
        for (uint64_t k = 1; k <= L; k++) {
            uint32_t idx[40], ex[40];
            int cnt = 0;
            uint64_t x = k;
            while (x > 1) {
                uint32_t p = spf[x];
                uint32_t e = 0;
                while (x % p == 0) { x /= p; e++; }
                idx[cnt] = pid[p]; ex[cnt] = e; cnt++;
            }
            if (A324812_issq(idx, ex, cnt)) found[nfound++] = k;
        }
        free(spf); free(pid);
        lim = L;
        if (n >= 1 && n <= nfound) return (seq_t)found[n - 1];
        L *= 2;
    }
}
