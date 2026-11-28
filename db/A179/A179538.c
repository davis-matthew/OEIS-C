/*
 * A179538  Numbers 2n+1 for which A003558(n), n>=1, are record values of
 *          A003558.
 * https://oeis.org/A179538
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve search: scan N = 2k+1 for k >= 1, compute A003558(k) =
 *            least m with 2^m == +-1 (mod N) from the multiplicative order of
 *            2 mod N (via factoring phi(N)), skipping N when phi(N)/2 <=
 *            current record (since A003558(k) <= phi(N)/2); a(n) = n-th N at
 *            which A003558 sets a new record
 * Range:     u8 n <= 35, u16 n <= 3680, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A179538_terms = 0;
static size_t A179538_cnt = 0, A179538_cap = 0;
static uint64_t A179538_next_k = 1;
static uint64_t A179538_rec = 0;
static uint32_t *A179538_spf = 0;
static uint64_t A179538_L = 0;

static void A179538_build(uint64_t L) {
    free(A179538_spf);
    A179538_spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= L; ++i) {
        if (A179538_spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (A179538_spf[j] == 0) A179538_spf[j] = (uint32_t)i;
        }
    }
    A179538_L = L;
}

static uint64_t A179538_pw(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = (r * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return r;
}

static uint64_t A179538_phi(uint64_t x) {
    uint64_t r = x;
    while (x > 1) {
        uint64_t p = A179538_spf[x];
        r = r / p * (p - 1);
        while (x % p == 0) x /= p;
    }
    return r;
}

static uint64_t A179538_m(uint64_t N, uint64_t phi) {
    uint64_t ord = phi;
    uint64_t x = phi;
    while (x > 1) {
        uint64_t q = A179538_spf[x];
        while (x % q == 0) x /= q;
        while (ord % q == 0 && A179538_pw(2, ord / q, N) == 1) ord /= q;
    }
    if (ord % 2 == 0 && A179538_pw(2, ord / 2, N) == N - 1) return ord / 2;
    return ord;
}

seq_t a(idx_t n) {
    while (A179538_cnt < (size_t)n) {
        uint64_t k = A179538_next_k++;
        uint64_t N = 2 * k + 1;
        if (N > A179538_L) {
            uint64_t L = A179538_L ? A179538_L * 2 : ((uint64_t)1 << 20);
            while (L < N) L *= 2;
            A179538_build(L);
        }
        uint64_t phi = A179538_phi(N);
        if (phi / 2 <= A179538_rec) continue;
        uint64_t m = A179538_m(N, phi);
        if (m > A179538_rec) {
            A179538_rec = m;
            if (A179538_cnt == A179538_cap) {
                A179538_cap = A179538_cap ? A179538_cap * 2 : 1024;
                A179538_terms = (uint64_t *)realloc(A179538_terms, A179538_cap * sizeof(uint64_t));
            }
            A179538_terms[A179538_cnt++] = N;
        }
    }
    return (seq_t)A179538_terms[(size_t)n - 1];
}
