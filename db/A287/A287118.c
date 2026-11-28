/*
 * A287118  Numbers k such that A284644(k) = A284644(k-1) = A284644(k-2) =
 *          A284644(k-3).
 * https://oeis.org/A287118
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k such that A284644(k) = A284644(k-1) = A284644(k-2)
 *            = A284644(k-3), where A284644(1)=A284644(2)=2, A284644(3)=1,
 *            A284644(n)=A284644(n-A284644(n-1))+A284644(n-A284644(n-2));
 *            computed by direct scan with a doubling limit
 * Range:     u8 n <= 2, u16 n <= 11, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *g_buf = NULL;
static idx_t g_lim = 0;

static void A287118_build(idx_t L)
{
    mem_free(g_buf);
    g_buf = mem_new(seq_t, (size_t)L + 2);
    if (!g_buf) abort();
    g_lim = L;
    g_buf[1] = (seq_t)2;
    g_buf[2] = (seq_t)2;
    g_buf[3] = (seq_t)1;
    for (idx_t i = 4; i <= L; ++i) {
        idx_t d1 = (idx_t)g_buf[i - 1];
        idx_t d2 = (idx_t)g_buf[i - 2];
        if (d1 >= i || d2 >= i) {
            g_buf[i] = (seq_t)0; /* only reachable on overflow in narrow types */
        } else {
            g_buf[i] = g_buf[i - d1] + g_buf[i - d2];
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t L = g_lim ? g_lim : 1024;
    for (;;) {
        if (L != g_lim) A287118_build(L);
        idx_t cnt = 0;
        for (idx_t k = 4; k <= L; ++k) {
            if (g_buf[k] == g_buf[k - 1] && g_buf[k] == g_buf[k - 2] &&
                g_buf[k] == g_buf[k - 3]) {
                if (++cnt == n) return (seq_t)k;
            }
        }
        L <<= 1;
        if (L > ((idx_t)1 << 32)) return (seq_t)0;
    }
}
