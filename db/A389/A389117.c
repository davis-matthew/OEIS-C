/*
 * A389117  Decimal expansion of the sum of the distinct entries of
 *          1/A055204(n)^(1/2).
 * https://oeis.org/A389117
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = floor(10^(n-1) * S) mod 10, where S = sum over n>=1, n
 *            not a square >1, of 1/sqrt(A055204(n)); computed by fixed-point
 *            big-integer arithmetic (terms = isqrt(10^(2K)/m), the division
 *            done one prime at a time), cached
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static int cs_cached = 0;
static unsigned char *cs_digits = NULL;

static void cs_divsmall(uint32_t *a, int len, uint32_t d)
{
    uint64_t rem = 0;
    for (int i = len - 1; i >= 0; --i) {
        uint64_t cur = (rem << 32) | a[i];
        a[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static uint32_t cs_divsmall_rem(uint32_t *a, int len, uint32_t d)
{
    uint64_t rem = 0;
    for (int i = len - 1; i >= 0; --i) {
        uint64_t cur = (rem << 32) | a[i];
        a[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
    return (uint32_t)rem;
}

static void cs_mulsmall(uint32_t *a, int len, uint32_t m)
{
    uint64_t carry = 0;
    for (int i = 0; i < len; ++i) {
        uint64_t cur = (uint64_t)a[i] * m + carry;
        a[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
}

static int cs_cmp(const uint32_t *a, const uint32_t *b, int len)
{
    for (int i = len - 1; i >= 0; --i) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static void cs_sub(uint32_t *a, const uint32_t *b, int len)
{
    int64_t borrow = 0;
    for (int i = 0; i < len; ++i) {
        int64_t cur = (int64_t)a[i] - b[i] - borrow;
        if (cur < 0) { cur += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        a[i] = (uint32_t)cur;
    }
}

static void cs_shr1(uint32_t *a, int len)
{
    for (int i = 0; i < len; ++i) {
        a[i] >>= 1;
        if (i + 1 < len) a[i] |= (a[i + 1] & 1u) << 31;
    }
}

static bool cs_iszero(const uint32_t *a, int len)
{
    for (int i = 0; i < len; ++i) if (a[i]) return false;
    return true;
}

static void cs_compute(int D)
{
    int K = D + 14;
    int L = (int)((2.0 * K * 3.3219281 + 64) / 32) + 3;
    long N = 16L * (D + 14) + 200;

    unsigned char *comp = (unsigned char *)calloc((size_t)N + 1, 1);
    int *primes = (int *)malloc(sizeof(int) * ((size_t)N / 2 + 10));
    int pc = 0;
    for (long i = 2; i <= N; ++i) {
        if (!comp[i]) {
            primes[pc++] = (int)i;
            for (long j = i * i; j <= N; j += i) comp[j] = 1;
        }
    }

    uint32_t *P = (uint32_t *)calloc(L, 4);
    uint32_t *W = (uint32_t *)calloc(L, 4);
    uint32_t *res = (uint32_t *)calloc(L, 4);
    uint32_t *t = (uint32_t *)calloc(L, 4);
    uint32_t *S = (uint32_t *)calloc(L, 4);

    P[0] = 1;
    for (int i = 0; i < 2 * K; ++i) cs_mulsmall(P, L, 10);

    for (long n = 1; n <= N; ++n) {
        if (n > 1) {
            long r = 0;
            while ((r + 1) * (r + 1) <= n) ++r;
            if (r * r == n) continue;
        }
        memcpy(W, P, 4 * (size_t)L);
        bool zero = false;
        for (int i = 0; i < pc && primes[i] <= n; ++i) {
            long p = primes[i];
            long q = n;
            unsigned parity = 0;
            while (q) { q /= p; parity ^= (unsigned)(q & 1); }
            if (parity) {
                cs_divsmall(W, L, (uint32_t)p);
            }
        }
        if (cs_iszero(W, L)) zero = true;
        if (zero) continue;

        int nl = L;
        while (nl > 1 && W[nl - 1] == 0) --nl;
        int top = 31;
        while (!((W[nl - 1] >> top) & 1u)) --top;
        int pos = (nl - 1) * 32 + top;
        pos &= ~1;
        memset(res, 0, 4 * (size_t)(nl + 1));
        for (; pos >= 0; pos -= 2) {
            memcpy(t, res, 4 * (size_t)nl);
            t[pos >> 5] |= (uint32_t)1 << (pos & 31);
            if (cs_cmp(W, t, nl) >= 0) {
                cs_sub(W, t, nl);
                cs_shr1(res, nl);
                res[pos >> 5] |= (uint32_t)1 << (pos & 31);
            } else {
                cs_shr1(res, nl);
            }
        }
        /* S += res */
        uint64_t carry = 0;
        for (int i = 0; i < L; ++i) {
            uint64_t cur = (uint64_t)S[i] + (i < nl ? res[i] : 0) + carry;
            S[i] = (uint32_t)cur;
            carry = cur >> 32;
        }
    }

    for (int i = 0; i < K - D + 1; ++i) cs_divsmall(S, L, 10);

    unsigned char *dg = (unsigned char *)malloc((size_t)D + 1);
    for (int d = D; d >= 1; --d) {
        dg[d - 1] = (unsigned char)cs_divsmall_rem(S, L, 10);
    }

    free(cs_digits);
    cs_digits = dg;
    cs_cached = D;

    free(comp); free(primes); free(P); free(W); free(res); free(t); free(S);
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if ((long long)n > cs_cached) {
        int D = (int)n * 2;
        if (D < 60) D = 60;
        cs_compute(D);
    }
    return (seq_t)cs_digits[n - 1];
}
