/*
 * A258330  Inverse permutation to A258329.
 * https://oeis.org/A258330
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k with A258188(k) = 7n, A258188(k) the least unused
 *            multiple of 7 ending with the digits of k; generated in order
 * Range:     u8 n <= 42, u16 n <= 9999, u32 n <= 9999, u64 n <= 9999,
 *            u128 n <= 9999, big any n
 * Validated: full, pass, 9999 terms through n = 9999 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* A258188(k) = least multiple of 7 not used earlier that ends with the digits
   of k: the candidates are k + j 10^d (d = digits of k), j = 0, 1, ...;
   A258329 = A258188/7 and a(n) = the k with A258329(k) = n. The sequence is
   generated in order until n has appeared. (The old code used a guessed
   closed form that fails from a(102) on.) */
static unsigned char *A258330_used = NULL;   /* by m/7 */
static uint64_t *A258330_inv = NULL;         /* by m/7: the k, 0 = not yet */
static uint64_t A258330_cap = 0, A258330_k = 0;

static void A258330_grow(uint64_t need)
{
    uint64_t c = A258330_cap ? A258330_cap : 1 << 16;
    while (c <= need) c *= 2;
    A258330_used = (unsigned char *)realloc(A258330_used, c);
    A258330_inv = (uint64_t *)realloc(A258330_inv, c * sizeof(uint64_t));
    if (!A258330_used || !A258330_inv) exit(EXIT_FAILURE);
    memset(A258330_used + A258330_cap, 0, c - A258330_cap);
    memset(A258330_inv + A258330_cap, 0, (c - A258330_cap) * sizeof(uint64_t));
    A258330_cap = c;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N < 1) return (seq_t)0;
    if (N >= A258330_cap) A258330_grow(N);
    while (A258330_inv[N] == 0) {
        uint64_t k = ++A258330_k, P = 1, x = k, m;
        while (x) { P *= 10; x /= 10; }
        for (m = k; ; m += P) {
            if (m % 7) continue;
            if (m / 7 >= A258330_cap) A258330_grow(m / 7);
            if (!A258330_used[m / 7]) break;
        }
        A258330_used[m / 7] = 1;
        A258330_inv[m / 7] = k;
    }
    return (seq_t)A258330_inv[N];
}
