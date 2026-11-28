/*
 * A166087  a(n) = Position of the first occurrence of n in A166040. -1 if it
 *          does not occur there.
 * https://oeis.org/A166087
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with A166040(m) = n (A166040(m) = number of zeros
 *            of the partial sums of J(i,2m+1), i=1..2m+1), else -1; found by
 *            an incremental search with memoized first occurrences (search
 *            bounded at m < 16000)
 * Range:     u8 n <= 34, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#define A166087_LIMIT 16000
#define A166087_MAXV 1024

static int A166087_jac(uint64_t a, uint64_t n) {
    int res = 1;
    a %= n;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t r = n & 7;
            if (r == 3 || r == 5) res = -res;
        }
        uint64_t t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

static uint32_t *A166087_spf = 0;
static signed char *A166087_chi = 0;
static long A166087_first[A166087_MAXV];
static long A166087_scanned = 0; /* m values 0..scanned-1 processed */
static bool A166087_init = false;

static void A166087_setup(void) {
    long N = 2L * A166087_LIMIT + 2;
    A166087_spf = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
    A166087_chi = (signed char *)calloc((size_t)N + 1, 1);
    for (long i = 2; i <= N; i++) {
        if (A166087_spf[i] == 0) {
            for (long j = i; j <= N; j += i)
                if (A166087_spf[j] == 0) A166087_spf[j] = (uint32_t)i;
        }
    }
    for (int i = 0; i < A166087_MAXV; i++) A166087_first[i] = -1;
    A166087_init = true;
}

static long A166087_count(long m) {
    long k = 2 * m + 1;
    long sum = 0, zeros = 0;
    signed char *chi = A166087_chi;
    chi[1] = 1;
    for (long i = 1; i < k; i++) {
        if (i > 1) {
            long p = A166087_spf[i];
            if (p == i) chi[i] = (signed char)A166087_jac((uint64_t)i, (uint64_t)k);
            else chi[i] = (signed char)(chi[p] * chi[i / p]);
        }
        sum += chi[i];
        if (sum == 0) zeros++;
    }
    return zeros;
}

seq_t a(idx_t n)
{
    if (!A166087_init) A166087_setup();
    if (n >= (idx_t)A166087_MAXV) return (seq_t)-1;
    long t = (long)n;
    while (A166087_first[t] < 0 && A166087_scanned < A166087_LIMIT) {
        long m = A166087_scanned++;
        long c = A166087_count(m);
        if (c < A166087_MAXV && A166087_first[c] < 0) A166087_first[c] = m;
    }
    if (A166087_first[t] < 0) return (seq_t)-1;
    return (seq_t)A166087_first[t];
}
