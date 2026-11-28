/*
 * A324345  Lexicographically earliest positive sequence such that a(i) = a(j)
 *          => A005811(i) = A005811(j) and A278222(i) = A278222(j), for all i,
 *          j >= 0.
 * https://oeis.org/A324345
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A005811(n), A278222(n)]; computed by assigning labels in order
 *            of first appearance of the key (number of binary runs of n,
 *            sorted multiset of 1-run lengths of n)
 * Range:     u8 n <= 11197, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned runs;
    unsigned len;
    uint8_t lens[64];
} A324345_Key;

static uint32_t *A324345_cache = NULL;
static size_t A324345_cap = 0;
static uint64_t A324345_next = 0;      /* next index to generate */
static A324345_Key *A324345_keys = NULL;
static size_t A324345_kcnt = 0, A324345_kcap = 0;

static void A324345_make_key(uint64_t n, A324345_Key *k)
{
    uint64_t g = n ^ (n >> 1);
    unsigned r = 0;
    while (g) { r += (unsigned)(g & 1); g >>= 1; }
    k->runs = r;
    k->len = 0;
    memset(k->lens, 0, sizeof(k->lens));
    uint64_t m = n;
    while (m) {
        while ((m & 1ULL) == 0) m >>= 1;
        unsigned c = 0;
        while (m & 1ULL) { c++; m >>= 1; }
        k->lens[k->len++] = (uint8_t)c;
    }
    for (unsigned i = 1; i < k->len; i++) {
        uint8_t v = k->lens[i];
        unsigned j = i;
        while (j > 0 && k->lens[j - 1] > v) { k->lens[j] = k->lens[j - 1]; j--; }
        k->lens[j] = v;
    }
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N >= A324345_next) {
        if (N >= A324345_cap) {
            size_t nc = A324345_cap ? A324345_cap : 64;
            while (nc <= N) nc <<= 1;
            uint32_t *t = (uint32_t *)realloc(A324345_cache, nc * sizeof(uint32_t));
            if (!t) abort();
            A324345_cache = t;
            A324345_cap = nc;
        }
        for (uint64_t i = A324345_next; i <= N; i++) {
            A324345_Key k;
            A324345_make_key(i, &k);
            uint32_t label = 0;
            for (size_t j = 0; j < A324345_kcnt; j++) {
                A324345_Key *q = &A324345_keys[j];
                if (q->runs == k.runs && q->len == k.len &&
                    memcmp(q->lens, k.lens, k.len) == 0) {
                    label = (uint32_t)(j + 1);
                    break;
                }
            }
            if (!label) {
                if (A324345_kcnt == A324345_kcap) {
                    size_t nc = A324345_kcap ? A324345_kcap * 2 : 64;
                    A324345_Key *t = (A324345_Key *)realloc(A324345_keys, nc * sizeof(A324345_Key));
                    if (!t) abort();
                    A324345_keys = t;
                    A324345_kcap = nc;
                }
                A324345_keys[A324345_kcnt++] = k;
                label = (uint32_t)A324345_kcnt;
            }
            A324345_cache[i] = label;
        }
        A324345_next = N + 1;
    }
    return (seq_t)A324345_cache[N];
}
