/*
 * A057161  Signature-permutation of a Catalan Automorphism: rotate one step
 *          counterclockwise the triangulations of polygons encoded by
 *          A014486.
 * https://oeis.org/A057161
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, and for n>=1, a(n) = A085201(a(A072771(n)),
 *            A057548(A072772(n))): unrank the n-th Dyck word (A014486) as a
 *            list s = 1 A 0 B (car A, cdr B), map f(empty) = empty, f(1 A 0
 *            B) = f(A) . (1 B 0) [append(f(car), list(cdr))], then rank the
 *            result again
 * Range:     u8 n <= 196, u16 n <= 2055, u32 n <= 2055, u64 n <= 2055,
 *            u128 n <= 2055, big any n
 * Validated: full, pass, 2056 terms through n = 2055 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A057161_W[66][68];
static int A057161_init = 0;

static void A057161_setup(void)
{
    int r, h;
    if (A057161_init) return;
    for (r = 0; r < 66; r++)
        for (h = 0; h < 68; h++)
            A057161_W[r][h] = 0;
    A057161_W[0][0] = 1;
    for (r = 1; r < 66; r++)
        for (h = 0; h < 67; h++) {
            uint64_t v = A057161_W[r - 1][h + 1];
            if (h > 0) v += A057161_W[r - 1][h - 1];
            A057161_W[r][h] = v;
        }
    A057161_init = 1;
}

/* transform s[lo..hi) into out starting at *op:
   f(1 A 0 B) = f(A) 1 B 0 */
static void A057161_tr(const unsigned char *s, int lo, int hi,
                       unsigned char *out, int *op)
{
    int m, d, i;
    if (lo >= hi) return;
    d = 0;
    m = lo;
    for (;;) {
        d += s[m] ? 1 : -1;
        if (d == 0) break;
        m++;
    }
    /* A = s[lo+1..m), B = s[m+1..hi) */
    A057161_tr(s, lo + 1, m, out, op);
    out[(*op)++] = 1;
    for (i = m + 1; i < hi; i++) out[(*op)++] = s[i];
    out[(*op)++] = 0;
}

seq_t a(idx_t n)
{
    unsigned char s[70], t[70];
    uint64_t m, base, c, rank;
    int k, L, h, pos, op;

    A057161_setup();
    if (n == 0) return (seq_t)0;

    m = (uint64_t)n - 1;
    k = 1;
    base = 1;
    while (k < 32) {
        c = A057161_W[2 * k][0];
        if (m < c) break;
        m -= c;
        base += c;
        k++;
    }
    L = 2 * k;

    /* unrank */
    h = 0;
    for (pos = 0; pos < L; pos++) {
        int rem = L - pos - 1;
        if (h > 0) {
            uint64_t cnt = A057161_W[rem][h - 1];
            if (m < cnt) {
                s[pos] = 0;
                h--;
                continue;
            }
            m -= cnt;
        }
        s[pos] = 1;
        h++;
    }

    op = 0;
    A057161_tr(s, 0, L, t, &op);

    /* rank */
    rank = 0;
    h = 0;
    for (pos = 0; pos < L; pos++) {
        int rem = L - pos - 1;
        if (t[pos]) {
            if (h > 0) rank += A057161_W[rem][h - 1];
            h++;
        } else {
            h--;
        }
    }
    return (seq_t)(base + rank);
}
