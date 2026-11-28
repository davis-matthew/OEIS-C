/*
 * A235041  Factorization-preserving bijection from nonnegative integers to
 *          GF(2)[X]-polynomials, version which fixes the elements that are
 *          irreducible in both semirings.
 * https://oeis.org/A235041
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = carryless (GF(2)[X]) product over the prime factorization
 *            of n of image(p), where image(p)=p if p is irreducible as a
 *            GF(2) polynomial, else image(q) = A091214(A235043(q)). a(0)=0,
 *            a(1)=1
 * Range:     u8 n <= 24, u16 n <= 624, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

static int A235041_deg(uint64_t x) {
    int d = -1;
    while (x) { d++; x >>= 1; }
    return d;
}

static uint64_t A235041_pmod(uint64_t a, uint64_t b) {
    int db = A235041_deg(b);
    int da = A235041_deg(a);
    while (da >= db && a) {
        a ^= b << (da - db);
        da = A235041_deg(a);
    }
    return a;
}

static uint64_t A235041_gcd(uint64_t a, uint64_t b) {
    while (b) {
        uint64_t r = A235041_pmod(a, b);
        a = b;
        b = r;
    }
    return a;
}

static uint64_t A235041_mulmod(uint64_t a, uint64_t b, uint64_t mod, int d) {
    uint64_t res = 0;
    while (b) {
        if (b & 1) res ^= a;
        b >>= 1;
        a <<= 1;
        if ((a >> d) & 1) a ^= mod;
    }
    return res;
}

/* irreducibility of a polynomial over GF(2) given as bits */
static bool A235041_irreducible(uint64_t f) {
    int d = A235041_deg(f);
    if (d <= 0) return false;
    if (d == 1) return true;
    uint64_t g = 2;
    for (int i = 1; i <= d / 2; ++i) {
        g = A235041_mulmod(g, g, f, d);
        if (A235041_gcd(f, g ^ 2) != 1) return false;
    }
    return true;
}

/* sorted list of primes whose polynomial is reducible */
static uint64_t *A235041_red = NULL;
static size_t A235041_red_cnt = 0, A235041_red_cap = 0;
static uint64_t A235041_red_scanned = 2;

/* list of composite integers whose polynomial is irreducible, in order */
static uint64_t *A235041_ci = NULL;
static size_t A235041_ci_cnt = 0, A235041_ci_cap = 0;
static uint64_t A235041_ci_next = 4;

static void A235041_push(uint64_t **arr, size_t *cnt, size_t *cap, uint64_t v) {
    if (*cnt == *cap) {
        size_t nc = *cap ? *cap * 2 : 64;
        uint64_t *t = (uint64_t *)realloc(*arr, nc * sizeof(uint64_t));
        if (!t) exit(EXIT_FAILURE);
        *arr = t;
        *cap = nc;
    }
    (*arr)[(*cnt)++] = v;
}

static uint64_t A235041_image(uint64_t p) {
    if (A235041_irreducible(p)) return p;
    while (A235041_red_scanned < p) {
        uint64_t q = ++A235041_red_scanned;
        if ((q & 1) == 0) continue;
        if (!is_prime_u64(q)) continue;
        if (!A235041_irreducible(q))
            A235041_push(&A235041_red, &A235041_red_cnt, &A235041_red_cap, q);
    }
    size_t lo = 0, hi = A235041_red_cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A235041_red[mid] <= p) lo = mid + 1; else hi = mid;
    }
    size_t k = lo; /* 1-based index */
    while (A235041_ci_cnt < k) {
        uint64_t c = A235041_ci_next++;
        if (is_prime_u64(c)) continue;
        if (A235041_irreducible(c))
            A235041_push(&A235041_ci, &A235041_ci_cnt, &A235041_ci_cap, c);
    }
    return A235041_ci[k - 1];
}

static seq_t A235041_clmul(seq_t x, seq_t y) {
    seq_t r = 0;
    while (y != 0) {
        if ((y & 1) != 0) r ^= x;
        x <<= 1;
        y >>= 1;
    }
    return r;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t res = 1;
    uint64_t m = (uint64_t)n;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            seq_t im = (seq_t)A235041_image(p);
            while (m % p == 0) {
                m /= p;
                res = A235041_clmul(res, im);
            }
        }
    }
    if (m > 1) res = A235041_clmul(res, (seq_t)A235041_image(m));
    return res;
}
