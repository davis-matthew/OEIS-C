/*
 * A398373  Triangle read by rows: T(n, k) = binomial(n + k - 1, k) * n^(n -
 *          k).
 * https://oeis.org/A398373
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(r,c) = C(r+c-1, c) * r^(r-c) (T(0,0) = 1); the binomial is the product of its prime
 *            powers (Legendre), so the value is exact mod 2^w
 * Range:     u8 n <= 9, u16 n <= 27, u32 n <= 54, u64 n <= 135, u128 n <= 377,
 *            big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A398373_P = NULL;
static int A398373_np = 0;
static uint64_t A398373_lim = 0;

/* C(N,K) as the product of p^e, e from Legendre's formula: exact mod 2^w */
static seq_t A398373_C(uint64_t N, uint64_t K)
{
    if (K > N) return 0;
    if (N > A398373_lim) {
        uint64_t L = 2 * N + 64;
        free(A398373_P);
        A398373_P = (uint32_t *)malloc(sizeof(uint32_t) * (L + 1));
        unsigned char *s = (unsigned char *)calloc(L + 1, 1);
        A398373_np = 0;
        for (uint64_t i = 2; i <= L; i++) if (!s[i]) { A398373_P[A398373_np++] = (uint32_t)i; for (uint64_t j = i * i; j <= L; j += i) s[j] = 1; }
        free(s);
        A398373_lim = L;
    }
    seq_t res = 1;
    for (int i = 0; i < A398373_np && A398373_P[i] <= N; i++) {
        uint64_t p = A398373_P[i], e = 0;
        for (uint64_t q = p; q <= N; q *= p) { e += N / q - K / q - (N - K) / q; if (q > N / p) break; }
        for (uint64_t t = 0; t < e; t++) res *= (seq_t)p;
    }
    return res;
}

seq_t a(idx_t n)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= (uint64_t)n) r++;
    uint64_t c = (uint64_t)n - r * (r + 1) / 2;
    if (r == 0) return 1;
    seq_t v = A398373_C(r + c - 1, c);
    for (uint64_t i = c; i < r; i++) v *= (seq_t)r;
    return v;
}
