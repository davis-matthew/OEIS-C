/*
 * A075450  a(n)=A075443(A075449(n)).
 * https://oeis.org/A075450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A075443(A075449(n)); A075449 found by incremental search
 *            over k, A075443(k) = (1/2)*Sum_{h<k, gcd(h,k)=1} |h - h^(-1) mod
 *            k|
 * Range:     u8 n <= 19, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   gcd_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd_idx.h"

static idx_t A075450_inv(idx_t a, idx_t mod)
{
    int64_t t = 0, newt = 1;
    int64_t r = (int64_t)mod, newr = (int64_t)a;
    while (newr != 0) {
        int64_t q = r / newr;
        int64_t tmp = t - q * newt;
        t = newt; newt = tmp;
        tmp = r - q * newr;
        r = newr; newr = tmp;
    }
    if (t < 0) t += (int64_t)mod;
    return (idx_t)t;
}

static seq_t A075450_A075443(idx_t n)
{
    seq_t sum = 0;
    for (idx_t h = 1; h < n; ++h) {
        if (gcd_idx(h, n) != 1) continue;
        idx_t inv = A075450_inv(h, n);
        idx_t diff = (h > inv) ? h - inv : inv - h;
        sum += (seq_t)diff;
    }
    return sum / 2;
}

static seq_t A075450_phi(idx_t n)
{
    seq_t result = 1;
    idx_t m = n;
    idx_t p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            result *= (seq_t)(p - 1);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)p;
            }
        }
    }
    if (m > 1)
        result *= (seq_t)(m - 1);
    return result;
}

#define A075450_CACHE 4096
static idx_t A075450_terms[A075450_CACHE];
static idx_t A075450_count = 0;
static idx_t A075450_next = 1;

static idx_t A075450_A075449(idx_t n)
{
    if (n >= 1 && n <= A075450_count && n <= A075450_CACHE)
        return A075450_terms[n - 1];

    while (A075450_count < n) {
        idx_t k = A075450_next++;
        seq_t s = A075450_A075443(k);
        seq_t ph = A075450_phi(k);
        if (s % ph == 0) {
            if (A075450_count < A075450_CACHE)
                A075450_terms[A075450_count] = k;
            A075450_count++;
            if (A075450_count == n)
                return k;
        }
    }
    return 0;
}

seq_t a(idx_t n)
{
    idx_t k = A075450_A075449(n);
    return A075450_A075443(k);
}
