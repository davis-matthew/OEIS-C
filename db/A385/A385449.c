/*
 * A385449  Irregular triangle, read by rows: row n gives the pair of proper
 *          positive fundamental solutions (x, y) of the form x^2 - 2*y^2
 *          representing -A057126(n).
 * https://oeis.org/A385449
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   search. Walk through k = A057126(m) in order. Each k gives a row
 *            of 2*2^P terms (P = number of distinct odd prime factors of k),
 *            so this finds the k and the position for index n. Then list the
 *            proper positive solutions of 2*y^2 - x^2 = k with k < 2*y^2 <=
 *            9k. Group them into conjugate pairs (x,y)...
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t tri_isqrt(uint64_t v)
{
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > v) b >>= 2;
    while (b) {
        if (v >= r + b) { v -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

static uint64_t tri_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* returns -1 if k not valid (2 not a square mod k), else P = number of distinct odd prime factors */
static int tri_valid_P(uint64_t k)
{
    if (k % 4 == 0) return -1;
    if (k % 2 == 0) k /= 2;
    int P = 0;
    for (uint64_t p = 3; p * p <= k; p += 2) {
        if (k % p == 0) {
            if ((p & 7) != 1 && (p & 7) != 7) return -1;
            P++;
            while (k % p == 0) k /= p;
        }
    }
    if (k > 1) {
        if ((k & 7) != 1 && (k & 7) != 7) return -1;
        P++;
    }
    return P;
}

#define TRI_MAXS 4096

seq_t a(idx_t n)
{
    uint64_t rem = (uint64_t)n - 1;
    uint64_t k = 0;
    for (;;) {
        k++;
        int P = tri_valid_P(k);
        if (P < 0) continue;
        uint64_t len = (uint64_t)2 << P;
        if (rem < len) break;
        rem -= len;
    }

    static uint64_t xs[TRI_MAXS], ys[TRI_MAXS];
    static bool used[TRI_MAXS];
    static uint64_t ox[TRI_MAXS], oy[TRI_MAXS];
    size_t cnt = 0;
    for (uint64_t y = 1; 2 * y * y <= 9 * k; y++) {
        if (2 * y * y <= k) continue;
        uint64_t t = 2 * y * y - k;
        uint64_t x = tri_isqrt(t);
        if (x * x != t || x == 0) continue;
        if (tri_gcd(x, y) != 1) continue;
        if (cnt < TRI_MAXS) { xs[cnt] = x; ys[cnt] = y; used[cnt] = false; cnt++; }
    }

    /* order: smallest unused (by y), then its conjugate partner */
    size_t oc = 0;
    for (size_t i = 0; i < cnt; i++) {
        if (used[i]) continue;
        used[i] = true;
        ox[oc] = xs[i]; oy[oc] = ys[i]; oc++;
        uint64_t x = xs[i], y = ys[i];
        if (4 * y >= 3 * x && 3 * y >= 2 * x) {
            uint64_t px = 4 * y - 3 * x, py = 3 * y - 2 * x;
            for (size_t j = i + 1; j < cnt; j++) {
                if (!used[j] && xs[j] == px && ys[j] == py) {
                    used[j] = true;
                    ox[oc] = px; oy[oc] = py; oc++;
                    break;
                }
            }
        }
    }

    uint64_t want = rem / 2;
    if (want >= oc) return 0;
    return (seq_t)((rem % 2 == 0) ? ox[want] : oy[want]);
}
