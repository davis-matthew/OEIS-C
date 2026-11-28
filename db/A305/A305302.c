/*
 * A305302  Restricted growth sequence transform of A278222(A291760(n)),
 *          constructed from runlengths of 2-digits in base-3 representation
 *          of A254103(n).
 * https://oeis.org/A305302
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = RGS transform of b(n) = A278222(A291760(n)); a(n) = 1 +
 *            number of distinct values among b(0..n-1) that first appeared
 *            before the first occurrence of b(n). Values b(n) are compared
 *            via their prime signature
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A305302_KL 64

typedef struct { unsigned char k[A305302_KL]; } A305302_key;

static void A305302_makekey(uint64_t n, A305302_key *out)
{
    /* A254103(n) */
    uint64_t v = 0;
    if (n > 0) {
        int h = 63;
        while (!((n >> h) & 1)) h--;
        for (int i = h; i >= 0; i--) {
            if ((n >> i) & 1) v = (3 * (v + 1)) / 2;
            else v = 3 * v - 1;
        }
    }
    /* A291760: bit i set iff ternary digit i of v is 2 */
    uint64_t mask = 0;
    unsigned pos = 0;
    while (v > 0) {
        if (v % 3 == 2) mask |= ((uint64_t)1 << pos);
        v /= 3;
        pos++;
    }
    /* exponents from binary digits of mask (A005940 style) */
    int e[A305302_KL + 8];
    int i, j, cnt = 0;
    for (i = 0; i < A305302_KL + 8; i++) e[i] = 0;
    uint64_t m = mask;
    int idx = 0;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
    }
    int vv[A305302_KL + 8];
    for (i = 0; i < A305302_KL + 8; i++) if (e[i] > 0) vv[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = vv[i];
        j = i - 1;
        while (j >= 0 && vv[j] < x) { vv[j + 1] = vv[j]; j--; }
        vv[j + 1] = x;
    }
    memset(out->k, 0, sizeof(out->k));
    for (i = 0; i < cnt && i < A305302_KL; i++) out->k[i] = (unsigned char)vv[i];
}

seq_t a(idx_t n)
{
    static unsigned *res = NULL;
    static size_t cap = 0, done = 0;
    static A305302_key *keys = NULL;
    static size_t nkeys = 0, kcap = 0;

    if ((size_t)n >= cap) {
        size_t nc = cap ? cap : 1024;
        while (nc <= (size_t)n) nc <<= 1;
        unsigned *p = (unsigned *)realloc(res, nc * sizeof(unsigned));
        if (!p) abort();
        res = p;
        cap = nc;
    }
    while (done <= (size_t)n) {
        A305302_key key;
        A305302_makekey((uint64_t)done, &key);
        size_t f = nkeys;
        for (size_t i = 0; i < nkeys; i++) {
            if (memcmp(keys[i].k, key.k, A305302_KL) == 0) { f = i; break; }
        }
        if (f == nkeys) {
            if (nkeys >= kcap) {
                size_t nk = kcap ? kcap * 2 : 64;
                A305302_key *q = (A305302_key *)realloc(keys, nk * sizeof(A305302_key));
                if (!q) abort();
                keys = q;
                kcap = nk;
            }
            keys[nkeys++] = key;
        }
        res[done] = (unsigned)(f + 1);
        done++;
    }
    return (seq_t)res[n];
}
