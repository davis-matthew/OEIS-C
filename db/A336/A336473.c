/*
 * A336473  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A278222(i) = A278222(j) and A329697(i) = A329697(j), for all i,
 *          j >= 1.
 * https://oeis.org/A336473
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A278222(n), A329697(n)]; computed by a sieve plus hashing of
 *            (prime signature, iteration count) pairs, numbering classes by
 *            first occurrence
 * Range:     u8 n <= 2422, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char sig[64];
    unsigned c;
} A336473_key;

static unsigned *A336473_res = 0;
static idx_t A336473_N = 0;

static void A336473_sig(uint64_t n, unsigned char *out)
{
    int e[72];
    int v[72];
    int i, j, cnt = 0, idx = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    uint64_t m = n;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
    }
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    memset(out, 0, 64);
    for (i = 0; i < cnt && i < 64; i++) out[i] = (unsigned char)(v[i] > 255 ? 255 : v[i]);
}

static void A336473_build(size_t lim)
{
    size_t i, j;
    uint32_t *lpf = (uint32_t *)calloc(lim + 1, sizeof(uint32_t));
    unsigned *cc = (unsigned *)calloc(lim + 1, sizeof(unsigned));
    A336473_key *keys = (A336473_key *)calloc(lim + 1, sizeof(A336473_key));
    unsigned *res = (unsigned *)calloc(lim + 1, sizeof(unsigned));
    size_t hs = 1;
    while (hs < 2 * (lim + 1)) hs <<= 1;
    size_t *tab = (size_t *)calloc(hs, sizeof(size_t)); /* stores index+... 0 = empty */
    for (i = 2; i <= lim; i++) {
        if (lpf[i] == 0) {
            for (j = i; j <= lim; j += i) lpf[j] = (uint32_t)i;
        }
    }
    unsigned next_id = 0;
    for (i = 1; i <= lim; i++) {
        if ((i & (i - 1)) == 0) cc[i] = 0;
        else cc[i] = 1 + cc[i - i / lpf[i]];
        A336473_sig(i, keys[i].sig);
        keys[i].c = cc[i];
        uint64_t h = 1469598103934665603ULL;
        for (j = 0; j < 64; j++) { h ^= keys[i].sig[j]; h *= 1099511628211ULL; }
        h ^= keys[i].c; h *= 1099511628211ULL;
        h ^= h >> 29;
        size_t p = (size_t)(h & (hs - 1));
        for (;;) {
            if (tab[p] == 0) {
                tab[p] = i;
                res[i] = ++next_id;
                break;
            }
            size_t k = tab[p];
            if (keys[k].c == keys[i].c && memcmp(keys[k].sig, keys[i].sig, 64) == 0) {
                res[i] = res[k];
                break;
            }
            p = (p + 1) & (hs - 1);
        }
    }
    free(lpf); free(cc); free(keys); free(tab);
    if (A336473_res) free(A336473_res);
    A336473_res = res;
    A336473_N = (idx_t)lim;
}

seq_t a(idx_t n)
{
    if (n > A336473_N) {
        idx_t lim = A336473_N * 2;
        if (lim < n) lim = n;
        if (lim < 1024) lim = 1024;
        A336473_build((size_t)lim);
    }
    return (seq_t)A336473_res[n];
}
