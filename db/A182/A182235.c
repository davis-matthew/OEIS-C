/*
 * A182235  Terms of A091666 in the order of their first appearances.
 * https://oeis.org/A182235
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct value of A091666(k) = nextprime(prime(k)^2)
 *            - prime(k)^2, in order of first appearance (computed by scanning
 *            primes)
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mulmod.h"

#define A182235_CAP 200000
#define A182235_SEEN (1u << 22)

static uint64_t A182235_terms[A182235_CAP];
static size_t A182235_count = 0;
static unsigned char A182235_seen[A182235_SEEN];
static uint64_t A182235_p = 2;

static uint64_t A182235_powmod(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = mulmod(r, b, m);
        b = mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A182235_isprime(uint64_t n) {
    if (n < 2) return false;
    static const uint64_t sp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (size_t i = 0; i < 12; ++i) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (size_t i = 0; i < 12; ++i) {
        uint64_t a = sp[i];
        uint64_t x = A182235_powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        int r;
        for (r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) break;
        }
        if (r == s) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    while (A182235_count < (size_t)n && A182235_count < A182235_CAP) {
        uint64_t p = A182235_p;
        uint64_t p2 = p * p;
        uint64_t c = p2 + 1;
        if ((c & 1) == 0) c++;
        while (!A182235_isprime(c)) c += 2;
        uint64_t g = c - p2;
        if (g < A182235_SEEN && !A182235_seen[g]) {
            A182235_seen[g] = 1;
            A182235_terms[A182235_count++] = g;
        }
        /* advance to next prime */
        uint64_t q = (p == 2) ? 3 : p + 2;
        while (!A182235_isprime(q)) q += 2;
        A182235_p = q;
    }
    return (seq_t)A182235_terms[(size_t)n - 1];
}
