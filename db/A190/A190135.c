/*
 * A190135  Inverse permutation to A190134.
 * https://oeis.org/A190135
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, fini, full
 * Formula:   a(n) = position of n in the list of 1..10000 sorted
 *            lexicographically by hexadecimal representation (inverse
 *            permutation of A190134); computed by sorting
 * Range:     u8 n <= 1, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    unsigned num;
    char hex[8];
} A190135_Item;

static uint16_t A190135_inv[10000];
static int A190135_ready = 0;

static int A190135_cmp(const void *p, const void *q)
{
    const A190135_Item *x = (const A190135_Item *)p;
    const A190135_Item *y = (const A190135_Item *)q;
    return strcmp(x->hex, y->hex);
}

static void A190135_init(void)
{
    const unsigned N = 10000;
    A190135_Item *items = (A190135_Item *)malloc(N * sizeof(A190135_Item));
    if (!items) return;
    for (unsigned i = 0; i < N; ++i) {
        unsigned v = i + 1;
        char tmp[8];
        int pos = 0;
        do {
            tmp[pos++] = "0123456789ABCDEF"[v & 0xF];
            v >>= 4;
        } while (v > 0);
        items[i].num = i + 1;
        for (int j = 0; j < pos; ++j)
            items[i].hex[j] = tmp[pos - 1 - j];
        items[i].hex[pos] = '\0';
    }
    qsort(items, N, sizeof(A190135_Item), A190135_cmp);
    for (unsigned i = 0; i < N; ++i)
        A190135_inv[items[i].num - 1] = (uint16_t)(i + 1);
    free(items);
    A190135_ready = 1;
}

seq_t a(idx_t n)
{
    if (!A190135_ready) A190135_init();
    if (n < 1 || n > 10000) return (seq_t)0;
    return (seq_t)A190135_inv[n - 1];
}
