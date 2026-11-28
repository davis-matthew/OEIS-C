/*
 * A370366  Number A(n,k) of partitions of [k*n] into n sets of size k having
 *          no set of consecutive numbers whose maximum (if k>0) is a multiple
 *          of k; square array A(n,k), n>=0, k>=0, read by antidiagonals.
 * https://oeis.org/A370366
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = Sum_{j=0..n} (-1)^j C(n,j) P(n-j,k), P(m,k) = (mk)!/((k!)^m m!) =
 *            Prod_{r=1..m} C(rk-1, k-1); binomials are formed from their prime factorizations
 *            (Legendre), so every step is a product or a sum (exact mod 2^w)
 * Range:     u8 n <= 30, u16 n <= 38, u32 n <= 58, u64 n <= 82, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 1540 terms through n = 1539 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A370366_P = NULL;
static int A370366_np = 0;
static uint64_t A370366_lim = 0;

static seq_t A370366_C(uint64_t N, uint64_t K)
{
    if (K > N) return 0;
    if (N > A370366_lim) {
        uint64_t L = 2 * N + 64;
        free(A370366_P);
        A370366_P = (uint32_t *)malloc(sizeof(uint32_t) * (L + 1));
        unsigned char *s = (unsigned char *)calloc(L + 1, 1);
        A370366_np = 0;
        for (uint64_t i = 2; i <= L; i++) if (!s[i]) { A370366_P[A370366_np++] = (uint32_t)i; for (uint64_t j = i * i; j <= L; j += i) s[j] = 1; }
        free(s);
        A370366_lim = L;
    }
    seq_t res = 1;
    for (int i = 0; i < A370366_np && A370366_P[i] <= N; i++) {
        uint64_t p = A370366_P[i], e = 0;
        for (uint64_t q = p; q <= N; q *= p) { e += N / q - K / q - (N - K) / q; if (q > N / p) break; }
        for (uint64_t t = 0; t < e; t++) res *= (seq_t)p;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t s = 0;
    while (((s + 1) * (s + 2)) / 2 <= n) ++s;
    idx_t i = n - (s * (s + 1)) / 2;        /* number of sets */
    idx_t j = s - i;                        /* size of each set */
    if (j == 0) return i == 0 ? 1 : 0;
    if (i == 0) return 1;
    seq_t ev = 0, od = 0;
    for (idx_t t = 0; t <= i; ++t) {
        seq_t part = 1;
        for (idx_t r = 1; r <= i - t; ++r) part *= A370366_C((uint64_t)(r * j - 1), (uint64_t)(j - 1));
        seq_t term = A370366_C((uint64_t)i, (uint64_t)t) * part;
        if (t & 1) od += term; else ev += term;
    }
    return ev - od;
}
