/*
 * A322868  Lexicographically earliest such sequence a that a(i) = a(j) =>
 *          A278222(A048675(i)) = A278222(A048675(j)) for all i, j.
 * https://oeis.org/A322868
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of A278222(A048675(n)); A278222(m) depends
 *            only on the sorted lengths of maximal runs of 1-bits in m, so
 *            a(n) = index of first occurrence of that multiset among n' <= n
 *            (computed by sieve + incremental table)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A322868_MAXK 160

typedef struct { int len; unsigned short v[A322868_MAXK]; } A322868_key;

static unsigned *A322868_ids = 0;     /* ids[k], k=1..A322868_cur */
static size_t A322868_cur = 0;
static A322868_key *A322868_keys = 0;
static size_t A322868_nkeys = 0, A322868_capk = 0;

static int A322868_cmpdesc(const void *x, const void *y)
{
    return (int)*(const unsigned short *)y - (int)*(const unsigned short *)x;
}

static void A322868_extend(size_t target)
{
    size_t k;
    unsigned *spf = (unsigned *)calloc(target + 1, sizeof(unsigned));
    unsigned *pidx = (unsigned *)calloc(target + 1, sizeof(unsigned));
    unsigned cnt = 0;
    for (k = 2; k <= target; k++) {
        if (spf[k] == 0) {
            size_t j;
            cnt++;
            pidx[k] = cnt;
            for (j = k; j <= target; j += k) if (spf[j] == 0) spf[j] = (unsigned)k;
        }
    }
    A322868_ids = (unsigned *)realloc(A322868_ids, (target + 1) * sizeof(unsigned));
    if (A322868_cur == 0) { A322868_ids[0] = 0; }
    for (k = A322868_cur + 1; k <= target; k++) {
        size_t t = k, maxpos = 0;
        size_t pos[64]; unsigned long long ex[64]; int c = 0, i;
        while (t > 1) {
            unsigned p = spf[t]; unsigned long long e = 0;
            while (t % p == 0) { t /= p; e++; }
            pos[c] = pidx[p] - 1; ex[c] = e;
            if (pos[c] > maxpos) maxpos = pos[c];
            c++;
        }
        size_t size = maxpos + 80;
        unsigned char *bits = (unsigned char *)calloc(size, 1);
        for (i = 0; i < c; i++) {
            size_t b = pos[i];
            unsigned long long carry = ex[i];
            while (carry) {
                unsigned long long s = (unsigned long long)bits[b] + (carry & 1);
                bits[b] = (unsigned char)(s & 1);
                carry = (carry >> 1) + (s >> 1);
                b++;
            }
        }
        A322868_key key;
        key.len = 0;
        size_t b = 0;
        while (b < size) {
            if (bits[b]) {
                unsigned short r = 0;
                while (b < size && bits[b]) { r++; b++; }
                if (key.len < A322868_MAXK) key.v[key.len++] = r;
            } else b++;
        }
        free(bits);
        qsort(key.v, (size_t)key.len, sizeof(unsigned short), A322868_cmpdesc);
        size_t q; unsigned id = 0;
        for (q = 0; q < A322868_nkeys; q++) {
            if (A322868_keys[q].len == key.len &&
                memcmp(A322868_keys[q].v, key.v, (size_t)key.len * sizeof(unsigned short)) == 0) {
                id = (unsigned)(q + 1); break;
            }
        }
        if (!id) {
            if (A322868_nkeys == A322868_capk) {
                A322868_capk = A322868_capk ? A322868_capk * 2 : 64;
                A322868_keys = (A322868_key *)realloc(A322868_keys, A322868_capk * sizeof(A322868_key));
            }
            A322868_keys[A322868_nkeys++] = key;
            id = (unsigned)A322868_nkeys;
        }
        A322868_ids[k] = id;
    }
    A322868_cur = target;
    free(spf);
    free(pidx);
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N > A322868_cur) {
        size_t target = A322868_cur * 2;
        if (target < 2048) target = 2048;
        if (target < N) target = N;
        A322868_extend(target);
    }
    return (seq_t)A322868_ids[N];
}
