/*
 * A140138  Numbers n such that A140080(n) = 2.
 * https://oeis.org/A140138
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m (increasing) with A140080(m) = 2.
 *            A140080(m) depends only on (a,b) = counts of set bits of m at
 *            even/odd positions: it is a+b - max{x+y : x<=a, y<=b, x==y mod
 *            3}. Computed by unranking via binomial-count of completions
 * Range:     u8 n <= 12, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A140138_W 130

static seq_t *A140138_C = 0;

static bool A140138_good(int a, int b)
{
    int best = 0;
    int m1 = ((b - a) % 3 + 3) % 3;
    int y = b - m1;
    if (y >= 0 && a + y > best) best = a + y;
    int m2 = ((a - b) % 3 + 3) % 3;
    int x = a - m2;
    if (x >= 0 && x + b > best) best = x + b;
    return (a + b - best) == 2;
}

static seq_t A140138_comp(int E, int O, int a, int b)
{
    seq_t s = 0;
    for (int i = 0; i <= E; i++)
        for (int j = 0; j <= O; j++)
            if (A140138_good(a + i, b + j))
                s += A140138_C[E * A140138_W + i] * A140138_C[O * A140138_W + j];
    return s;
}

seq_t a(idx_t n)
{
    if (!A140138_C) {
        A140138_C = mem_new(seq_t, A140138_W * A140138_W);
        for (int i = 0; i < A140138_W; i++) {
            A140138_C[i * A140138_W] = 1;
            for (int j = 1; j <= i; j++)
                A140138_C[i * A140138_W + j] =
                    A140138_C[(i - 1) * A140138_W + j - 1] +
                    (j <= i - 1 ? A140138_C[(i - 1) * A140138_W + j] : (seq_t)0);
        }
    }
    seq_t k = (seq_t)n;
    int L = 1;
    int a0 = 0, b0 = 0;
    for (; L < 128; L++) {
        int p = L - 1;
        int ca = (p % 2 == 0) ? 1 : 0;
        int cb = 1 - ca;
        seq_t cnt = A140138_comp((p + 1) / 2, p / 2, ca, cb);
        if (k <= cnt) { a0 = ca; b0 = cb; break; }
        k -= cnt;
    }
    seq_t r = 1;
    r <<= (L - 1);
    int ea = a0, eb = b0;
    for (int p = L - 2; p >= 0; p--) {
        seq_t c0 = A140138_comp((p + 1) / 2, p / 2, ea, eb);
        if (k <= c0) continue;
        k -= c0;
        seq_t bit = 1;
        bit <<= p;
        r |= bit;
        if (p % 2 == 0) ea++; else eb++;
    }
    return r;
}
