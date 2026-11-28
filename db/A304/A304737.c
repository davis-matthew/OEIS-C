/*
 * A304737  Restricted growth sequence transform of A278222(A064413(n)).
 * https://oeis.org/A304737
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of
 *            A278222(A064413(n)); computed by generating the EKG sequence,
 *            taking the multiset of 1-run lengths of each term in binary, and
 *            labeling multisets by first occurrence
 * Range:     u8 n <= 41666, u16 n <= 65539, u32 n <= 65539, u64 n <= 65539,
 *            u128 n <= 65539, big any n
 * Validated: full, pass, 65539 terms through n = 65539 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int len;
    uint8_t lens[64];
    uint32_t label;
} A304737_Key;

static uint8_t  *A304737_used = NULL;
static uint64_t *A304737_ptr = NULL;
static size_t    A304737_cap = 0;
static uint32_t *A304737_lab = NULL;
static size_t    A304737_labcap = 0;
static size_t    A304737_N = 0;
static uint64_t  A304737_last = 0;
static A304737_Key *A304737_keys = NULL;
static size_t    A304737_kc = 0, A304737_kcap = 0;

static void A304737_ensure(size_t v)
{
    if (v < A304737_cap) return;
    size_t nc = A304737_cap ? A304737_cap : 1024;
    while (nc <= v) nc <<= 1;
    A304737_used = (uint8_t *)realloc(A304737_used, nc);
    A304737_ptr = (uint64_t *)realloc(A304737_ptr, nc * sizeof(uint64_t));
    if (!A304737_used || !A304737_ptr) abort();
    memset(A304737_used + A304737_cap, 0, nc - A304737_cap);
    memset(A304737_ptr + A304737_cap, 0, (nc - A304737_cap) * sizeof(uint64_t));
    A304737_cap = nc;
}

static uint32_t A304737_label_of(uint64_t m)
{
    uint8_t t[64];
    int len = 0, i, j;
    while (m) {
        while ((m & 1) == 0) m >>= 1;
        int c = 0;
        while (m & 1) { c++; m >>= 1; }
        t[len++] = (uint8_t)c;
    }
    for (i = 1; i < len; i++) {
        uint8_t v = t[i];
        j = i;
        while (j > 0 && t[j - 1] > v) { t[j] = t[j - 1]; j--; }
        t[j] = v;
    }
    for (size_t k = 0; k < A304737_kc; k++) {
        if (A304737_keys[k].len == len && memcmp(A304737_keys[k].lens, t, len) == 0)
            return A304737_keys[k].label;
    }
    if (A304737_kc == A304737_kcap) {
        A304737_kcap = A304737_kcap ? A304737_kcap * 2 : 64;
        A304737_keys = (A304737_Key *)realloc(A304737_keys, A304737_kcap * sizeof(A304737_Key));
        if (!A304737_keys) abort();
    }
    A304737_Key *kp = &A304737_keys[A304737_kc];
    kp->len = len;
    memcpy(kp->lens, t, len);
    kp->label = (uint32_t)(A304737_kc + 1);
    A304737_kc++;
    return kp->label;
}

static void A304737_push(uint64_t b)
{
    if (A304737_N + 1 >= A304737_labcap) {
        A304737_labcap = A304737_labcap ? A304737_labcap * 2 : 1024;
        A304737_lab = (uint32_t *)realloc(A304737_lab, A304737_labcap * sizeof(uint32_t));
        if (!A304737_lab) abort();
    }
    A304737_N++;
    A304737_lab[A304737_N] = A304737_label_of(b);
    A304737_last = b;
}

static void A304737_next(void)
{
    uint64_t x = A304737_last, best = 0;
    uint64_t p;
    for (p = 2; p * p <= x || x > 1; p++) {
        if (p * p > x) p = x;
        if (x % p) continue;
        while (x % p == 0) x /= p;
        A304737_ensure((size_t)p + 1);
        uint64_t c = A304737_ptr[p] ? A304737_ptr[p] : p;
        for (;;) {
            A304737_ensure((size_t)c + 1);
            if (!A304737_used[c]) break;
            c += p;
        }
        A304737_ptr[p] = c;
        if (best == 0 || c < best) best = c;
        if (x == 1) break;
    }
    A304737_ensure((size_t)best + 1);
    A304737_used[best] = 1;
    A304737_push(best);
}

seq_t a(idx_t n)
{
    if (A304737_N == 0) {
        A304737_ensure(16);
        A304737_used[1] = 1;
        A304737_push(1);
        A304737_used[2] = 1;
        A304737_push(2);
    }
    while (A304737_N < (size_t)n) A304737_next();
    return (seq_t)A304737_lab[(size_t)n];
}
