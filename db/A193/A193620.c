/*
 * A193620  G.f. satisfies: A(x) = 1 + Sum_{n>=1} x^n * A(x)^A026250(n).
 * https://oeis.org/A193620
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   A(x) = 1 + Sum_{n>=1} x^n * A(x)^A026250(n); computed by
 *            fixed-point iteration on truncated power series
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static inline uint64_t A026250_isqrt_u128(unsigned __int128 x)
{
    uint64_t low = 0, high = (uint64_t)1 << 63, ans = 0;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        unsigned __int128 msq = (unsigned __int128)mid * mid;
        if (msq <= x) { ans = mid; low = mid + 1; }
        else { high = mid - 1; }
    }
    return ans;
}

static inline uint64_t A026250_beatty_s(uint64_t k)
{
    unsigned __int128 val = (unsigned __int128)k * k;
    val <<= 1;
    return A026250_isqrt_u128(val);
}

static uint64_t A026250_find_k_in_s(uint64_t n)
{
    uint64_t low = 1, high = n;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        uint64_t s = A026250_beatty_s(mid);
        if (s == n) return mid;
        if (s < n) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

static uint64_t A026250_find_k_in_t(uint64_t n)
{
    uint64_t low = 1, high = n;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        uint64_t s = A026250_beatty_s(mid);
        unsigned __int128 t = (unsigned __int128)2 * mid + s;
        if (t == n) return mid;
        if (t < n) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

static uint64_t A026250_a(uint64_t n)
{
    uint64_t k = A026250_find_k_in_s(n);
    if (k != 0) return 2 * k + n;
    k = A026250_find_k_in_t(n);
    return A026250_beatty_s(k);
}

/* c = a*b truncated to degree d (arrays of length d+1); c must not alias a or b */
static void A193620_mul(const seq_t *a, const seq_t *b, seq_t *c, int d)
{
    for (int i = 0; i <= d; i++) {
        seq_t s = 0;
        for (int j = 0; j <= i; j++) s += a[j] * b[i - j];
        c[i] = s;
    }
}

seq_t a(idx_t n)
{
    int N = (int)n;
    seq_t *A = mem_new(seq_t, N + 1);
    seq_t *B = mem_new(seq_t, N + 1);
    seq_t *R = mem_new(seq_t, N + 1);
    seq_t *T = mem_new(seq_t, N + 1);
    seq_t *S = mem_new(seq_t, N + 1);
    A[0] = 1;
    for (int it = 0; it < N; it++) {
        for (int i = 0; i <= N; i++) S[i] = 0;
        S[0] = 1;
        for (int k = 1; k <= N; k++) {
            int d = N - k;
            uint64_t e = A026250_a((uint64_t)k);
            for (int i = 0; i <= d; i++) { R[i] = 0; B[i] = A[i]; }
            R[0] = 1;
            while (e) {
                if (e & 1) {
                    A193620_mul(R, B, T, d);
                    for (int i = 0; i <= d; i++) R[i] = T[i];
                }
                e >>= 1;
                if (e) {
                    A193620_mul(B, B, T, d);
                    for (int i = 0; i <= d; i++) B[i] = T[i];
                }
            }
            for (int j = 0; j <= d; j++) S[k + j] += R[j];
        }
        for (int i = 0; i <= N; i++) A[i] = S[i];
    }
    seq_t res = A[N];
    mem_free(A); mem_free(B); mem_free(R); mem_free(T); mem_free(S);
    return res;
}
