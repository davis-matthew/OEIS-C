/*
 * A392345  Distinct terms of A007732 in the order in which they appear.
 * https://oeis.org/A392345
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct value in order of first appearance in
 *            A007732(k), k=1,2,3,... (A007732(k) = multiplicative order of 10
 *            mod k with 2,5 removed); computed by sieve with doubling limit
 * Range:     u8 n <= 52, u16 n <= 9116, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *S392345_res = 0;
static uint64_t S392345_cnt = 0;

static uint64_t S392345_pw(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

static void S392345_build(uint64_t L) {
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *ordv = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    unsigned char *seen = (unsigned char *)calloc(L + 2, 1);
    uint64_t i, j;
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    free(S392345_res);
    S392345_res = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    S392345_cnt = 0;
    ordv[1] = 1;
    for (uint64_t k = 1; k <= L; k++) {
        uint64_t kk = k;
        while (kk % 2 == 0) kk /= 2;
        while (kk % 5 == 0) kk /= 5;
        if (kk > 1 && ordv[kk] == 0) {
            /* kk == k here since kk < k would already be computed */
            uint64_t t = kk, phi = kk;
            while (t > 1) {
                uint64_t p = spf[t];
                while (t % p == 0) t /= p;
                phi = phi / p * (p - 1);
            }
            uint64_t m = phi;
            uint64_t u = phi;
            while (u > 1) {
                uint64_t q = spf[u];
                while (u % q == 0) u /= q;
                while (m % q == 0 && S392345_pw(10, m / q, kk) == 1) m /= q;
            }
            ordv[kk] = (uint32_t)m;
        }
        uint64_t v = ordv[kk];
        if (!seen[v]) {
            seen[v] = 1;
            S392345_res[S392345_cnt++] = v;
        }
    }
    free(spf);
    free(ordv);
    free(seen);
}

seq_t a(idx_t n) {
    static uint64_t L = 0;
    if (L == 0) L = 1 << 14;
    if (S392345_cnt == 0) S392345_build(L);
    while ((uint64_t)n > S392345_cnt) {
        L *= 2;
        S392345_build(L);
    }
    return (seq_t)S392345_res[n - 1];
}
