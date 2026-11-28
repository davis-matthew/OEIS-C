/*
 * A189029  Positions of 0 in A189028; Complement of A189030.
 * https://oeis.org/A189029
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189028, where A189028 has b(1)
 *            = 0, b(k) = b((k+4)/5) if k == 1 (mod 5), else b(k) = 1 - b(k -
 *            floor((k+4)/5))
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *g_bits = NULL;
static idx_t *g_zpos = NULL;
static idx_t g_len = 0;
static idx_t g_zc = 0;
static idx_t g_bcap = 0;
static idx_t g_zcap = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (g_bits == NULL) {
        g_bcap = 1024;
        g_zcap = 1024;
        g_bits = (unsigned char *)malloc((size_t)g_bcap);
        g_zpos = (idx_t *)malloc((size_t)g_zcap * sizeof(idx_t));
        if (!g_bits || !g_zpos)
            abort();
        g_bits[0] = 0;
        g_bits[1] = 0;
        g_len = 1;
        g_zpos[0] = 1;
        g_zc = 1;
    }
    while (g_zc < n) {
        idx_t i = g_len + 1;
        if (i >= g_bcap) {
            g_bcap *= 2;
            g_bits = (unsigned char *)realloc(g_bits, (size_t)g_bcap);
            if (!g_bits)
                abort();
        }
        unsigned char v;
        if (i % 5 == 1)
            v = g_bits[(i + 4) / 5];
        else
            v = (unsigned char)(1 - g_bits[i - (i + 4) / 5]);
        g_bits[i] = v;
        g_len = i;
        if (v == 0) {
            if (g_zc >= g_zcap) {
                g_zcap *= 2;
                g_zpos = (idx_t *)realloc(g_zpos, (size_t)g_zcap * sizeof(idx_t));
                if (!g_zpos)
                    abort();
            }
            g_zpos[g_zc++] = i;
        }
    }
    return (seq_t)g_zpos[n - 1];
}
