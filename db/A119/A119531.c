/*
 * A119531  Primes in A000337.
 * https://oeis.org/A119531
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000337(A128001(n)) = (m-1)*2^m + 1, where m is the n-th
 *            index for which this value is prime. Search over m: trial
 *            division by small primes, then a deterministic Proth test, since
 *            N-1 = (m-1)*2^m
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: full, pass, 9 terms through n = 9 (2026-11-26)
 * Helpers:   bit_length_u64, is_prime_u64, jacobi, mulmod_seq, simple_sieve
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/jacobi.h"
#include "../utils/mulmod_seq.h"
#include "../utils/is_prime_u64.h"
#include "../utils/simple_sieve.h"
#include "../utils/bit_length_u64.h"

#define A119531_SIEVE_LIMIT 30000u

static int A119531_width = -1;   /* bit width of seq_t, or >= 300 if big */
static bool A119531_big = false;

static uint32_t *A119531_P = NULL;   /* sieve primes */
static size_t A119531_np = 0;
static uint32_t *A119531_pw = NULL;  /* 2^cur_m mod p */
static idx_t A119531_cur_m = 0;

static idx_t *A119531_ms = NULL;     /* found indices m */
static size_t A119531_found = 0, A119531_cap = 0;
static bool A119531_exhausted = false;

static void A119531_init(void) {
    seq_t x = 1;
    int w = 0;
    size_t i;
    while (x != 0 && w < 300) { x *= 2; w++; }
    A119531_width = w;
    A119531_big = (w >= 300);
    simple_sieve(A119531_SIEVE_LIMIT, &A119531_P, &A119531_np);
    A119531_pw = (uint32_t *)malloc((A119531_np ? A119531_np : 1) * sizeof(uint32_t));
    for (i = 0; i < A119531_np; i++) A119531_pw[i] = 1u % A119531_P[i];
    A119531_cur_m = 0;
}

static seq_t A119531_mul(seq_t x, seq_t y, seq_t N) {
    if (A119531_big) return x * y % N;
    return mulmod_seq(x, y, N);
}

/* (m-1)*2^m + 1 in seq_t; caller guarantees it fits */
static seq_t A119531_value(idx_t m) {
    seq_t v = (seq_t)(m - 1);
    idx_t i;
    for (i = 0; i < m; i++) v *= 2;
    return v + 1;
}

/* Proth test for N = (m-1)*2^m + 1, m > 40, N has no factor below the sieve limit */
static bool A119531_proth(idx_t m) {
    size_t i;
    uint32_t q = 0;
    for (i = 0; i < A119531_np; i++) {
        uint64_t p = A119531_P[i];
        uint64_t r;
        if (p == 2) continue;
        r = (((uint64_t)((m - 1) % p)) * A119531_pw[i] + 1) % p;
        if (jacobi(r, p) == -1) { q = (uint32_t)p; break; }
    }
    if (q == 0) return false; /* no non-residue found (e.g. N a square) */
    {
        seq_t N = A119531_value(m);
        seq_t base = (seq_t)q % N;
        seq_t res = 1;
        idx_t e = m - 1, j;
        while (e > 0) {
            if (e & 1) res = A119531_mul(res, base, N);
            e >>= 1;
            if (e) base = A119531_mul(base, base, N);
        }
        for (j = 0; j + 1 < m; j++) res = A119531_mul(res, res, N);
        return res == N - 1;
    }
}

static bool A119531_fits(idx_t m) {
    if (A119531_big) return true;
    if (m >= (idx_t)A119531_width) return false;
    return (idx_t)bit_length_u64((uint64_t)(m - 1)) + m <= (idx_t)A119531_width;
}

static void A119531_push(idx_t m) {
    if (A119531_found == A119531_cap) {
        A119531_cap = A119531_cap ? 2 * A119531_cap : 64;
        A119531_ms = (idx_t *)realloc(A119531_ms, A119531_cap * sizeof(idx_t));
    }
    A119531_ms[A119531_found++] = m;
}

seq_t a(idx_t n) {
    if (A119531_width < 0) A119531_init();
    if (n == 0) return 0;

    while (A119531_found < n && !A119531_exhausted) {
        idx_t m = A119531_cur_m + 1;
        size_t i;
        bool prime;
        /* advance 2^m mod p */
        for (i = 0; i < A119531_np; i++)
            A119531_pw[i] = (uint32_t)(((uint64_t)A119531_pw[i] * 2u) % A119531_P[i]);
        A119531_cur_m = m;
        if (m < 2) continue;
        if (!A119531_fits(m)) { A119531_exhausted = true; break; }

        if (m <= 40) {
            uint64_t N64 = ((uint64_t)(m - 1) << m) + 1;
            prime = is_prime_u64(N64);
        } else {
            bool comp = false;
            for (i = 0; i < A119531_np; i++) {
                uint64_t p = A119531_P[i];
                uint64_t r;
                if (p == 2) continue;
                r = (((uint64_t)((m - 1) % p)) * A119531_pw[i] + 1) % p;
                if (r == 0) { comp = true; break; }
            }
            prime = comp ? false : A119531_proth(m);
        }
        if (prime) A119531_push(m);
    }
    if (n <= A119531_found) return A119531_value(A119531_ms[n - 1]);
    return 0;
}
