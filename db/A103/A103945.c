/*
 * A103945  Number of rooted dual-unicursal n-edge maps in the plane (planar
 *          with a distinguished outside face).
 * https://oeis.org/A103945
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (n+2)*A069720(n) - A103944(n), where A069720(n) =
 *            2^(n-1)*binomial(2n-1,n) and A103944 follows the recurrence with
 *            a(1)=1, a(2)=10, a(3)=93: (n-1)*b(n) = 3*(3n-4)*b(n-1) -
 *            6*(n-9)*b(n-2) - 8*(2n-5)*b(n-3) for n >= 4
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

#ifdef __cplusplus
typedef seq_t A103945_wide_t;
#else
typedef __typeof__((seq_t)0 + (__int128)0) A103945_wide_t;
#endif

static seq_t A103945_gcd4(idx_t i)
{
    if (i % 4 == 0) return (seq_t)4;
    if (i % 2 == 0) return (seq_t)2;
    return (seq_t)1;
}

/* A069720(n), a(i) = a(i-1)*4*(2i-1)/i, with the division done before the multiplication */
static seq_t A103945_A069720(idx_t n)
{
    seq_t v = 1;
    for (idx_t i = 2; i <= n; ++i) {
        seq_t g = A103945_gcd4(i);
        seq_t d = (seq_t)i / g;
        v = (v / d) * (4 / g) * ((seq_t)2 * (seq_t)i - 1);
    }
    return v;
}

/* A103944(n) via its recurrence, in the wide type */
static A103945_wide_t A103945_A103944(idx_t n)
{
    if (n == 1) return (A103945_wide_t)1;
    if (n == 2) return (A103945_wide_t)10;
    if (n == 3) return (A103945_wide_t)93;
    A103945_wide_t *t = mem_new(A103945_wide_t, n + 1);
    t[1] = 1; t[2] = 10; t[3] = 93;
    for (idx_t i = 4; i <= n; ++i) {
        A103945_wide_t x = t[i-1] * (A103945_wide_t)(3 * (3 * i - 4));
        if (i < 9) x += t[i-2] * (A103945_wide_t)(6 * (9 - i));
        else       x -= t[i-2] * (A103945_wide_t)(6 * (i - 9));
        x -= t[i-3] * (A103945_wide_t)(8 * (2 * i - 5));
        t[i] = x / (A103945_wide_t)(i - 1);
    }
    A103945_wide_t r = t[n];
    mem_free(t);
    return r;
}

seq_t a(idx_t n)
{
    seq_t A = A103945_A069720(n);
    seq_t B = (seq_t)A103945_A103944(n);
    return ((seq_t)n + 2) * A - B;
}
