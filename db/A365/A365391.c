/*
 * A365391  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A336158(i) = A336158(j) and A365425(i) = A365425(j) for all i,
 *          j >= 1.
 * https://oeis.org/A365391
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of [A336158(n),
 *            A365425(n)]; computed by scanning m=1..n and numbering distinct
 *            pairs of prime signatures in order of first appearance (A336158
 *            and A365425 compared via sorted exponent lists)
 * Range:     u8 n <= 2080, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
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

typedef struct {
    unsigned char e1[17];
    unsigned char e2[66];
} A365391_key;

static A365391_key *A365391_keys = NULL;
static size_t A365391_nk = 0, A365391_capk = 0;
static idx_t *A365391_ids = NULL;
static idx_t A365391_done = 0, A365391_cap = 0;

static void A365391_sortdesc(unsigned char *v, int cnt)
{
    for (int i = 1; i < cnt; i++) {
        unsigned char x = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
}

static void A365391_make(idx_t m, A365391_key *k)
{
    memset(k, 0, sizeof(*k));
    /* odd part exponents */
    uint64_t o = (uint64_t)m;
    while ((o & 1) == 0) o >>= 1;
    int c1 = 0;
    for (uint64_t p = 3; p * p <= o; p += 2) {
        if (o % p == 0) {
            int e = 0;
            while (o % p == 0) { o /= p; e++; }
            k->e1[c1++] = (unsigned char)e;
        }
    }
    if (o > 1) k->e1[c1++] = 1;
    A365391_sortdesc(k->e1, c1);

    /* exponents from binary gaps */
    unsigned char ex[70];
    int r = 0;
    uint64_t prev = 0, cur = 0;
    uint64_t t = (uint64_t)m;
    while (t) {
        cur++;
        if (t & 1) {
            r++;
            if (r >= 2) ex[r] = (unsigned char)(cur - prev - 1);
            prev = cur;
        }
        t >>= 1;
    }
    if (r >= 2) {
        ex[r] = (unsigned char)(ex[r] + 1);
        int c2 = 0;
        for (int i = 2; i <= r; i++)
            if (ex[i] > 0) k->e2[c2++] = ex[i];
        A365391_sortdesc(k->e2, c2);
    }
}

seq_t a(idx_t n)
{
    if (n > A365391_done) {
        if (n > A365391_cap) {
            idx_t nc = A365391_cap ? A365391_cap : 1024;
            while (nc < n) nc *= 2;
            A365391_ids = (idx_t *)realloc(A365391_ids, (size_t)(nc + 1) * sizeof(idx_t));
            A365391_cap = nc;
        }
        for (idx_t m = A365391_done + 1; m <= n; m++) {
            A365391_key k;
            A365391_make(m, &k);
            size_t f = A365391_nk;
            for (size_t i = 0; i < A365391_nk; i++) {
                if (memcmp(&A365391_keys[i], &k, sizeof(k)) == 0) { f = i; break; }
            }
            if (f == A365391_nk) {
                if (A365391_nk == A365391_capk) {
                    A365391_capk = A365391_capk ? A365391_capk * 2 : 256;
                    A365391_keys = (A365391_key *)realloc(A365391_keys, A365391_capk * sizeof(A365391_key));
                }
                A365391_keys[A365391_nk++] = k;
            }
            A365391_ids[m] = (idx_t)(f + 1);
        }
        A365391_done = n;
    }
    return (seq_t)A365391_ids[n];
}
