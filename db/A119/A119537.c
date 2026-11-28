/*
 * A119537  Determinant of n X n matrices of first n^2 denumerants (A000115).
 * https://oeis.org/A119537
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = det[ A000115(i*n+j) ]_{i,j=0..n-1}, with A000115(k) =
 *            floor(((k+4)^2+10)/20). A000115(k) = ((k+4)^2 + c(k mod 10))/20
 *            lies in the 12-dimensional shift-invariant space spanned by {k,
 *            k^2, [k == r mod 10] : r = 0..9}, so the matrix rank is <= 12
 *            and a(n) = 0 for n >= 13. For n <= 12 the dete...
 * Range:     i8 n <= 6, i16 n <= 104, i32 n <= 104, i64 n <= 104,
 *            i128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   is_prime_u64, powmod_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/powmod_u64.h"
#include "../utils/is_prime_u64.h"

#define A119537_NP 6

static uint64_t A119537_primes[A119537_NP];
static int A119537_have_primes = 0;

static void A119537_init_primes(void)
{
    if (A119537_have_primes) return;
    uint64_t c = 2147483647ULL;
    int k = 0;
    while (k < A119537_NP) {
        if (is_prime_u64(c)) A119537_primes[k++] = c;
        c--;
    }
    A119537_have_primes = 1;
}

static uint64_t A119537_A000115_mod(uint64_t k, uint64_t p)
{
    uint64_t m = k + 4;
    return ((m * m + 10) / 20) % p;
}

static uint64_t A119537_det_mod(int N, uint64_t p)
{
    uint64_t A[12][12];
    int i, j, r, c;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            A[i][j] = A119537_A000115_mod((uint64_t)i * (uint64_t)N + (uint64_t)j, p);
    uint64_t det = 1;
    for (c = 0; c < N; c++) {
        int piv = -1;
        for (r = c; r < N; r++)
            if (A[r][c] != 0) { piv = r; break; }
        if (piv < 0) return 0;
        if (piv != c) {
            for (j = 0; j < N; j++) {
                uint64_t t = A[c][j]; A[c][j] = A[piv][j]; A[piv][j] = t;
            }
            det = (p - det) % p;
        }
        det = det * A[c][c] % p;
        uint64_t inv = powmod_u64(A[c][c], p - 2, p);
        for (r = c + 1; r < N; r++) {
            if (A[r][c] == 0) continue;
            uint64_t f = A[r][c] * inv % p;
            uint64_t nf = (p - f) % p;
            for (j = c; j < N; j++)
                A[r][j] = (A[r][j] + nf * A[c][j]) % p;
        }
    }
    return det;
}

seq_t a(idx_t n)
{
    if (n >= 13) return 0;
    int N = (int)n;
    A119537_init_primes();

    long long dig[A119537_NP];
    int i, j;
    for (i = 0; i < A119537_NP; i++) {
        uint64_t p = A119537_primes[i];
        uint64_t r = A119537_det_mod(N, p);
        /* value of the prefix c_0 + p_0 c_1 + ... modulo p, and product of earlier primes */
        uint64_t v = 0, mult = 1 % p;
        for (j = 0; j < i; j++) {
            long long cj = dig[j];
            uint64_t cm = (cj >= 0) ? ((uint64_t)cj % p) : ((p - ((uint64_t)(-cj) % p)) % p);
            v = (v + cm * mult) % p;
            mult = mult * (A119537_primes[j] % p) % p;
        }
        uint64_t diff = (r + p - v) % p;
        uint64_t ci = diff * powmod_u64(mult, p - 2, p) % p;
        long long cb = (ci > p / 2) ? (long long)ci - (long long)p : (long long)ci;
        dig[i] = cb;
    }

    seq_t res = (seq_t)dig[A119537_NP - 1];
    for (i = A119537_NP - 2; i >= 0; i--) {
        res = res * (seq_t)(long long)A119537_primes[i] + (seq_t)dig[i];
    }
    return res;
}
