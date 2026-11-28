/*
 * A122499  Semiprimes in A006053.
 * https://oeis.org/A122499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) is the n-th semiprime among A006053(k), where
 *            A006053(k) = A006053(k-1) + 2*A006053(k-2) - A006053(k-3), with
 *            A006053(0) = A006053(1) = 0, A006053(2) = 1; semiprimality is
 *            tested by sieving residues mod primes < 2^24, then Miller-Rabin
 *            and Pollard-Brent rho
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 14, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   addmod, bit_length, gcd, is_prime_u64, mem, mulmod_seq,
 *            simple_sieve
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/simple_sieve.h"
#include "../utils/is_prime_u64.h"
#include "../utils/bit_length.h"
#include "../utils/mulmod_seq.h"
#include "../utils/addmod.h"
#include "../utils/gcd.h"

#define A122499_PLIM ((uint32_t)1 << 24)

static uint32_t *A122499_pr = NULL;
static size_t A122499_npr = 0;
static seq_t *A122499_found = NULL;
static size_t A122499_nfound = 0, A122499_capfound = 0;
static idx_t A122499_scanned = 0;
static int A122499_bigflag = -1;

static bool A122499_isbig(void) {
    if (A122499_bigflag < 0) {
        seq_t t = 1;
        int i;
        for (i = 0; i < 160; i++) t = t * 2;
        A122499_bigflag = (t != 0) ? 1 : 0;
    }
    return A122499_bigflag == 1;
}

static bool A122499_fits64(seq_t x) {
    return (x >> 16 >> 16 >> 16 >> 16) == 0;
}

/* mode: 1 = N fits in 64 bits, 2 = arbitrary precision, 0 = native wide */
static int A122499_mode(seq_t N) {
    if (A122499_fits64(N)) return 1;
    if (A122499_isbig()) return 2;
    return 0;
}

static seq_t A122499_mm(seq_t x, seq_t y, seq_t N, int mode) {
    if (mode == 1) {
        uint64_t m = (uint64_t)N;
        unsigned __int128 r = (unsigned __int128)(uint64_t)x * (uint64_t)y % m;
        return (seq_t)(uint64_t)r;
    }
    if (mode == 2) return x * y % N;
    return mulmod_seq(x, y, N);
}

static seq_t A122499_f(seq_t y, seq_t c, seq_t N, int mode) {
    if (mode == 2) return (y * y + c) % N;
    return addmod(A122499_mm(y, y, N, mode), c, N);
}

static bool A122499_isprime(seq_t N) {
    static const unsigned bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int mode, s = 0, i, j;
    seq_t d, nm1;
    if (A122499_fits64(N)) return is_prime_u64((uint64_t)N);
    mode = A122499_mode(N);
    for (i = 0; i < 12; i++)
        if (N % bases[i] == 0) return false;
    nm1 = N - 1;
    d = nm1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 12; i++) {
        seq_t x = 1, b = (seq_t)bases[i], e = d;
        while (e > 0) {
            if ((e & 1) != 0) x = A122499_mm(x, b, N, mode);
            b = A122499_mm(b, b, N, mode);
            e >>= 1;
        }
        if (x == 1 || x == nm1) continue;
        for (j = 1; j < s; j++) {
            x = A122499_mm(x, x, N, mode);
            if (x == nm1) break;
        }
        if (j >= s) return false;
    }
    return true;
}

static seq_t A122499_absdiff(seq_t x, seq_t y) {
    if (x > y) return x - y;
    return y - x;
}

/* Pollard-Brent rho with a bounded budget; returns a nontrivial factor or 0. */
static seq_t A122499_rho(seq_t N) {
    unsigned cc;
    int mode = A122499_mode(N);
    for (cc = 1; cc <= 3; cc++) {
        seq_t c = (seq_t)cc;
        seq_t y = (seq_t)2, x = (seq_t)2, ys = (seq_t)2, q = (seq_t)1, g = (seq_t)1;
        unsigned long r = 1, k, i, lim;
        while (g == 1 && r <= (1UL << 14)) {
            x = y;
            for (i = 0; i < r; i++) y = A122499_f(y, c, N, mode);
            k = 0;
            while (k < r && g == 1) {
                ys = y;
                lim = (r - k < 128) ? (r - k) : 128;
                for (i = 0; i < lim; i++) {
                    y = A122499_f(y, c, N, mode);
                    q = A122499_mm(q, A122499_absdiff(x, y), N, mode);
                }
                g = gcd(q, N);
                k += lim;
            }
            r <<= 1;
        }
        if (g == N) {
            unsigned long t = 0;
            do {
                ys = A122499_f(ys, c, N, mode);
                g = gcd(A122499_absdiff(x, ys), N);
            } while (g == 1 && ++t < r);
        }
        if (g != 1 && g != N) return g;
    }
    return (seq_t)0;
}

