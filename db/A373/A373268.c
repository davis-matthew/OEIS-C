/*
 * A373268  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A003415(i) = A003415(j), A085731(i) = A085731(j) and A373145(i)
 *          = A373145(j), for all i, j >= 1.
 * https://oeis.org/A373268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the triple
 *            [A003415(n), A085731(n), A373145(n)], computed by a sieve with
 *            hashing
 * Range:     u8 n <= 360, u16 n <= 100000, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *t_res = NULL;
static idx_t t_N = 0;

static uint64_t t_gcd64(uint64_t x, uint64_t y) {
    while (y != 0) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static uint64_t t_mulmod(uint64_t x, uint64_t y, uint64_t m) {
    return (uint64_t)(((unsigned __int128)x * y) % m);
}

static void t_build(idx_t N) {
    size_t NN = (size_t)N;
    uint32_t *spf = (uint32_t *)malloc(sizeof(uint32_t) * (NN + 2));
    uint32_t *primes = (uint32_t *)malloc(sizeof(uint32_t) * (NN + 2));
    size_t np = 0;
    uint64_t *K0 = (uint64_t *)malloc(sizeof(uint64_t) * (NN + 2));
    uint64_t *K1 = (uint64_t *)malloc(sizeof(uint64_t) * (NN + 2));
    uint64_t *K2 = (uint64_t *)malloc(sizeof(uint64_t) * (NN + 2));
    size_t HS = 2 * NN + 1;
    int *head = (int *)malloc(sizeof(int) * HS);
    int *nxt = (int *)malloc(sizeof(int) * (NN + 2));
    uint32_t *res = (uint32_t *)malloc(sizeof(uint32_t) * (NN + 2));
    size_t i, j;
    for (i = 0; i <= NN + 1; i++) spf[i] = 0;
    for (i = 2; i <= NN; i++) {
        if (spf[i] == 0) {
            primes[np++] = (uint32_t)i;
            for (j = i; j <= NN; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (i = 0; i < HS; i++) head[i] = -1;
    int cnt = 0;
    res[0] = 0;
    for (i = 1; i <= NN; i++) {
        uint32_t fp[64];
        int fe[64];
        int fc = 0;
        size_t m = i;
        while (m > 1) {
            uint32_t p = spf[m];
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            fp[fc] = p; fe[fc] = e; fc++;
        }
        uint64_t D = 0;
        for (int k = 0; k < fc; k++)
            D += (uint64_t)(i / fp[k]) * (uint64_t)fe[k];
        uint64_t g1 = t_gcd64((uint64_t)i, D);
        uint64_t g2;
        if (D == 0) {
            g2 = 0;
        } else if (D == 1) {
            g2 = 1;
        } else {
            uint64_t S = 0, prod = 1 % D;
            size_t pi = 0;
            for (int k = 0; k < fc; k++) {
                uint32_t p = fp[k];
                while (primes[pi] < p) {
                    prod = t_mulmod(prod, primes[pi] % D, D);
                    pi++;
                }
                S = (S + t_mulmod((uint64_t)fe[k] % D, prod, D)) % D;
            }
            g2 = t_gcd64(D, S);
        }
        uint64_t h = D * 0x9E3779B97F4A7C15ULL;
        h ^= (h >> 29);
        h += g1 * 0xC2B2AE3D27D4EB4FULL;
        h ^= (h >> 31);
        h += g2 * 0x165667B19E3779F9ULL;
        h ^= (h >> 27);
        size_t b = (size_t)(h % HS);
        int found = -1;
        for (int k = head[b]; k >= 0; k = nxt[k]) {
            if (K0[k] == D && K1[k] == g1 && K2[k] == g2) { found = k; break; }
        }
        if (found < 0) {
            found = cnt++;
            K0[found] = D;
            K1[found] = g1;
            K2[found] = g2;
            nxt[found] = head[b];
            head[b] = found;
        }
        res[i] = (uint32_t)(found + 1);
    }
    free(spf);
    free(primes);
    free(K0);
    free(K1);
    free(K2);
    free(head);
    free(nxt);
    if (t_res) free(t_res);
    t_res = res;
    t_N = N;
}

seq_t a(idx_t n) {
    if (n < 1) return 1;
    if (n > t_N) {
        idx_t N = t_N * 2;
        if (N < 1024) N = 1024;
        if (N < n) N = n;
        t_build(N);
    }
    return (seq_t)t_res[n];
}
