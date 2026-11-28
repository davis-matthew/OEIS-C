/*
 * A096728  Records in A096287.
 * https://oeis.org/A096728
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   search. Let f(m) = A096287(m) = steps of m -> m + (product of
 *            nonzero digits) to reach the orbit of 1 (A063108). Compute f by
 *            a downward sieve with doubling range; a(n) = n-th record value
 *            of f (a(1) = 0)
 * Range:     u8 n <= 7, u16 n <= 33, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned long long *R728_orb = NULL;
static size_t R728_osz = 0, R728_ocap = 0;

static unsigned long long R728_dp(unsigned long long x)
{
    unsigned long long p = 1;
    while (x) {
        unsigned long long d = x % 10;
        if (d) p *= d;
        x /= 10;
    }
    return p;
}

static void R728_ensure(unsigned long long limit)
{
    if (R728_osz == 0) {
        R728_ocap = 1024;
        R728_orb = (unsigned long long *)malloc(R728_ocap * sizeof(unsigned long long));
        if (!R728_orb) abort();
        R728_orb[R728_osz++] = 1;
    }
    while (R728_orb[R728_osz - 1] < limit) {
        unsigned long long c = R728_orb[R728_osz - 1];
        if (R728_osz >= R728_ocap) {
            R728_ocap *= 2;
            R728_orb = (unsigned long long *)realloc(R728_orb, R728_ocap * sizeof(unsigned long long));
            if (!R728_orb) abort();
        }
        R728_orb[R728_osz++] = c + R728_dp(c);
    }
}

static bool R728_in(unsigned long long x)
{
    size_t lo = 0, hi = R728_osz;
    while (lo < hi) {
        size_t mid = (lo + hi) >> 1;
        if (R728_orb[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo < R728_osz && R728_orb[lo] == x;
}

static uint32_t *R728_f = NULL;
static unsigned long long R728_FN = 0;
static unsigned long long *R728_rec = NULL;
static size_t R728_nrec = 0, R728_rcap = 0;
static long long R728_best = -1;

static void R728_extend(unsigned long long N)
{
    unsigned long long m;
    size_t idx;
    R728_f = (uint32_t *)realloc(R728_f, ((size_t)N + 1) * sizeof(uint32_t));
    if (!R728_f) abort();
    R728_ensure(2 * N + 100);
    {
        size_t lo = 0, hi = R728_osz;
        while (lo < hi) {
            size_t mid = (lo + hi) >> 1;
            if (R728_orb[mid] <= N) lo = mid + 1; else hi = mid;
        }
        idx = lo - 1;
    }
    for (m = N; m > R728_FN; m--) {
        while (R728_orb[idx] > m) idx--;
        if (R728_orb[idx] == m) { R728_f[m] = 0; continue; }
        {
            unsigned long long nx = m + R728_dp(m);
            if (nx <= N) {
                R728_f[m] = R728_f[nx] + 1;
            } else {
                unsigned long long c = nx;
                uint32_t s = 0;
                R728_ensure(c);
                while (!R728_in(c)) {
                    c += R728_dp(c);
                    s++;
                    R728_ensure(c);
                }
                R728_f[m] = s + 1;
            }
        }
    }
    for (m = R728_FN + 1; m <= N; m++) {
        if ((long long)R728_f[m] > R728_best) {
            R728_best = (long long)R728_f[m];
            if (R728_nrec >= R728_rcap) {
                R728_rcap = R728_rcap ? R728_rcap * 2 : 64;
                R728_rec = (unsigned long long *)realloc(R728_rec, R728_rcap * sizeof(unsigned long long));
                if (!R728_rec) abort();
            }
            R728_rec[R728_nrec++] = (unsigned long long)R728_f[m];
        }
    }
    R728_FN = N;
}

seq_t a(idx_t n)
{
    while ((unsigned long long)R728_nrec < (unsigned long long)n) {
        unsigned long long N = R728_FN ? R728_FN * 2 : (1ULL << 20);
        R728_extend(N);
    }
    return (seq_t)R728_rec[n - 1];
}