/* ps: all primes < 2^24 dividing N (ascending). */
static bool A122499_is_semi(seq_t N, const uint32_t *ps, size_t m) {
    seq_t c = N, d;
    int s = 0;
    size_t i;
    for (i = 0; i < m; i++) {
        idx_t p = (idx_t)ps[i];
        while (c != 0 && c % p == 0) {
            c /= p;
            s++;
            if (s > 2) return false;
        }
    }
    if (s == 2) return c == 1;
    if (s == 1) return c > 1 && A122499_isprime(c);
    if (c <= 1) return false;
    if (A122499_isprime(c)) return false;
    /* composite, all prime factors > 2^24 */
    if (bit_length(c) <= 72) return true;
    d = A122499_rho(c);
    if (d > 1 && d < c) return A122499_isprime(d) && A122499_isprime(c / d);
    return true;
}

static void A122499_scan(idx_t K) {
    idx_t lo = A122499_scanned < 2 ? 2 : A122499_scanned;
    idx_t i, k;
    size_t j, nh = 0, caph = 1024, span, h;
    seq_t *v;
    uint32_t *hk, *hp, *sp;
    size_t *start, *pos;

    if (!A122499_pr) simple_sieve(A122499_PLIM, &A122499_pr, &A122499_npr);

    v = mem_new(seq_t, K);
    if (K > 2) v[2] = 1;
    for (i = 3; i < K; i++) {
        v[i] = v[i - 1] + 2 * v[i - 2];
        v[i] -= v[i - 3];
    }

    hk = (uint32_t *)malloc(caph * sizeof(uint32_t));
    hp = (uint32_t *)malloc(caph * sizeof(uint32_t));
    for (j = 0; j < A122499_npr; j++) {
        uint32_t p = A122499_pr[j];
        uint32_t z = 0, y = 0, x = 1 % p, t;
        for (i = 2; i < K; i++) {
            if (x == 0 && i >= lo) {
                if (nh == caph) {
                    caph *= 2;
                    hk = (uint32_t *)realloc(hk, caph * sizeof(uint32_t));
                    hp = (uint32_t *)realloc(hp, caph * sizeof(uint32_t));
                }
                hk[nh] = (uint32_t)(i - lo);
                hp[nh] = p;
                nh++;
            }
            t = x + y; if (t >= p) t -= p;
            t += y;    if (t >= p) t -= p;
            t += p - z; if (t >= p) t -= p;
            z = y; y = x; x = t;
        }
    }

    span = (size_t)(K - lo);
    start = (size_t *)calloc(span + 1, sizeof(size_t));
    pos = (size_t *)malloc((span + 1) * sizeof(size_t));
    sp = (uint32_t *)malloc((nh ? nh : 1) * sizeof(uint32_t));
    for (h = 0; h < nh; h++) start[hk[h] + 1]++;
    for (h = 0; h < span; h++) start[h + 1] += start[h];
    for (h = 0; h <= span; h++) pos[h] = start[h];
    for (h = 0; h < nh; h++) sp[pos[hk[h]]++] = hp[h];

    for (k = lo; k < K; k++) {
        seq_t N = v[k];
        size_t off = (size_t)(k - lo);
        if (N > 1 && A122499_is_semi(N, sp + start[off], start[off + 1] - start[off])) {
            if (A122499_nfound == A122499_capfound) {
                size_t nc = A122499_capfound ? 2 * A122499_capfound : 64;
                if (A122499_found) A122499_found = mem_resize(seq_t, A122499_found, nc);
                else A122499_found = mem_new(seq_t, nc);
                A122499_capfound = nc;
            }
            A122499_found[A122499_nfound++] = N;
        }
    }

    free(hk); free(hp); free(sp); free(start); free(pos);
    mem_free(v);
    A122499_scanned = K;
}

seq_t a(idx_t n) {
    while ((idx_t)A122499_nfound < n) {
        idx_t K = A122499_scanned ? A122499_scanned * 2 : 128;
        A122499_scan(K);
    }
    return A122499_found[n - 1];
}
