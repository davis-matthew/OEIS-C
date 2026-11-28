/*
 * A246399  Least k such that A249783(k) = n.
 * https://oeis.org/A246399
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A249783(k) = n; computed by scanning k
 *            upward and recording first occurrences
 * Range:     u8 n <= 23, u16 n <= 369, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t A246399_modinv(idx_t a, idx_t mod) {
    if (mod == 1) return 0;
    long long t = 0, newt = 1;
    long long r = (long long)mod, newr = (long long)(a % mod);
    while (newr != 0) {
        long long q = r / newr;
        long long tmp = newt;
        newt = t - q * newt; t = tmp;
        tmp = newr;
        newr = r - q * newr; r = tmp;
    }
    if (r > 1) return 0;
    if (t < 0) t += (long long)mod;
    return (idx_t)t;
}

static idx_t A246399_A249783(idx_t n) {
    if (n == 0) return 0;
    idx_t best = n;
    idx_t f0 = 0, f1 = 1;
    while (f0 <= n) {
        if (f0 != 0) {
            if (f1 == 1) {
                if (n < best) best = n;
            } else {
                idx_t inv = A246399_modinv(f0 % f1, f1);
                if (inv != 0) {
                    idx_t a0 = ((n % f1) * inv) % f1;
                    long long temp = (long long)n - (long long)a0 * (long long)f0;
                    if (temp >= 0) {
                        idx_t b0 = (idx_t)(temp / (long long)f1);
                        idx_t s = a0 + b0;
                        if (s < best) best = s;
                    }
                }
            }
        }
        idx_t f2 = f0 + f1;
        f0 = f1;
        f1 = f2;
    }
    return best;
}

static idx_t *A246399_first = 0;
static idx_t A246399_cap = 0;
static idx_t A246399_scanned = 0;

seq_t a(idx_t n) {
    if (n >= A246399_cap) {
        idx_t nc = 2 * n;
        if (nc < 64) nc = 64;
        if (A246399_first) free(A246399_first);
        A246399_first = (idx_t *)calloc((size_t)nc, sizeof(idx_t));
        A246399_cap = nc;
        A246399_scanned = 0;
    }
    while (A246399_first[n] == 0) {
        A246399_scanned++;
        idx_t v = A246399_A249783(A246399_scanned);
        if (v < A246399_cap && A246399_first[v] == 0)
            A246399_first[v] = A246399_scanned;
    }
    return (seq_t)A246399_first[n];
}
