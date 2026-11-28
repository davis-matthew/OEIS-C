/*
 * A117922  Inverse of A055265, assuming it is a permutation, as conjectured.
 * https://oeis.org/A117922
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A055265(k) = n; computed by generating
 *            A055265 (a(1)=1, then least unused m with m+a(n-1) prime) until
 *            n appears
 * Range:     u8 n <= 247, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static size_t *A117922_pos = NULL;   /* pos[v] = index of v in A055265, 0 if unseen */
static size_t A117922_cap = 0;
static size_t A117922_len = 0;       /* terms generated */
static size_t A117922_prev = 0;
static size_t A117922_minu = 2;

static void A117922_ensure(size_t need)
{
    if (need <= A117922_cap) return;
    size_t nc = A117922_cap ? A117922_cap : 1024;
    while (nc < need) nc *= 2;
    size_t *t = (size_t *)realloc(A117922_pos, nc * sizeof(size_t));
    if (!t) abort();
    memset(t + A117922_cap, 0, (nc - A117922_cap) * sizeof(size_t));
    A117922_pos = t;
    A117922_cap = nc;
}

static bool A117922_isprime(unsigned long long m)
{
    if (m < 2) return false;
    if (m % 2 == 0) return m == 2;
    for (unsigned long long d = 3; d * d <= m; d += 2)
        if (m % d == 0) return false;
    return true;
}

static void A117922_step(void)
{
    if (A117922_len == 0) {
        A117922_ensure(4);
        A117922_pos[1] = 1;
        A117922_len = 1;
        A117922_prev = 1;
        A117922_minu = 2;
        return;
    }
    size_t c = A117922_minu;
    for (;;) {
        A117922_ensure(c + 2);
        if (A117922_pos[c] == 0 &&
            A117922_isprime((unsigned long long)A117922_prev + c))
            break;
        c++;
    }
    A117922_len++;
    A117922_pos[c] = A117922_len;
    A117922_prev = c;
    while (1) {
        A117922_ensure(A117922_minu + 2);
        if (A117922_pos[A117922_minu] == 0) break;
        A117922_minu++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t v = (size_t)n;
    A117922_ensure(v + 2);
    if (A117922_len == 0) A117922_step();
    while (A117922_pos[v] == 0)
        A117922_step();
    return (seq_t)A117922_pos[v];
}
