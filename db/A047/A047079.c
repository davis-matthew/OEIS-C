/*
 * A047079  a(n) = Sum_{i=0..floor(n/2)} A047072(i, n-2*i).
 * https://oeis.org/A047079
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..floor(n/2)} A047072(i, n-2*i), where *
 *            A047072(0,0) = 1, A047072(h,h) = 2*B(h,h-1) for h > 0, and *
 *            A047072(h,k) = B(max(h,k), min(h,k)) for h != k. B(p,q) counts
 *            the * ballot paths that stay strictly below the diagonal: *
 *            B(p,0) = 1, B(p,q) = B(p-1,q) [if q < p-1] + B(p,q-1) for...
 * Range:     u8 n <= 14, u16 n <= 26, u32 n <= 49, u64 n <= 95, u128 n <= 188,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A047079_tab = 0;   /* triangle: row p (p>=1), q = 0..p-1 */
static idx_t  A047079_maxp = 0;  /* rows 1..maxp computed */

static idx_t A047079_idx(idx_t p, idx_t q)
{
    return p * (p - 1) / 2 + q;
}

static void A047079_grow(idx_t P)
{
    if (P <= A047079_maxp) return;
    idx_t total = P * (P + 1) / 2;
    if (A047079_tab == 0)
        A047079_tab = mem_new(seq_t, total);
    else
        A047079_tab = mem_resize(seq_t, A047079_tab, total);
    for (idx_t p = A047079_maxp + 1; p <= P; ++p) {
        for (idx_t q = 0; q < p; ++q) {
            seq_t v = 0;
            if (q == 0) {
                v = 1;
            } else {
                v = A047079_tab[A047079_idx(p, q - 1)];
                if (q < p - 1)
                    v += A047079_tab[A047079_idx(p - 1, q)];
            }
            A047079_tab[A047079_idx(p, q)] = v;
        }
    }
    A047079_maxp = P;
}

static seq_t A047079_B(idx_t p, idx_t q)
{
    return A047079_tab[A047079_idx(p, q)];
}

seq_t a(idx_t n)
{
    if (n >= 1) A047079_grow(n);
    seq_t total = 0;
    for (idx_t h = 0; 2 * h <= n; ++h) {
        idx_t k = n - 2 * h;
        if (h == 0 && k == 0) { total += 1; continue; }
        if (h == k) {
            seq_t b = A047079_B(h, h - 1);
            total += b;
            total += b;
            continue;
        }
        idx_t hi = (h > k) ? h : k;
        idx_t lo = (h < k) ? h : k;
        total += A047079_B(hi, lo);
    }
    return total;
}
