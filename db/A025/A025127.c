/*
 * A025127  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A023533, t = A000040 (primes).
 * https://oeis.org/A025127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..k} s(j)*prime(N-j+1), N = n+1, k = floor(N/2),
 *            s(j) = 1 if j is a positive tetrahedral number m(m+1)(m+2)/6,
 *            else 0
 * Range:     u8 n <= 26, u16 n <= 834, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A025127_primes = NULL;
static size_t A025127_count = 0;
static uint64_t A025127_limit = 0;

static void A025127_ensure(idx_t n)
{
    while ((idx_t)A025127_count < n) {
        uint64_t lim = A025127_limit < 64 ? 64 : A025127_limit * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t cnt = 0;
        uint64_t *pr;
        if (!comp)
            return;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i])
                cnt++;
        pr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!pr) {
            free(comp);
            return;
        }
        cnt = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i])
                pr[cnt++] = i;
        free(comp);
        free(A025127_primes);
        A025127_primes = pr;
        A025127_count = cnt;
        A025127_limit = lim;
    }
}

seq_t a(idx_t n)
{
    idx_t N, k, m;
    seq_t sum = 0;
    if (n < 1)
        return (seq_t)0;
    N = n + 1;
    k = N / 2;
    A025127_ensure(N);
    if ((idx_t)A025127_count < N)
        return (seq_t)0;
    for (m = 1;; m++) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        idx_t j;
        if (t > (unsigned __int128)k)
            break;
        j = (idx_t)t;
        sum += (seq_t)A025127_primes[N - j];
    }
    return sum;
}
