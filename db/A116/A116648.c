/*
 * A116648  Least natural number which does not occur in A116626(1..n).
 * https://oeis.org/A116648
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 not in {A116626(1..n)}; A116626: b(1)=1,
 *            b(odd n>1)=b(n-1) XOR b(n-2), b(even n)=i XOR b(n-1) for the
 *            first i>1 with neither i nor i XOR b(n-1) present (computed by
 *            direct search)
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A116648_b = NULL;
static seq_t *A116648_m = NULL;
static size_t A116648_len = 0, A116648_cap = 0;
static bool *A116648_pres = NULL;
static size_t A116648_pcap = 0;
static seq_t A116648_mex = 1;

static void A116648_pgrow(size_t idx)
{
    if (A116648_pcap > idx) return;
    size_t nc = A116648_pcap ? A116648_pcap * 2 : 256;
    if (nc <= idx) nc = idx + 16;
    bool *p = (bool *)realloc(A116648_pres, nc * sizeof(bool));
    if (!p) exit(EXIT_FAILURE);
    memset(p + A116648_pcap, 0, (nc - A116648_pcap) * sizeof(bool));
    A116648_pres = p;
    A116648_pcap = nc;
}

static bool A116648_has(seq_t v)
{
    size_t i = (size_t)v;
    if (i >= A116648_pcap) return false;
    return A116648_pres[i];
}

static void A116648_grow(void)
{
    if (A116648_cap > A116648_len) return;
    size_t nc = A116648_cap ? A116648_cap * 2 : 16;
    seq_t *nb = mem_resize(seq_t, A116648_b, nc);
    seq_t *nm = mem_resize(seq_t, A116648_m, nc);
    if (!nb || !nm) exit(EXIT_FAILURE);
    A116648_b = nb;
    A116648_m = nm;
    A116648_cap = nc;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A116648_len < (size_t)n) {
        size_t k = A116648_len + 1;
        seq_t val;
        if (k == 1) {
            val = 1;
        } else if (k % 2 == 1) {
            val = A116648_b[A116648_len - 1] ^ A116648_b[A116648_len - 2];
        } else {
            seq_t prev = A116648_b[A116648_len - 1];
            seq_t i = 2;
            for (;;) {
                if (!A116648_has(i)) {
                    seq_t x = i ^ prev;
                    if (!A116648_has(x)) { val = x; break; }
                }
                i++;
            }
        }
        A116648_grow();
        A116648_b[A116648_len] = val;
        A116648_pgrow((size_t)val);
        A116648_pres[(size_t)val] = true;
        while (A116648_has(A116648_mex)) A116648_mex++;
        A116648_m[A116648_len] = A116648_mex;
        A116648_len++;
    }
    return A116648_m[(size_t)(n - 1)];
}
