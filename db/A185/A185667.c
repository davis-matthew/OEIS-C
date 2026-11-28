/*
 * A185667  Primes in A000081.
 * https://oeis.org/A185667
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000081(A051420(n)): search m = 1, 2, 3, ... for the n-th
 *            m where A000081(m) is prime (Euler-transform recurrence for
 *            A000081, then trial division plus Miller-Rabin for primality)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: full, pass, 6 terms through n = 6 (2026-11-26)
 * Helpers:   gcd_u64, is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"
#include "../utils/is_prime_seq.h"

#define A81_MAX 32768

static seq_t A81_T[A81_MAX + 2];
static seq_t A81_P[A81_MAX + 2];
static seq_t A81_M[A81_MAX + 2];
static idx_t A81_cap = 0;

static void a81_build(idx_t N)
{
    idx_t L = N;
    seq_t *P = A81_P;
    seq_t *M = A81_M;
    seq_t *T = A81_T;
    idx_t i, k, m, j;

    for (i = 0; i <= L; i++) { P[i] = 0; M[i] = 0; }
    for (i = 0; i <= N + 1; i++) T[i] = 0;
    P[0] = 1;
    T[0] = 0;
    T[1] = 1;

    for (k = 1; k < N; k++) {
        seq_t c = T[k];
        idx_t J = (L - 1) / k;
        M[0] = 1;
        for (j = 1; j <= J; j++) {
            unsigned long long r = (unsigned long long)(M[j - 1] % (seq_t)j);
            unsigned long long g = gcd_u64(r, (unsigned long long)j);
            seq_t x = M[j - 1] / (seq_t)g;
            seq_t y = (c + (seq_t)(j - 1)) / (seq_t)((unsigned long long)j / g);
            M[j] = x * y;
        }
        for (m = L - 1; m >= k; m--) {
            seq_t sum = P[m];
            idx_t r = m - k;
            for (j = 1;; j++) {
                sum += M[j] * P[r];
                if (r < k) break;
                r -= k;
            }
            P[m] = sum;
        }
        T[k + 1] = P[k];
    }
}

static seq_t A000081_a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A81_MAX) n = A81_MAX;
    if (n > A81_cap) {
        idx_t nc = A81_cap + A81_cap / 2;
        if (nc < n) nc = n;
        if (nc < 16) nc = 16;
        if (nc > A81_MAX) nc = A81_MAX;
        a81_build(nc);
        A81_cap = nc;
    }
    return A81_T[n];
}

/* 1 if seq_t is an arbitrary-precision type (2^200 does not wrap to 0) */
static int a185667_is_big(void)
{
    static int known = -1;
    if (known < 0) {
        seq_t t = 1;
        int i;
        for (i = 0; i < 200; i++) t = t * 2;
        known = (t != 0) ? 1 : 0;
    }
    return known;
}

/* base^d mod nn, with d's bits given most significant first */
static seq_t a185667_powmod(seq_t base, const unsigned char *bits, size_t nb, seq_t nn)
{
    seq_t r = 1;
    size_t i;
    base = base % nn;
    for (i = 0; i < nb; i++) {
        r = (r * r) % nn;
        if (bits[i]) r = (r * base) % nn;
    }
    return r;
}

/* SHARED_HELPER: Miller-Rabin probable-prime test for arbitrary-precision seq_t */
static bool a185667_mr_big(seq_t nn)
{
    static const unsigned small_p[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61,
        67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137,
        139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199
    };
    static const unsigned bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    size_t np = sizeof(small_p) / sizeof(small_p[0]);
    size_t i, nb, cap;
    seq_t d, t, nm1;
    unsigned s = 0, r;
    unsigned char *bits;
    bool result = true;

    if (nn < 2) return false;
    for (i = 0; i < np; i++) {
        if (nn == (seq_t)small_p[i]) return true;
        if (nn % (seq_t)small_p[i] == 0) return false;
    }
    nm1 = nn - 1;
    d = nm1;
    while ((d & 1) == 0) { d >>= 1; s++; }

    /* collect bits of d, LSB first, then reverse */
    cap = 64; nb = 0;
    bits = (unsigned char *)malloc(cap);
    if (!bits) return false;
    t = d;
    while (t != 0) {
        if (nb == cap) {
            unsigned char *nbuf;
            cap *= 2;
            nbuf = (unsigned char *)realloc(bits, cap);
            if (!nbuf) { free(bits); return false; }
            bits = nbuf;
        }
        bits[nb++] = (unsigned char)((t & 1) != 0);
        t >>= 1;
    }
    for (i = 0; i < nb / 2; i++) {
        unsigned char c = bits[i];
        bits[i] = bits[nb - 1 - i];
        bits[nb - 1 - i] = c;
    }

    for (i = 0; i < sizeof(bases) / sizeof(bases[0]) && result; i++) {
        seq_t x = a185667_powmod((seq_t)bases[i], bits, nb, nn);
        if (x == 1 || x == nm1) continue;
        for (r = 1; r < s; r++) {
            x = (x * x) % nn;
            if (x == nm1) break;
        }
        if (x != nm1) result = false;
    }
    free(bits);
    return result;
}

static bool a185667_isprime(seq_t x)
{
    if (a185667_is_big()) return a185667_mr_big(x);
    return is_prime_seq(x);
}

#define A185667_MAXT 256
static idx_t A185667_idx[A185667_MAXT];
static idx_t A185667_found = 0;
static idx_t A185667_next = 1;

seq_t a(idx_t n)
{
    if (n < 1 || n > A185667_MAXT) return (seq_t)0;
    while (A185667_found < n) {
        idx_t m = A185667_next;
        if (m > A81_MAX) return (seq_t)0;
        A185667_next++;
        if (m < 3) continue;
        if (a185667_isprime(A000081_a(m))) {
            A185667_idx[A185667_found++] = m;
        }
    }
    return A000081_a(A185667_idx[n - 1]);
}
