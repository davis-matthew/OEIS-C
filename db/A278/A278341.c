/*
 * A278341  a(n) is the number of decompositions of n into unordered form p +
 *          c*q, where p, q are terms of A274987 and the difference of trits
 *          for p and q is no more than 1, c=1 for even n-s and c=2 for odd
 *          n-s.
 * https://oeis.org/A278341
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of pairs (p,q) of A274987 terms with p+c*q = n,
 *            |trits(p)-trits(q)|<=1, c=1 (n even, p<=q) or c=2 (n odd);
 *            computed by sieve + direct count
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned char *A278341_mem = 0;
static uint64_t A278341_lim = 0;

static void A278341_build(uint64_t L)
{
    uint64_t M = 3 * L + 8;
    unsigned char *comp = (unsigned char *)calloc((size_t)M + 1, 1);
    uint64_t i, j;
    for (i = 2; i * i <= M; i++)
        if (!comp[i])
            for (j = i * i; j <= M; j += i) comp[j] = 1;
    free(A278341_mem);
    A278341_mem = (unsigned char *)calloc((size_t)L + 1, 1);
    for (i = 2; i <= L; i++) {
        if (comp[i]) continue;
        uint64_t m = 2 * i - 1, p3 = 1;
        while (p3 <= m / 3) p3 *= 3;
        uint64_t r = 2 * p3 - i;
        if (r >= 2 && r <= M && !comp[r]) A278341_mem[i] = 1;
    }
    free(comp);
    A278341_lim = L;
}

static int A278341_trits(uint64_t x)
{
    int k = 1;
    uint64_t mx = 1;
    while (x > mx) { mx = mx * 3 + 1; k++; }
    return k;
}

static bool A278341_ok(uint64_t p, uint64_t q)
{
    int d = A278341_trits(p) - A278341_trits(q);
    return d >= -1 && d <= 1;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, cnt = 0, p, q;
    if (N < 2) return (seq_t)0;
    if (N > A278341_lim) {
        uint64_t L = A278341_lim * 2;
        if (L < N) L = N;
        if (L < 1024) L = 1024;
        A278341_build(L);
    }
    if (N % 2 == 0) {
        for (p = 3; p <= N / 2; p++) {
            if (!A278341_mem[p]) continue;
            q = N - p;
            if (A278341_mem[q] && A278341_ok(p, q)) cnt++;
        }
    } else {
        for (q = 3; 2 * q < N; q++) {
            if (!A278341_mem[q]) continue;
            p = N - 2 * q;
            if (A278341_mem[p] && A278341_ok(p, q)) cnt++;
        }
    }
    return (seq_t)cnt;
}
