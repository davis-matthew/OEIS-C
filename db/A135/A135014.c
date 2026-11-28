/*
 * A135014  Intersection of A002378 and A135013.
 * https://oeis.org/A135014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over even m = 2t, a(n) = n-th value of A135013(2t) = t^2
 *            + A135013(t) that is oblong (k*(k+1)); t = H*2^12 + l splits it
 *            as A135013(2t) = A_H + 2H*W(l) + U(l), and blocks of l are
 *            filtered by quadratic-residue sieves for k(k+1) mod small
 *            primes, then checked exactly
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define A135014_L 12
#define A135014_NL 4096
#define A135014_NW 64
#define A135014_NP 13
#define A135014_HLIM 878905ULL   /* t < 3.6e9 keeps all values below 2^64 */
#define A135014_CAP 128

static const unsigned A135014_P[A135014_NP] =
    {3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43};
static uint64_t *A135014_bits[A135014_NP];
static uint64_t A135014_W[A135014_NL], A135014_U[A135014_NL];
static int A135014_ready = 0;

static uint64_t A135014_found[A135014_CAP];
static size_t A135014_cnt = 0;
static uint64_t A135014_H = 0;   /* next block to process */
static uint64_t A135014_SH = 0;  /* S(H) = A135013(H), S(0) = 0 */

static unsigned A135014_ctz(uint64_t x) {
#if defined(__GNUC__) || defined(__clang__)
    return (unsigned)__builtin_ctzll(x);
#else
    unsigned c = 0;
    while (!(x & 1)) { x >>= 1; c++; }
    return c;
#endif
}

static uint64_t A135014_isqrt(uint64_t x) {
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

static void A135014_setup(void) {
    unsigned l, j;
    int i;
    for (l = 0; l < A135014_NL; l++) {
        uint64_t T = 0, S = 0;
        for (j = 0; j <= A135014_L; j++) {
            uint64_t c = (((uint64_t)l >> j) + 1) >> 1;
            S += c * c;
            if (j < A135014_L) T += ((uint64_t)1 << (A135014_L - 1 - j)) * c;
        }
        A135014_W[l] = ((uint64_t)l << A135014_L) + T;
        A135014_U[l] = (uint64_t)l * l + S;
    }
    for (i = 0; i < A135014_NP; i++) {
        unsigned p = A135014_P[i], a, b, k;
        unsigned char good[64];
        unsigned char *wl = (unsigned char *)malloc(A135014_NL);
        unsigned char *ul = (unsigned char *)malloc(A135014_NL);
        uint64_t *bs = (uint64_t *)calloc((size_t)p * p * A135014_NW, sizeof(uint64_t));
        for (k = 0; k < p; k++) good[k] = 0;
        for (k = 0; k < p; k++) good[(k * (k + 1)) % p] = 1;
        for (l = 0; l < A135014_NL; l++) {
            wl[l] = (unsigned char)(A135014_W[l] % p);
            ul[l] = (unsigned char)(A135014_U[l] % p);
        }
        for (b = 0; b < p; b++) {
            for (l = 0; l < A135014_NL; l++) {
                unsigned base = (b * wl[l] + ul[l]) % p;
                for (a = 0; a < p; a++) {
                    unsigned r = base + a;
                    if (r >= p) r -= p;
                    if (good[r])
                        bs[((size_t)a * p + b) * A135014_NW + (l >> 6)] |=
                            (uint64_t)1 << (l & 63);
                }
            }
        }
        A135014_bits[i] = bs;
        free(wl);
        free(ul);
    }
    A135014_ready = 1;
}

seq_t a(idx_t n) {
    if (!A135014_ready) A135014_setup();
    if (n < 1 || n > A135014_CAP) return 0;
    while (A135014_cnt < n && A135014_H < A135014_HLIM) {
        uint64_t H = A135014_H;
        /* A_H = H^2 * (4^(L+1)-1)/3 + S(H) */
        uint64_t C = (((uint64_t)1 << (2 * A135014_L + 2)) - 1) / 3;
        uint64_t A = H * H * C + A135014_SH;
        uint64_t B = 2 * H;
        const uint64_t *q[A135014_NP];
        int i;
        unsigned w;
        for (i = 0; i < A135014_NP; i++) {
            unsigned p = A135014_P[i];
            unsigned ap = (unsigned)(A % p), bp = (unsigned)(B % p);
            q[i] = A135014_bits[i] + ((size_t)ap * p + bp) * A135014_NW;
        }
        for (w = 0; w < A135014_NW; w++) {
            uint64_t x = q[0][w] & q[1][w] & q[2][w] & q[3][w] & q[4][w] &
                         q[5][w] & q[6][w] & q[7][w] & q[8][w] & q[9][w] &
                         q[10][w] & q[11][w] & q[12][w];
            if (H == 0 && w == 0) x &= ~(uint64_t)1; /* skip t = 0 */
            while (x) {
                unsigned l = w * 64 + A135014_ctz(x);
                uint64_t V = A + B * A135014_W[l] + A135014_U[l];
                uint64_t k = A135014_isqrt(V);
                if (k * (k + 1) == V && A135014_cnt < A135014_CAP)
                    A135014_found[A135014_cnt++] = V;
                x &= x - 1;
            }
        }
        {
            uint64_t h1 = H + 1;
            A135014_SH += h1 >> A135014_ctz(h1);
            A135014_H = h1;
        }
    }
    if (A135014_cnt < n) return 0;
    return (seq_t)A135014_found[n - 1];
}
