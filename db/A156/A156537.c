/*
 * A156537  a(n), a(n+1), a(n+2), for n=2,5,8,11,... are respectively the
 *          numbers of representations of the integers 2^k-2, 2^k, 2^k+2,
 *          where k=(n+4)/3, by unordered sums of two numbers of A156284.
 * https://oeis.org/A156537
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of unordered pairs {x,y} of terms of A156284 with
 *            x+y = N, where N = 2^k-2, 2^k, 2^k+2 for n = 3k-4, 3k-3, 3k-2
 *            respectively; computed by a sieve
 * Range:     u8 n <= 40, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static unsigned char *A156537_in = NULL;
static unsigned A156537_K = 0;

static void A156537_build(unsigned K)
{
    if (K < 3) K = 3;
    if (A156537_in && K <= A156537_K) return;
    if (A156537_in) free(A156537_in);
    uint64_t L = (uint64_t)1 << K;
    unsigned char *pr = (unsigned char *)malloc((size_t)L + 1);
    unsigned char *rm = (unsigned char *)calloc((size_t)L + 1, 1);
    unsigned char *in = (unsigned char *)calloc((size_t)L + 1, 1);
    for (uint64_t i = 0; i <= L; i++) pr[i] = 1;
    pr[0] = 0; pr[1] = 0;
    for (uint64_t i = 2; i * i <= L; i++)
        if (pr[i])
            for (uint64_t j = i * i; j <= L; j += i) pr[j] = 0;
    for (unsigned m = 3; m <= K; m++) {
        uint64_t lo = (uint64_t)1 << (m - 1), hi = (uint64_t)1 << m;
        for (uint64_t p = lo + 1; p < hi; p++) {
            if (!pr[p] || rm[p]) continue;
            uint64_t q = hi - p;
            if (pr[q] && !rm[q]) rm[p] = 1;
        }
    }
    for (uint64_t p = 3; p <= L; p++)
        if (pr[p] && !rm[p]) in[p] = 1;
    free(pr);
    free(rm);
    A156537_in = in;
    A156537_K = K;
}

seq_t a(idx_t n)
{
    unsigned k;
    uint64_t N;
    unsigned r = (unsigned)(n % 3);
    if (r == 2) {
        k = (unsigned)((n + 4) / 3);
        N = ((uint64_t)1 << k) - 2;
    } else if (r == 0) {
        k = (unsigned)((n + 3) / 3);
        N = ((uint64_t)1 << k);
    } else {
        k = (unsigned)((n + 2) / 3);
        N = ((uint64_t)1 << k) + 2;
    }
    A156537_build(k);
    uint64_t L = (uint64_t)1 << A156537_K;
    uint64_t cnt = 0;
    for (uint64_t x = 3; 2 * x <= N; x++) {
        uint64_t y = N - x;
        if (y > L) continue;
        if (A156537_in[x] && A156537_in[y]) cnt++;
    }
    return (seq_t)cnt;
}
