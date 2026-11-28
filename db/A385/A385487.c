/*
 * A385487  Records in A385485.
 * https://oeis.org/A385487
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = A385485(A385486(n)); computed by a search over structured
 *            candidates n = c*(2^m-1) (plus brute force n <= 4096), keeping
 *            the records of the least k such that k*n is not binary Niven
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 20, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: full, pass, 27 terms through n = 27 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 R_u128;

typedef struct {
    uint64_t n;
    uint64_t v;
} R_entry;

static bool R_niven(R_u128 P) {
    uint64_t lo = (uint64_t)P;
    uint64_t hi = (uint64_t)(P >> 64);
    unsigned pc = (unsigned)__builtin_popcountll(lo) + (unsigned)__builtin_popcountll(hi);
    if (pc == 0) return false;
    return (P % pc) == 0;
}

static uint64_t R_val(uint64_t n, uint64_t jstart) {
    uint64_t j = jstart;
    while (R_niven((R_u128)j * n)) ++j;
    return j;
}

static uint64_t R_gcd(uint64_t x, uint64_t y) {
    while (y) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static int R_cmp(const void *p, const void *q) {
    const R_entry *x = (const R_entry *)p;
    const R_entry *y = (const R_entry *)q;
    if (x->n < y->n) return -1;
    if (x->n > y->n) return 1;
    return 0;
}

static uint64_t *R_recv = NULL;
static size_t R_nrec = 0;

static void R_push(R_entry **arr, size_t *cnt, size_t *cap, uint64_t n, uint64_t v) {
    if (*cnt == *cap) {
        size_t nc = (*cap) ? (*cap) * 2 : 1024;
        *arr = (R_entry *)realloc(*arr, nc * sizeof(R_entry));
        *cap = nc;
    }
    (*arr)[*cnt].n = n;
    (*arr)[*cnt].v = v;
    ++(*cnt);
}

static void R_build(void) {
    R_entry *arr = NULL;
    size_t cnt = 0, cap = 0;
    const uint64_t LIMIT = (uint64_t)1 << 62;
    const uint64_t BRUTE = 4096;
    uint64_t n;
    int m;

    for (n = 1; n <= BRUTE; ++n)
        R_push(&arr, &cnt, &cap, n, R_val(n, 1));

    for (m = 1; m <= 46; ++m) {
        uint64_t M = ((uint64_t)1 << m) - 1;
        uint64_t g = R_gcd((uint64_t)m, M % (uint64_t)m);
        uint64_t d = (uint64_t)m / g;
        uint64_t s;
        for (s = 1; s <= 15; s += 2) {
            int b;
            for (b = 0; b <= 40; ++b) {
                uint64_t c = (d * s) << b;
                int a;
                R_u128 J;
                if (c > ((uint64_t)1 << m)) break;
                if (c > LIMIT / M) break;
                n = c * M;
                a = __builtin_ctzll(c);
                J = ((((R_u128)1) << (m + a)) - 1) / c + 1;
                R_push(&arr, &cnt, &cap, n, R_val(n, (uint64_t)J));
            }
        }
    }

    qsort(arr, cnt, sizeof(R_entry), R_cmp);

    {
        size_t i;
        uint64_t best = 0;
        R_recv = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        R_nrec = 0;
        for (i = 0; i < cnt; ++i) {
            if (arr[i].v > best) {
                best = arr[i].v;
                R_recv[R_nrec++] = arr[i].v;
            }
        }
    }
    free(arr);
}

seq_t a(idx_t n) {
    if (R_recv == NULL) R_build();
    if (n < 1 || n > (idx_t)R_nrec) return (seq_t)0;
    return (seq_t)R_recv[n - 1];
}
