/*
 * A180621  Partial sums of A180620.
 * https://oeis.org/A180621
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = Sum_{k=1..n} A180620(k), where A180620 lists the odd legs
 *            of primitive Pythagorean triples ordered by hypotenuse, then
 *            even leg (found by enumerating Euclid triples with c <= C,
 *            doubling C until n triples are found, then sorting)
 * Range:     u8 n <= 11, u16 n <= 35, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint64_t c, b, o;
} A180621_tri;

static int A180621_cmp(const void *x, const void *y)
{
    const A180621_tri *s = (const A180621_tri *)x;
    const A180621_tri *t = (const A180621_tri *)y;
    if (s->c != t->c) return s->c < t->c ? -1 : 1;
    if (s->b != t->b) return s->b < t->b ? -1 : 1;
    return 0;
}

static uint64_t A180621_g(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t C = 64;
    for (;;) {
        size_t cap = (size_t)(C / 4 + 16), cnt = 0;
        A180621_tri *tr = (A180621_tri *)malloc(cap * sizeof(A180621_tri));
        if (!tr) return 0;
        for (uint64_t p = 2; p * p + 1 <= C; ++p) {
            for (uint64_t q = 1; q < p; ++q) {
                uint64_t c = p * p + q * q;
                if (c > C) break;
                if (((p - q) & 1u) == 0) continue;
                if (A180621_g(p, q) != 1) continue;
                if (cnt == cap) {
                    cap *= 2;
                    tr = (A180621_tri *)realloc(tr, cap * sizeof(A180621_tri));
                    if (!tr) return 0;
                }
                tr[cnt].c = c;
                tr[cnt].b = 2 * p * q;
                tr[cnt].o = p * p - q * q;
                ++cnt;
            }
        }
        if ((uint64_t)cnt >= (uint64_t)n) {
            qsort(tr, cnt, sizeof(A180621_tri), A180621_cmp);
            seq_t s = 0;
            for (uint64_t i = 0; i < (uint64_t)n; ++i) s += (seq_t)tr[i].o;
            free(tr);
            return s;
        }
        free(tr);
        C *= 2;
    }
}
