/*
 * A045842  Expansion of Product_{k>=0} 1/(1 - x^(k+1))^A001156(k).
 * https://oeis.org/A045842
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. Product_{k>=1} 1/(1 - x^k)^b(k), b(k) = A001156(k-1). *
 *            Euler transform: a(0) = 1, n*a(n) = Sum_{k=1..n} c(k)*a(n-k), *
 *            c(k) = Sum_{d|k} d*A001156(d-1). The recurrence is evaluated
 *            modulo * several 56-bit primes and the result is rebuilt by
 *            Garner's mixed-radix * CRT (stopping once two conse...
 * Range:     u8 n <= 13, u16 n <= 31, u32 n <= 74, u64 n <= 185,
 *            u128 n <= 464, big n <= 5015
 * Validated: full, timeout, 5016 terms through n = 5015 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

typedef unsigned __int128 A045842_u128;

static uint64_t A045842_mulmod(uint64_t a, uint64_t b, uint64_t p) {
    return (uint64_t)(((A045842_u128)a * b) % p);
}

static uint64_t A045842_powmod(uint64_t b, uint64_t e, uint64_t p) {
    uint64_t r = 1 % p;
    b %= p;
    while (e) {
        if (e & 1) r = A045842_mulmod(r, b, p);
        b = A045842_mulmod(b, b, p);
        e >>= 1;
    }
    return r;
}

/* a(n) mod p, p prime > n, p < 2^57 */
static uint64_t A045842_mod(size_t N, uint64_t p, uint64_t *b, uint64_t *c,
                            uint64_t *r, uint64_t *inv) {
    size_t i, k, d, m;
    /* b[j] = A001156(j) mod p, j = 0..N-1 */
    for (i = 0; i < N; i++) b[i] = 0;
    b[0] = 1;
    for (m = 1; m * m < N; m++) {
        size_t sq = m * m;
        for (i = sq; i < N; i++) {
            uint64_t v = b[i] + b[i - sq];
            if (v >= p) v -= p;
            b[i] = v;
        }
    }
    for (k = 0; k <= N; k++) c[k] = 0;
    for (d = 1; d <= N; d++) {
        uint64_t v = A045842_mulmod((uint64_t)d % p, b[d - 1], p);
        if (v == 0) continue;
        for (k = d; k <= N; k += d) {
            uint64_t w = c[k] + v;
            if (w >= p) w -= p;
            c[k] = w;
        }
    }
    inv[1] = 1;
    for (i = 2; i <= N; i++) {
        uint64_t q = p / i;
        uint64_t t = A045842_mulmod(q, inv[p % i], p);
        inv[i] = t ? p - t : 0;
    }
    r[0] = 1;
    for (m = 1; m <= N; m++) {
        A045842_u128 s = 0;
        size_t k0;
        for (k0 = 1; k0 <= m; k0 += 4096) {
            size_t k1 = k0 + 4095;
            if (k1 > m) k1 = m;
            for (k = k0; k <= k1; k++) s += (A045842_u128)c[k] * r[m - k];
            s %= p;
        }
        r[m] = A045842_mulmod((uint64_t)s, inv[m], p);
    }
    return r[N];
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    uint64_t *b = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *c = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *r = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *inv = (uint64_t *)malloc((N + 2) * sizeof(uint64_t));

    size_t cap = 64, cnt = 0;
    uint64_t *pr = (uint64_t *)malloc(cap * sizeof(uint64_t));
    uint64_t *dg = (uint64_t *)malloc(cap * sizeof(uint64_t));

    uint64_t p = ((uint64_t)1 << 56) - 1;
    for (;;) {
        do { p += 2; } while (!is_prime_u64(p));
        uint64_t res = A045842_mod(N, p, b, c, r, inv);

        /* Garner: digit = (res - partial) / (p0*...*p_{i-1}) mod p */
        uint64_t val = 0, prod = 1;
        for (size_t j = 0; j < cnt; j++) {
            val = (val + A045842_mulmod(dg[j] % p, prod, p)) % p;
            prod = A045842_mulmod(prod, pr[j] % p, p);
        }
        uint64_t diff = (res + p - val) % p;
        uint64_t digit = A045842_mulmod(diff, A045842_powmod(prod, p - 2, p), p);

        if (cnt == cap) {
            cap *= 2;
            pr = (uint64_t *)realloc(pr, cap * sizeof(uint64_t));
            dg = (uint64_t *)realloc(dg, cap * sizeof(uint64_t));
        }
        pr[cnt] = p;
        dg[cnt] = digit;
        cnt++;
        if (cnt >= 2 && dg[cnt - 1] == 0 && dg[cnt - 2] == 0) break;
    }

    /* digits 0..cnt-3 are significant; Horner keeps intermediates <= a(n) */
    seq_t v = 0;
    for (long long j = (long long)cnt - 3; j >= 0; j--) {
        v = v * (idx_t)pr[j] + (idx_t)dg[j];
    }

    free(b); free(c); free(r); free(inv); free(pr); free(dg);
    return v;
}
