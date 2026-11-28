/*
 * A358668  a(n) is the least m such that A359194^k(m) = n for some k >= 0
 *          (where A359194^k denotes the k-th iterate of A359194).
 * https://oeis.org/A358668
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least m >= 0 whose orbit under x -> A359194(x) (the binary
 *            complement of 3x) contains n; orbits followed in multiword
 *            integers with Floyd's cycle check
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>

/* Orbits grow far past 64 bits before reaching n (from 50, 76 is reached
   after 5418 steps through numbers of up to 169 bits), so x is kept as an
   array of 32-bit limbs. f(x) = complement of 3x within its bit length
   (f(0) = 1). Orbits are followed with Floyd's cycle check. (The old code
   used 64-bit values and gave a(76) = 76; it is 50.) */
#define A358668_L 512                       /* 16384 bits: the orbit of 821 reaches 3101 bits
                                               before 2725, after 3180912 steps */
typedef struct { uint32_t w[A358668_L]; int n; } A358668_big;

static void A358668_set(A358668_big *x, uint64_t v)
{
    memset(x, 0, sizeof *x);
    x->w[0] = (uint32_t)v; x->w[1] = (uint32_t)(v >> 32);
    x->n = x->w[1] ? 2 : (x->w[0] ? 1 : 0);
}

static int A358668_f(A358668_big *x)        /* 0 if it no longer fits */
{
    uint64_t c = 0;
    int i, top;
    if (x->n == 0) { A358668_set(x, 1); return 1; }
    for (i = 0; i < x->n; i++) { uint64_t v = (uint64_t)x->w[i] * 3 + c; x->w[i] = (uint32_t)v; c = v >> 32; }
    if (c) { if (x->n == A358668_L) return 0; x->w[x->n++] = (uint32_t)c; }
    top = 31;
    while (!(x->w[x->n - 1] >> top & 1)) top--;
    for (i = 0; i < x->n - 1; i++) x->w[i] = ~x->w[i];
    x->w[x->n - 1] = ~x->w[x->n - 1] & (uint32_t)(top == 31 ? 0xFFFFFFFFu : ((1u << (top + 1)) - 1));
    while (x->n > 0 && x->w[x->n - 1] == 0) x->n--;
    return 1;
}

static int A358668_eq(const A358668_big *a, const A358668_big *b)
{
    return a->n == b->n && memcmp(a->w, b->w, (size_t)a->n * sizeof(uint32_t)) == 0;
}

/* one pass over m = 0, 1, 2, ...: every value <= N met on the orbit of m
   gets first[v] = m if unset; a(n) = first[n], ready once m reaches it
   (at the latest m = n). The table grows (and the pass restarts) for
   larger n. */
#include <stdlib.h>
static uint64_t *A358668_first = NULL;     /* first m + 1, 0 = not yet */
static uint64_t A358668_N = 0, A358668_m = 0;

static void A358668_note(const A358668_big *x, uint64_t m)
{
    uint64_t v;
    if (x->n > 2) return;
    v = (uint64_t)x->w[0] | ((uint64_t)x->w[1] << 32);
    if (v <= A358668_N && A358668_first[v] == 0) A358668_first[v] = m + 1;
}

static void A358668_orbit(uint64_t m)
{
    A358668_big x, slow;
    unsigned long steps = 0;
    A358668_set(&x, m); A358668_set(&slow, m);
    for (;;) {
        A358668_note(&x, m);
        if (!A358668_f(&x)) return;
        if (++steps % 2 == 0) A358668_f(&slow);
        if (A358668_eq(&x, &slow)) {              /* in the cycle: one lap */
            A358668_big y = x;
            do { A358668_note(&y, m); A358668_f(&y); } while (!A358668_eq(&y, &x));
            return;
        }
    }
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N > A358668_N || !A358668_first) {
        uint64_t L = A358668_N ? A358668_N : 1024;
        while (L < N) L *= 2;
        free(A358668_first);
        A358668_first = (uint64_t *)calloc(L + 1, sizeof(uint64_t));
        if (!A358668_first) exit(EXIT_FAILURE);
        A358668_N = L; A358668_m = 0;
    }
    while (A358668_first[N] == 0) A358668_orbit(A358668_m++);
    return (seq_t)(A358668_first[N] - 1);
}
