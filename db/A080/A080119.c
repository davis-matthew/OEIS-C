/*
 * A080119  Positions of A080118 in A014486.
 * https://oeis.org/A080119
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A215406(A080118(n)); A080118 terms come from a prime
 *            search (Legendre Dyck words), and A215406 is the index of the
 *            word in A014486, computed by ballot-number ranking
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 8, u64 n <= 11, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   binomial, catalan
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/catalan.h"
#include "../utils/binomial.h"

static uint64_t *A080119_found = NULL;
static size_t A080119_cnt = 0, A080119_cap = 0;
static uint64_t A080119_next = 3;

static bool A080119_isprime(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

/* fills bits (size p-1) with the Dyck word for p; returns true if valid */
static bool A080119_word(uint64_t p, unsigned char *bits)
{
    uint64_t half = (p - 1) / 2, x;
    unsigned char *qr = (unsigned char *)calloc((size_t)p, 1);
    if (!qr) return false;
    for (x = 1; x <= half; x++) qr[(x * x) % p] = 1;
    long long bal = 0;
    bool ok = true;
    for (x = 1; x <= half; x++) {
        bal += qr[x] ? 1 : -1;
        if (bal < 0) { ok = false; break; }
    }
    if (ok && bits) {
        for (x = 1; x <= half; x++) bits[x - 1] = qr[x] ? 1 : 0;
        for (x = 1; x <= half; x++) bits[half + x - 1] = qr[half - x + 1] ? 0 : 1;
    }
    free(qr);
    return ok;
}

static seq_t A080119_rank(uint64_t p)
{
    uint64_t L = p - 1, m = L / 2, i;
    unsigned char *bits = (unsigned char *)malloc((size_t)L);
    seq_t res = 0;
    if (!bits) return res;
    if (!A080119_word(p, bits)) { free(bits); return res; }
    for (i = 0; i < m; i++) res += catalan((idx_t)i);
    long long h = 0;
    for (i = 0; i < L; i++) {
        if (bits[i]) {
            if (h > 0) {
                long long hp = h - 1;
                long long r = (long long)(L - i - 1);
                if (r >= hp && ((r - hp) % 2 == 0)) {
                    long long u = (r - hp) / 2;
                    res += binomial((idx_t)r, (idx_t)u);
                    if (u > 0) res -= binomial((idx_t)r, (idx_t)(u - 1));
                }
            }
            h++;
        } else {
            h--;
        }
    }
    free(bits);
    return res;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while ((idx_t)A080119_cnt < n) {
        uint64_t p = A080119_next;
        A080119_next += 2;
        if (!A080119_isprime(p)) continue;
        if (!A080119_word(p, NULL)) continue;
        if (A080119_cnt == A080119_cap) {
            size_t nc = A080119_cap ? A080119_cap * 2 : 32;
            uint64_t *np = (uint64_t *)realloc(A080119_found, nc * sizeof(uint64_t));
            if (!np) return (seq_t)0;
            A080119_found = np;
            A080119_cap = nc;
        }
        A080119_found[A080119_cnt++] = p;
    }
    return A080119_rank(A080119_found[n - 1]);
}
