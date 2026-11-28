/*
 * A340381  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A278222(A304759(i)) = A278222(A304759(j)), for all i, j >= 1.
 * https://oeis.org/A340381
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth labeling of k(n) = A278222(A304759(n)):
 *            a(n) = a(j) for the least j with k(j) = k(n), otherwise one more
 *            than the maximum of a(1..n-1) (first-occurrence numbering); k is
 *            compared via its prime signature
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

#define A340381_SL 96

/* signature (sorted desc exponents, zero terminated) of A005940(A304759(n)+1) */
static void A340381_sig(uint64_t n, unsigned char *sig)
{
    unsigned __int128 prod = 1;
    if (n > 1) {
        uint64_t primes[64];
        uint64_t exps[64];
        size_t cnt = 0;
        factor_u64(n, primes, exps, &cnt);
        for (size_t i = 0; i < cnt; ++i) {
            uint64_t np = next_prime(primes[i]);
            for (uint64_t k = 0; k < exps[i]; ++k)
                prod = prod * (unsigned __int128)np;
        }
    }
    unsigned __int128 t = (prod + 1) / 2;
    unsigned __int128 m = 0;
    int pos = 0;
    while (t != 0) {
        if ((t % 3) == 1)
            m |= ((unsigned __int128)1) << pos;
        t /= 3;
        pos++;
    }
    int e[200];
    int i, j, cnt = 0, idx = 0;
    for (i = 0; i < 200; i++) e[i] = 0;
    while (m > 0) {
        if (m & 1) {
            e[idx]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            idx++;
        }
    }
    int v[200];
    for (i = 0; i < 200; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    memset(sig, 0, A340381_SL);
    for (i = 0; i < cnt && i < A340381_SL - 1; i++) sig[i] = (unsigned char)v[i];
}

seq_t a(idx_t n)
{
    static uint64_t *labels = NULL;
    static size_t done = 0, cap = 0;
    static unsigned char *classes = NULL;
    static size_t ncls = 0, ccap = 0;

    if ((size_t)n > cap) {
        size_t nc = cap ? cap : 1024;
        while (nc < (size_t)n) nc *= 2;
        labels = (uint64_t *)realloc(labels, nc * sizeof(uint64_t));
        cap = nc;
    }
    while (done < (size_t)n) {
        unsigned char sig[A340381_SL];
        uint64_t i = (uint64_t)done + 1;
        A340381_sig(i, sig);
        size_t c;
        for (c = 0; c < ncls; c++)
            if (memcmp(classes + c * A340381_SL, sig, A340381_SL) == 0) break;
        if (c == ncls) {
            if (ncls >= ccap) {
                ccap = ccap ? ccap * 2 : 256;
                classes = (unsigned char *)realloc(classes, ccap * A340381_SL);
            }
            memcpy(classes + ncls * A340381_SL, sig, A340381_SL);
            ncls++;
        }
        labels[done] = (uint64_t)c + 1;
        done++;
    }
    return (seq_t)labels[(size_t)n - 1];
}
