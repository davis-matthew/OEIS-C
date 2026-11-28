/*
 * A371104  Starting from k=7, each subsequent term is the next larger k such
 *          that the ratio A276086(k)/A003415(k) is nearer to 1 than for the
 *          previous k in the sequence.
 * https://oeis.org/A371104
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   search over k >= 7, keeping each k where A276086(k)/A003415(k)
 *            is nearer to 1 than for the previous term, with nearness
 *            measured as max(A,B)/min(A,B) where A = A276086(k) and B =
 *            A003415(k). The k values are walked in primorial base, and whole
 *            blocks are skipped once A276086 is too large for any...
 * Range:     u8 n <= 4, u16 n <= 11, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A371104_ND 15
typedef unsigned __int128 a371104_u128;

static const uint64_t A371104_CAP = ((uint64_t)1) << 62;
static const unsigned A371104_PR[A371104_ND + 1] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

static uint64_t a371104_mul(uint64_t a, uint64_t b) {
    a371104_u128 r = (a371104_u128)a * b;
    if (r > A371104_CAP) return A371104_CAP;
    return (uint64_t)r;
}

static uint64_t a371104_pwt[A371104_ND][64];
static uint64_t a371104_prim[A371104_ND + 1];

static uint64_t *a371104_terms = NULL;
static size_t a371104_cnt = 0, a371104_cap = 0;

static bool a371104_init = false;
static uint64_t a371104_k;
static unsigned a371104_dig[A371104_ND + 1];
static uint64_t a371104_P[A371104_ND + 2];
/* best ratio = (bestnum + bestden) / bestden, i.e. max/min */
static uint64_t a371104_bestnum, a371104_bestden;

static uint32_t a371104_primes[7000];
static size_t a371104_np = 0;

static void a371104_gen_primes(void) {
    const unsigned lim = 65536;
    char *s = (char *)calloc(lim + 1, 1);
    if (!s) abort();
    for (unsigned i = 2; i <= lim; i++) {
        if (!s[i]) {
            a371104_primes[a371104_np++] = i;
            for (unsigned j = i * i; j <= lim && i < 256; j += i) s[j] = 1;
        }
    }
    free(s);
}

static uint64_t a371104_deriv(uint64_t n) {
    if (n < 2) return 0;
    uint64_t rem = n, res = 0;
    for (size_t i = 0; i < a371104_np; i++) {
        uint64_t p = a371104_primes[i];
        if (p * p > rem) break;
        if (rem % p == 0) {
            uint64_t e = 0;
            while (rem % p == 0) { rem /= p; e++; }
            res += (n / p) * e;
        }
    }
    if (rem > 1 && a371104_np > 0 &&
        (uint64_t)a371104_primes[a371104_np - 1] * a371104_primes[a371104_np - 1] < rem) {
        uint64_t p = a371104_primes[a371104_np - 1] + 2;
        for (; p * p <= rem; p += 2) {
            if (rem % p == 0) {
                uint64_t e = 0;
                while (rem % p == 0) { rem /= p; e++; }
                res += (n / p) * e;
            }
        }
    }
    if (rem > 1) res += n / rem;
    return res;
}

static void a371104_recompute(int top) {
    for (int j = top; j >= 0; j--)
        a371104_P[j] = a371104_mul(a371104_P[j + 1], a371104_pwt[j][a371104_dig[j]]);
}

static void a371104_inc(int j) {
    while (1) {
        a371104_dig[j]++;
        if (a371104_dig[j] < A371104_PR[j] || j == A371104_ND - 1) break;
        a371104_dig[j] = 0;
        j++;
    }
    a371104_recompute(j);
}

static void a371104_add_term(uint64_t k) {
    if (a371104_cnt == a371104_cap) {
        a371104_cap = a371104_cap ? a371104_cap * 2 : 32;
        a371104_terms = (uint64_t *)realloc(a371104_terms, a371104_cap * sizeof(uint64_t));
        if (!a371104_terms) abort();
    }
    a371104_terms[a371104_cnt++] = k;
}

static unsigned a371104_bitlen(uint64_t x) {
    unsigned b = 0;
    while (x) { b++; x >>= 1; }
    return b;
}

/* true if every k' <= kmax with A276086(k') >= A cannot beat the current best:
   A'/B' >= A/Bmax >= (bestnum+bestden)/bestden */
static bool a371104_skip(uint64_t A, uint64_t kmax) {
    a371104_u128 Bmax = (a371104_u128)kmax * a371104_bitlen(kmax) / 2 + 1;
    return (a371104_u128)A * a371104_bestden >=
           (a371104_u128)(a371104_bestnum + a371104_bestden) * Bmax;
}

static void a371104_setup(void) {
    a371104_init = true;
    a371104_gen_primes();
    for (int i = 0; i < A371104_ND; i++) {
        uint64_t r = 1;
        for (int d = 0; d < 64; d++) {
            a371104_pwt[i][d] = r;
            r = a371104_mul(r, A371104_PR[i]);
        }
    }
    a371104_prim[0] = 1;
    for (int i = 1; i <= A371104_ND; i++)
        a371104_prim[i] = a371104_prim[i - 1] * A371104_PR[i - 1];
    /* a(1) = 7: A276086(7) = 10, A003415(7) = 1 */
    a371104_bestnum = 9;
    a371104_bestden = 1;
    a371104_add_term(7);
    a371104_k = 8;
    uint64_t x = 8;
    for (int i = 0; i < A371104_ND; i++) {
        a371104_dig[i] = (unsigned)(x % A371104_PR[i]);
        x /= A371104_PR[i];
    }
    a371104_P[A371104_ND] = 1;
    a371104_recompute(A371104_ND - 1);
}

seq_t a(idx_t n) {
    if (!a371104_init) a371104_setup();
    while (a371104_cnt < (size_t)n) {
        uint64_t k = a371104_k;
        uint64_t A = a371104_P[0];
        int z = 0;
        while (z < A371104_ND - 1 && a371104_dig[z] == 0) z++;
        bool skipped = false;
        for (int j = z; j >= 1; j--) {
            if (a371104_skip(A, k + a371104_prim[j] - 1)) {
                a371104_k = k + a371104_prim[j];
                a371104_inc(j);
                skipped = true;
                break;
            }
        }
        if (skipped) continue;
        if (A < A371104_CAP && !a371104_skip(A, k)) {
            uint64_t B = a371104_deriv(k);
            if (B > 0) {
                uint64_t num = A > B ? A - B : B - A;
                uint64_t den = A > B ? B : A;
                if ((a371104_u128)num * a371104_bestden < (a371104_u128)a371104_bestnum * den) {
                    a371104_bestnum = num;
                    a371104_bestden = den;
                    a371104_add_term(k);
                }
            }
        }
        a371104_k = k + 1;
        a371104_inc(0);
    }
    return (seq_t)a371104_terms[(size_t)n - 1];
}
