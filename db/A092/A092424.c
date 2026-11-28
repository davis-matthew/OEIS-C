/*
 * A092424  Antidiagonal sums of triangle A092422, which is generated from the
 *          even-numbered Fibonacci polynomials (A011973).
 * https://oeis.org/A092424
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), where T(n,0)=1 and T(n,k)
 *            = Sum_{j=0..min(k,n-k)} C(k+j,k-j)*T(n-k,j) (A092422)
 * Range:     u8 n <= 10, u16 n <= 19, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

static seq_t *A092424_tri = NULL;
static idx_t A092424_cap = 0;
static idx_t A092424_rows = 0; /* rows 0..A092424_rows-1 computed */

static void A092424_ensure(idx_t need)
{
    if (need < A092424_rows) return;
    idx_t new_size = (need + 1) * (need + 2) / 2;
    if (!A092424_tri) {
        A092424_tri = mem_new(seq_t, new_size);
    } else if (new_size > A092424_cap) {
        A092424_tri = mem_resize(seq_t, A092424_tri, new_size);
    }
    if (!A092424_tri) exit(1);
    A092424_cap = new_size;
    for (idx_t i = A092424_rows; i <= need; ++i) {
        idx_t base = i * (i + 1) / 2;
        A092424_tri[base] = 1;
        for (idx_t k = 1; k <= i; ++k) {
            idx_t lim = (k < i - k) ? k : (i - k);
            idx_t pb = (i - k) * (i - k + 1) / 2;
            seq_t sum = 0;
            for (idx_t j = 0; j <= lim; ++j)
                sum += binomial(k + j, k - j) * A092424_tri[pb + j];
            A092424_tri[base + k] = sum;
        }
    }
    A092424_rows = need + 1;
}

seq_t a(idx_t n)
{
    A092424_ensure(n);
    seq_t s = 0;
    for (idx_t k = 0; 2 * k <= n; ++k) {
        idx_t r = n - k;
        s += A092424_tri[r * (r + 1) / 2 + k];
    }
    return s;
}
