/*
 * A031330  Position of n-th 5 in A031324.
 * https://oeis.org/A031330
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (0-based index in A031324 of the n-th digit 5) - 1;
 *            computed by generating Fibonacci digits and recording positions
 *            of 5
 * Range:     u8 n <= 23, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static uint8_t *A031330_x = NULL, *A031330_y = NULL;
static size_t A031330_lx = 0, A031330_ly = 0, A031330_cap = 0;
static uint64_t *A031330_pos = NULL;
static size_t A031330_cnt = 0, A031330_pcap = 0;
static uint64_t A031330_emitted = 0;
static bool A031330_init = false;

static void A031330_emit(const uint8_t *d, size_t len)
{
    for (size_t i = len; i-- > 0; ) {
        if (d[i] == 5) {
            if (A031330_cnt == A031330_pcap) {
                size_t nc = A031330_pcap ? A031330_pcap * 2 : 256;
                uint64_t *t = (uint64_t*)realloc(A031330_pos, nc * sizeof(uint64_t));
                if (!t) abort();
                A031330_pos = t;
                A031330_pcap = nc;
            }
            A031330_pos[A031330_cnt++] = A031330_emitted;
        }
        A031330_emitted++;
    }
}

static void A031330_step(void)
{
    /* x = F(k), y = F(k+1); compute F(k+2) into x, then swap so y is newest */
    size_t maxlen = A031330_lx > A031330_ly ? A031330_lx : A031330_ly;
    if (maxlen + 2 > A031330_cap) {
        size_t nc = (maxlen + 2) * 2;
        uint8_t *tx = (uint8_t*)realloc(A031330_x, nc);
        uint8_t *ty = (uint8_t*)realloc(A031330_y, nc);
        if (!tx || !ty) abort();
        A031330_x = tx; A031330_y = ty; A031330_cap = nc;
    }
    uint8_t carry = 0;
    size_t i;
    for (i = 0; i < maxlen; i++) {
        uint8_t da = i < A031330_lx ? A031330_x[i] : 0;
        uint8_t db = i < A031330_ly ? A031330_y[i] : 0;
        uint8_t s = (uint8_t)(da + db + carry);
        if (s >= 10) { s -= 10; carry = 1; } else carry = 0;
        A031330_x[i] = s;
    }
    if (carry) A031330_x[i++] = 1;
    A031330_lx = i;
    uint8_t *t = A031330_x; A031330_x = A031330_y; A031330_y = t;
    size_t tl = A031330_lx; A031330_lx = A031330_ly; A031330_ly = tl;
    A031330_emit(A031330_y, A031330_ly);
}

seq_t a(idx_t n)
{
    if (!A031330_init) {
        A031330_cap = 64;
        A031330_x = (uint8_t*)malloc(A031330_cap);
        A031330_y = (uint8_t*)malloc(A031330_cap);
        if (!A031330_x || !A031330_y) abort();
        A031330_x[0] = 0; A031330_lx = 1;
        A031330_y[0] = 1; A031330_ly = 1;
        A031330_emit(A031330_x, 1);
        A031330_emit(A031330_y, 1);
        A031330_init = true;
    }
    while ((uint64_t)A031330_cnt < (uint64_t)n)
        A031330_step();
    return (seq_t)(A031330_pos[(size_t)(n - 1)] - 1);
}
