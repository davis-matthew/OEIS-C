/*
 * A111338  Conjectured values of Cald's sequence A006509 after sorting and
 *          removal of duplicate zeros.
 * https://oeis.org/A111338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard
 * Formula:   no closed form. Simulate Cald's sequence A006509 for 10^6 steps:
 *            a(1) = 1, a(k+1) = a(k) - prime(k) if that is positive and new,
 *            else a(k) + prime(k) if new, else 0. Collect every value it
 *            reaches, including 0, sort them, and take the n-th smallest. The
 *            values reached within this step budget are...
 * Range:     u8 n <= 62, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define A111338_STEPS 1000000ULL
#define A111338_SIEVE 16000000ULL   /* > prime(10^6) = 15485863 */

static uint64_t *A111338_bits = NULL;
static uint64_t A111338_nwords = 0;
static uint64_t *A111338_vals = NULL;
static uint64_t A111338_cnt = 0;
static bool A111338_done = false;

static bool A111338_has(uint64_t v) {
    uint64_t w = v >> 6;
    if (w >= A111338_nwords) return false;
    return (A111338_bits[w] >> (v & 63)) & 1ULL;
}

static void A111338_add(uint64_t v) {
    uint64_t w = v >> 6;
    if (w >= A111338_nwords) {
        uint64_t nc = A111338_nwords ? A111338_nwords : 4096;
        while (nc <= w) nc *= 2;
        A111338_bits = (uint64_t *)realloc(A111338_bits, (size_t)nc * sizeof(uint64_t));
        memset(A111338_bits + A111338_nwords, 0,
               (size_t)(nc - A111338_nwords) * sizeof(uint64_t));
        A111338_nwords = nc;
    }
    A111338_bits[w] |= 1ULL << (v & 63);
}

static void A111338_build(void) {
    unsigned char *comp = (unsigned char *)calloc((size_t)A111338_SIEVE + 1, 1);
    uint64_t cur = 1, steps = 0, i, j;
    A111338_add(1);
    for (i = 2; i <= A111338_SIEVE && steps < A111338_STEPS; i++) {
        if (comp[i]) continue;
        if (i * i <= A111338_SIEVE)
            for (j = i * i; j <= A111338_SIEVE; j += i) comp[j] = 1;
        {
            uint64_t p = i, nx = 0;
            if (cur > p && !A111338_has(cur - p)) {
                nx = cur - p;
                A111338_add(nx);
            } else if (!A111338_has(cur + p)) {
                nx = cur + p;
                A111338_add(nx);
            }
            cur = nx;
            steps++;
        }
    }
    free(comp);

    {
        uint64_t total = 1, w;
        for (w = 0; w < A111338_nwords; w++) {
            uint64_t x = A111338_bits[w];
            while (x) { x &= x - 1; total++; }
        }
        A111338_vals = (uint64_t *)malloc((size_t)total * sizeof(uint64_t));
        A111338_vals[0] = 0;
        A111338_cnt = 1;
        for (w = 0; w < A111338_nwords; w++) {
            uint64_t x = A111338_bits[w];
            while (x) {
                int b = 0;
                uint64_t t = x & (~x + 1);
                while ((t >> b) != 1ULL) b++;
                A111338_vals[A111338_cnt++] = (w << 6) + (uint64_t)b;
                x &= x - 1;
            }
        }
    }
    A111338_done = true;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (!A111338_done) A111338_build();
    if (n - 1 >= A111338_cnt) return 0;
    return (seq_t)A111338_vals[n - 1];
}
