/*
 * A323829  Position where n first appears in A306211, or -1 if n never
 *          appears.
 * https://oeis.org/A323829
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more, hard
 * Formula:   a(n) = least k with A306211(k) = n (search by generating A306211
 *            by appending run lengths); -1 (here 0) if not found within a
 *            search cap
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static unsigned char *A323829_s = NULL;
static size_t A323829_len = 0, A323829_cap = 0;
static uint64_t A323829_first[256];
static int A323829_init = 0;
static int A323829_done = 0;

static void A323829_record(size_t from, size_t to)
{
    for (size_t i = from; i < to; ++i) {
        unsigned v = A323829_s[i];
        if (A323829_first[v] == 0) A323829_first[v] = (uint64_t)i + 1;
    }
}

static void A323829_step(void)
{
    size_t need = A323829_len * 2 + 2;
    if (need > A323829_cap) {
        size_t nc = A323829_cap ? A323829_cap : 64;
        while (nc < need) nc *= 2;
        A323829_s = (unsigned char *)realloc(A323829_s, nc);
        A323829_cap = nc;
    }
    size_t len = A323829_len, out = len, run = 1;
    for (size_t i = 0; i + 1 < len; ++i) {
        if (A323829_s[i] == A323829_s[i + 1]) ++run;
        else {
            A323829_s[out++] = (unsigned char)(run > 255 ? 255 : run);
            run = 1;
        }
    }
    A323829_s[out++] = (unsigned char)(run > 255 ? 255 : run);
    A323829_len = out;
    A323829_record(len, out);
}

seq_t a(idx_t n)
{
    const size_t CAP = (size_t)30000000;
    if (!A323829_init) {
        A323829_init = 1;
        memset(A323829_first, 0, sizeof(A323829_first));
        A323829_cap = 64;
        A323829_s = (unsigned char *)malloc(A323829_cap);
        A323829_s[0] = 1;
        A323829_len = 1;
        A323829_first[1] = 1;
    }
    if (n == 0 || n > 255) return (seq_t)0;
    while (A323829_first[n] == 0 && !A323829_done) {
        if (A323829_len >= CAP) { A323829_done = 1; break; }
        A323829_step();
    }
    return (seq_t)A323829_first[n];
}
