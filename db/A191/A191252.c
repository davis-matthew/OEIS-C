/*
 * A191252  Positions of 1 in A191250.
 * https://oeis.org/A191252
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A191250, the fixed point of
 *            0->01, 1->02, 2->001 (found by iterating the morphism)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *P191252_s = NULL;
static size_t P191252_len = 0;
static idx_t *P191252_pos = NULL;
static size_t P191252_cnt = 0;

static void P191252_grow(void)
{
    if (P191252_s == NULL) {
        P191252_s = (unsigned char *)malloc(1);
        P191252_s[0] = 0;
        P191252_len = 1;
    } else {
        size_t nl = 0;
        for (size_t i = 0; i < P191252_len; ++i)
            nl += (P191252_s[i] == 2) ? 3 : 2;
        unsigned char *t = (unsigned char *)malloc(nl);
        size_t p = 0;
        for (size_t i = 0; i < P191252_len; ++i) {
            unsigned char v = P191252_s[i];
            t[p++] = 0;
            if (v == 0) {
                t[p++] = 1;
            } else if (v == 1) {
                t[p++] = 2;
            } else {
                t[p++] = 0;
                t[p++] = 1;
            }
        }
        free(P191252_s);
        P191252_s = t;
        P191252_len = nl;
    }
    free(P191252_pos);
    P191252_pos = (idx_t *)malloc(sizeof(idx_t) * (P191252_len + 1));
    P191252_cnt = 0;
    for (size_t i = 0; i < P191252_len; ++i)
        if (P191252_s[i] == 1)
            P191252_pos[P191252_cnt++] = (idx_t)(i + 1);
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    while (P191252_cnt < n)
        P191252_grow();
    return (seq_t)P191252_pos[n - 1];
}
