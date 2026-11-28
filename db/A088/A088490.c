/*
 * A088490  a(n) is the absolute value of p minus A004086(p), where (p-2,p) is
 *          the n-th pair of twin primes.
 * https://oeis.org/A088490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn, less
 * Formula:   search: p = larger member of the n-th twin prime pair (found by
 *            scanning 6k-1, 6k+1); a(n) = |p - A004086(p)|
 * Range:     u8 n <= 9, u16 n <= 205, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static bool A088490_isprime(uint64_t m) {
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0 || m % 3 == 0) return false;
    for (uint64_t d = 5; d * d <= m; d += 6) {
        if (m % d == 0 || m % (d + 2) == 0) return false;
    }
    return true;
}

static uint64_t A088490_rev(uint64_t num) {
    uint64_t reversed = 0;
    while (num > 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    return reversed;
}

static uint64_t *A088490_ps = NULL;   /* ps[i] = larger member of the (i+1)-th twin pair */
static size_t A088490_cnt = 0, A088490_cap = 0;
static uint64_t A088490_k = 0;

static uint64_t A088490_pair(idx_t n) {
    if (A088490_cnt == 0) {
        A088490_cap = 1024;
        A088490_ps = (uint64_t *)malloc(A088490_cap * sizeof(uint64_t));
        A088490_ps[0] = 5;
        A088490_cnt = 1;
    }
    while ((idx_t)A088490_cnt < n) {
        A088490_k++;
        uint64_t m = 6 * A088490_k;
        if (A088490_isprime(m - 1) && A088490_isprime(m + 1)) {
            if (A088490_cnt == A088490_cap) {
                A088490_cap *= 2;
                A088490_ps = (uint64_t *)realloc(A088490_ps, A088490_cap * sizeof(uint64_t));
            }
            A088490_ps[A088490_cnt++] = m + 1;
        }
    }
    return A088490_ps[n - 1];
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    uint64_t p = A088490_pair(n);
    uint64_t r = A088490_rev(p);
    uint64_t d = p >= r ? p - r : r - p;
    return (seq_t)d;
}
