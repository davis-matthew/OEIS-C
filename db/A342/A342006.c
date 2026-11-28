/*
 * A342006  Numbers k where the maximal prime exponent in the arithmetic
 *          derivative of A276086(k) attains the maximal exponent in
 *          A276086(k), where A276086 gives the prime product form of
 *          primorial base expansion of its argument.
 * https://oeis.org/A342006
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   search over k >= 1: write k in primorial base with digits d_i
 *            (prime p_i), so A276086(k) = Prod p_i^d_i and
 *            A003415(A276086(k)) = rad * Sum d_i*(rad/p_i)/rad... Precisely M
 *            = Sum_{d_i>0} d_i * (rad/p_i), A003415(A276086(k)) = (Prod
 *            p_i^(d_i-1)) * M. k is in the sequence iff max prime exponent
 *            of...
 * Range:     u8 n <= 45, u16 n <= 1015, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"

static uint32_t *A342006_pr = NULL;
static size_t A342006_npr = 0;

static void A342006_sieve(void)
{
    const uint32_t LIM = 1u << 21;
    unsigned char *s = (unsigned char *)calloc(LIM + 1, 1);
    if (!s) abort();
    size_t cnt = 0;
    for (uint32_t i = 2; i <= LIM; i++) {
        if (!s[i]) {
            cnt++;
            if ((uint64_t)i * i <= LIM)
                for (uint32_t j = i * i; j <= LIM; j += i) s[j] = 1;
        }
    }
    A342006_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    if (!A342006_pr) abort();
    size_t c = 0;
    for (uint32_t i = 2; i <= LIM; i++) if (!s[i]) A342006_pr[c++] = i;
    A342006_npr = c;
    free(s);
}

/* returns true if q^e <= r */
static bool A342006_pow_le(uint64_t q, uint64_t e, uint64_t r)
{
    uint64_t p = 1;
    for (uint64_t i = 0; i < e; i++) {
        if (p > r / q) return false;
        p *= q;
    }
    return p <= r;
}

static bool A342006_test(uint64_t k)
{
    static const uint64_t P[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    uint64_t d[20];
    int cnt = 0;
    uint64_t rem = k;
    while (rem > 0 && cnt < 20) {
        d[cnt] = rem % P[cnt];
        rem /= P[cnt];
        cnt++;
    }
    uint64_t D = 0, rad = 1;
    for (int i = 0; i < cnt; i++) {
        if (d[i] > D) D = d[i];
        if (d[i] > 0) rad *= P[i];
    }
    uint64_t M = 0;
    for (int i = 0; i < cnt; i++)
        if (d[i] > 0) M += d[i] * (rad / P[i]);

    if (D <= 1) return M > 1;

    /* digit primes: exponent = d_i - 1 + v_p(M) */
    for (int i = 0; i < cnt; i++) {
        if (d[i] == 0) continue;
        uint64_t e = d[i] - 1;
        while (M % P[i] == 0) { M /= P[i]; e++; }
        if (e >= D) return true;
    }
    /* other primes q of M (coprime to rad): need q^D | M */
    uint64_t r = M;
    for (size_t j = 0; j < A342006_npr; j++) {
        uint64_t q = A342006_pr[j];
        if (D == 2) {
            if (q * q * q > r) break;
        } else {
            if (!A342006_pow_le(q, D, r)) break;
        }
        if (r % q == 0) {
            uint64_t e = 0;
            while (r % q == 0) { r /= q; e++; }
            if (e >= D) return true;
        }
    }
    if (D == 2 && r > 1) {
        uint64_t s = isqrt_u64(r);
        if (s * s == r) return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_k = 1;
    if (!A342006_pr) A342006_sieve();
    while (cnt < (size_t)n) {
        if (A342006_test(next_k)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
                if (!found) abort();
            }
            found[cnt++] = next_k;
        }
        next_k++;
    }
    return (seq_t)found[(size_t)n - 1];
}
