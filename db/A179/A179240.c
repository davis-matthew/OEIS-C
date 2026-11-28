/*
 * A179240  a(n) is the smallest prime q > a(n-1) such that, for the previous
 *          prime p and the following prime r, the fraction (q-p)/(r-q) has
 *          denominator equal to A006843(n) (or 0, if such a prime does not
 *          exist).
 * https://oeis.org/A179240
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest prime q > a(n-1) (a(0)=0) with
 *            (r-q)/gcd(q-p,r-q) = A006843(n), p,r = previous/next prime;
 *            found by search
 * Range:     u8 n <= 11, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   gcd_u64, is_prime_u64, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/totient_u64.h"
#include "../utils/is_prime_u64.h"
#include "../utils/gcd_u64.h"

static unsigned long long A006843_a(unsigned long long n) {
    unsigned long long row = 1;
    unsigned long long idx_start = 1;
    unsigned long long row_len = 2;
    while (idx_start + row_len <= n) {
        idx_start += row_len;
        row++;
        row_len += totient_u64(row);
    }
    unsigned long long pos = n - idx_start;
    unsigned long long N = row;
    unsigned long long pa = 0, pb = 1, pc = 1, pd = N;
    unsigned long long i;
    if (pos == 0) return pb;
    for (i = 1; i < pos; i++) {
        unsigned long long k = (N + pb) / pd;
        unsigned long long e = k * pc - pa;
        unsigned long long f = k * pd - pb;
        pa = pc; pb = pd;
        pc = e; pd = f;
    }
    return pd;
}

#define A179240_MEMO 2048
static uint64_t A179240_memo[A179240_MEMO + 1];
static uint64_t A179240_count = 0;

seq_t a(idx_t n) {
    uint64_t cur = A179240_count ? A179240_memo[A179240_count] : 0;
    uint64_t k = A179240_count;
    if (n >= 1 && n <= A179240_count) return (seq_t)A179240_memo[n];
    while (k < (uint64_t)n) {
        k++;
        uint64_t D = A006843_a(k);
        uint64_t q = cur + 1;
        if (q < 3) q = 3;
        for (;; q++) {
            if (!is_prime_u64(q)) continue;
            uint64_t p = q - 1;
            while (!is_prime_u64(p)) p--;
            uint64_t r = q + 1;
            while (!is_prime_u64(r)) r++;
            uint64_t g = gcd_u64(q - p, r - q);
            if ((r - q) / g == D) break;
        }
        cur = q;
        if (k <= A179240_MEMO && k == A179240_count + 1) {
            A179240_memo[k] = cur;
            A179240_count = k;
        }
    }
    return (seq_t)cur;
}
