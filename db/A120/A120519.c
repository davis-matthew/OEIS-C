/*
 * A120519  a(n) = min{j : A120508(j) = n}.
 * https://oeis.org/A120519
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{j : A120508(j) = n}, where A120508(1)=A120508(2)=1,
 *            A120508(j)=j-1 for 3<=j<=5, A120508(j) =
 *            A120508(j-1-A120508(j-1)) + A120508(j-2-A120508(j-2)) +
 *            A120508(j-3-A120508(j-3)) + A120508(j-4-A120508(j-4)) for j>5.
 *            Computed by extending A120508 until n first appears
 *            (first-occurrence tabl...
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A120519_v = NULL;     /* A120508 values, 1-indexed */
static uint64_t *A120519_first = NULL; /* first index where value occurs, 0 = not yet */
static size_t A120519_cap = 0;
static size_t A120519_m = 0;           /* number of computed terms */

static void A120519_ensure(size_t need)
{
    if (need < A120519_cap) return;
    size_t nc = A120519_cap ? A120519_cap : 64;
    while (nc <= need) nc *= 2;
    uint64_t *v = (uint64_t *)realloc(A120519_v, nc * sizeof(uint64_t));
    if (!v) abort();
    A120519_v = v;
    uint64_t *f = (uint64_t *)realloc(A120519_first, nc * sizeof(uint64_t));
    if (!f) abort();
    A120519_first = f;
    memset(A120519_v + A120519_cap, 0, (nc - A120519_cap) * sizeof(uint64_t));
    memset(A120519_first + A120519_cap, 0, (nc - A120519_cap) * sizeof(uint64_t));
    A120519_cap = nc;
}

seq_t a(idx_t n)
{
    size_t nn = (size_t)n;
    A120519_ensure(nn + 1);
    while (A120519_first[nn] == 0) {
        size_t j = A120519_m + 1;
        A120519_ensure(j + 1);
        uint64_t val;
        if (j <= 2) val = 1;
        else if (j <= 5) val = (uint64_t)(j - 1);
        else {
            val = 0;
            for (size_t k = 1; k <= 4; k++) {
                uint64_t p = A120519_v[j - k];
                val += A120519_v[j - k - (size_t)p];
            }
        }
        A120519_v[j] = val;
        A120519_m = j;
        A120519_ensure((size_t)val + 1);
        if (A120519_first[val] == 0) A120519_first[val] = (uint64_t)j;
    }
    return (seq_t)A120519_first[nn];
}
