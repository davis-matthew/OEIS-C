/*
 * A024950  a(n) = s(n+3)/4, where s is A024949.
 * https://oeis.org/A024950
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(n+3)/4 with s = A024949; equivalently, with b(0) = 1:
 *            a(n) = a(n-1) + 4*Sum_{i=2..floor((n+5)/4)} b(2i-4)*a(n-2i+1),
 *            a(1) = a(2) = 1, where b(0) = 1 and b(m) = a(m) for m >= 1
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 28, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A024950_cache = NULL;
static idx_t A024950_cap = 0;
static idx_t A024950_len = 0; /* b(0..len) computed */

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A024950_cache == NULL) {
        A024950_cap = 64;
        A024950_cache = mem_new(seq_t, (size_t)A024950_cap);
        A024950_cache[0] = 1;
        A024950_len = 0;
    }
    if (n + 1 > A024950_cap) {
        idx_t nc = A024950_cap;
        while (nc < n + 1) nc *= 2;
        A024950_cache = mem_resize(seq_t, A024950_cache, (size_t)nc);
        A024950_cap = nc;
    }
    for (idx_t m = A024950_len + 1; m <= n; ++m) {
        seq_t v = A024950_cache[m - 1];
        idx_t L = (m + 5) / 4;
        seq_t sum = 0;
        for (idx_t i = 2; i <= L; ++i) {
            sum += A024950_cache[2 * i - 4] * A024950_cache[m - 2 * i + 1];
        }
        v += sum * 4;
        A024950_cache[m] = v;
    }
    if (n > A024950_len) A024950_len = n;
    return A024950_cache[n];
}
