/*
 * A050134  a(n)=least k satisfying a(k)=3*k in A050132.
 * https://oeis.org/A050134
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A050132(k) = 3*k; found by generating
 *            A050132 incrementally (A050132(1)=1,
 *            A050132(k)=floor(A050132(k-1)/2) if new, else 3k)
 * Range:     u8 n <= 31, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static unsigned char *A050134_seen = NULL;
static size_t A050134_seen_cap = 0;
static idx_t *A050134_found = NULL;
static size_t A050134_nfound = 0;
static size_t A050134_found_cap = 0;
static idx_t A050134_k = 1;
static seq_t A050134_prev;
static bool A050134_init = false;

static void A050134_ensure_seen(size_t need)
{
    if (need <= A050134_seen_cap) return;
    size_t nc = need * 2;
    unsigned char *t = (unsigned char *)realloc(A050134_seen, nc);
    memset(t + A050134_seen_cap, 0, nc - A050134_seen_cap);
    A050134_seen = t;
    A050134_seen_cap = nc;
}

seq_t a(idx_t n)
{
    if (!A050134_init) {
        A050134_init = true;
        A050134_ensure_seen(16);
        A050134_seen[0] = 1;
        A050134_seen[1] = 1;
        A050134_prev = (seq_t)1;
        A050134_k = 1;
    }
    while (A050134_nfound < (size_t)n) {
        A050134_k++;
        idx_t k = A050134_k;
        seq_t cand = A050134_prev / 2;
        size_t ci = (size_t)(long long)cand;
        A050134_ensure_seen(ci + 1);
        seq_t val;
        bool hit = false;
        if (!A050134_seen[ci]) {
            val = cand;
        } else {
            val = (seq_t)k * 3;
            hit = true;
        }
        size_t vi = (size_t)(long long)val;
        A050134_ensure_seen(vi + 2);
        A050134_seen[vi] = 1;
        A050134_prev = val;
        if (hit) {
            if (A050134_nfound >= A050134_found_cap) {
                size_t nc = A050134_found_cap ? A050134_found_cap * 2 : 64;
                A050134_found = (idx_t *)realloc(A050134_found, nc * sizeof(idx_t));
                A050134_found_cap = nc;
            }
            A050134_found[A050134_nfound++] = k;
        }
    }
    return (seq_t)A050134_found[(size_t)n - 1];
}
