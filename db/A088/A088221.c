/*
 * A088221  Coefficient of x^n in g.f.^n is A000698(n+1).
 * https://oeis.org/A088221
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n-1} (4*j-1)*A000699(j)*A000699(n-j), a(0)=1,
 *            a(1)=2
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 251 terms through n = 250 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A000699_cache = NULL;
static idx_t A000699_cap = 0;
static idx_t A000699_len = 0;

static seq_t A000699_a(idx_t n) {
    if (A000699_cache == NULL) {
        A000699_cap = 16;
        A000699_cache = mem_new(seq_t, A000699_cap);
        A000699_cache[0] = 1;
        A000699_cache[1] = 1;
        A000699_len = 2;
    }
    while (A000699_len <= n) {
        if (A000699_len >= A000699_cap) {
            A000699_cap *= 2;
            seq_t *nc = mem_new(seq_t, A000699_cap);
            mem_copy(nc, A000699_cache, A000699_len * sizeof(seq_t));
            mem_free(A000699_cache);
            A000699_cache = nc;
        }
        idx_t k = A000699_len;
        seq_t sum = 0;
        for (idx_t i = 1; i < k; i++) {
            sum = sum + A000699_cache[i] * A000699_cache[k - i];
        }
        A000699_cache[k] = ((seq_t)(k - 1)) * sum;
        A000699_len++;
    }
    return A000699_cache[n];
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    if (n == 1) return 2;
    A000699_a(n);
    seq_t s = 0;
    for (idx_t j = 1; j < n; j++) {
        s = s + ((seq_t)(4 * j - 1)) * A000699_cache[j] * A000699_cache[n - j];
    }
    return s;
}
