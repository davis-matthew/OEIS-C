/*
 * A276520  a(n) is the number of decompositions of n into unordered form p +
 *          c*q, where p, q are terms of A274987, c=1 for even n-s and c=2 for
 *          odd n-s.
 * https://oeis.org/A276520
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = number of pairs of terms p, q of A274987 with p + q = n
 *            (p <= q) for even n, or p + 2*q = n for odd n; computed by a
 *            sieve-like scan of A274987 terms up to n, then a pair count
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A276520_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0 || x % 3 == 0) return false;
    for (uint64_t d = 5; d * d <= x; d += 6)
        if (x % d == 0 || x % (d + 2) == 0) return false;
    return true;
}

static uint64_t A276520_a274601(uint64_t n)
{
    uint64_t m = n * 2 - 1;
    uint64_t p3 = 1;
    while (p3 <= m / 3) p3 *= 3;
    return p3 * 2 - n;
}

static uint64_t *A276520_terms = 0;
static size_t A276520_cnt = 0, A276520_cap = 0;
static uint64_t A276520_scanned = 1; /* all candidates <= scanned examined */

static void A276520_extend(uint64_t lim)
{
    while (A276520_scanned < lim) {
        uint64_t p = ++A276520_scanned;
        if (!A276520_isp(p)) continue;
        if (!A276520_isp(A276520_a274601(p))) continue;
        if (A276520_cnt == A276520_cap) {
            A276520_cap = A276520_cap ? A276520_cap * 2 : 256;
            A276520_terms = (uint64_t *)realloc(A276520_terms, A276520_cap * sizeof(uint64_t));
        }
        A276520_terms[A276520_cnt++] = p;
    }
}

static bool A276520_has(uint64_t v)
{
    size_t lo = 0, hi = A276520_cnt;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A276520_terms[mid] < v) lo = mid + 1;
        else hi = mid;
    }
    return lo < A276520_cnt && A276520_terms[lo] == v;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t count = 0;
    if (N == 0) return (seq_t)0;
    A276520_extend(N);
    if (N % 2 == 0) {
        for (size_t i = 0; i < A276520_cnt; i++) {
            uint64_t p = A276520_terms[i];
            if (2 * p > N) break;
            if (A276520_has(N - p)) count++;
        }
    } else {
        for (size_t i = 0; i < A276520_cnt; i++) {
            uint64_t q = A276520_terms[i];
            if (2 * q >= N) break;
            if (A276520_has(N - 2 * q)) count++;
        }
    }
    return (seq_t)count;
}
