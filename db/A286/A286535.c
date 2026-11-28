/*
 * A286535  Restricted growth sequence of A278535 (prime-signature of
 *          A253565).
 * https://oeis.org/A286535
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence of b(n) = A046523(A253565(n));
 *            the prime signature (sorted exponent vector) of A253565(n) is
 *            tracked via the binary digits of n, and each new signature gets
 *            the next integer 1, 2, 3, ... in order of first appearance
 * Range:     u8 n <= 56172, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define A286535_W 68

typedef struct { unsigned char v[A286535_W]; } A286535_sig;

static unsigned int *A286535_res = 0;
static size_t A286535_cnt = 0, A286535_cap = 0;
static A286535_sig *A286535_sigs = 0;
static size_t A286535_nsig = 0, A286535_sigcap = 0;

static void A286535_signature(uint64_t m, A286535_sig *out)
{
    int e[A286535_W];
    int i, j;
    memset(out, 0, sizeof(*out));
    if (m == 0) return;
    for (i = 0; i < A286535_W; ++i) e[i] = 0;
    int top = 63;
    while (!((m >> top) & 1)) --top;
    int g = 0;
    e[0] = 1;
    for (int b = top - 1; b >= 0; --b) {
        if ((m >> b) & 1) {
            e[g]++;
        } else {
            e[g]--;
            e[g + 1]++;
            g++;
        }
    }
    /* collect positive exponents, sort descending */
    int k = 0;
    unsigned char tmp[A286535_W];
    for (i = 0; i <= g; ++i) {
        if (e[i] > 0) {
            int x = e[i];
            j = k++;
            while (j > 0 && tmp[j - 1] < x) { tmp[j] = tmp[j - 1]; --j; }
            tmp[j] = (unsigned char)x;
        }
    }
    for (i = 0; i < k; ++i) out->v[i] = tmp[i];
}

seq_t a(idx_t n)
{
    while (A286535_cnt <= (size_t)n) {
        uint64_t m = (uint64_t)A286535_cnt;
        A286535_sig s;
        A286535_signature(m, &s);
        size_t found = 0;
        for (size_t i = 0; i < A286535_nsig; ++i) {
            if (memcmp(&A286535_sigs[i], &s, sizeof(s)) == 0) { found = i + 1; break; }
        }
        if (!found) {
            if (A286535_nsig == A286535_sigcap) {
                A286535_sigcap = A286535_sigcap ? A286535_sigcap * 2 : 64;
                A286535_sigs = (A286535_sig *)realloc(A286535_sigs, A286535_sigcap * sizeof(A286535_sig));
            }
            A286535_sigs[A286535_nsig++] = s;
            found = A286535_nsig;
        }
        if (A286535_cnt == A286535_cap) {
            A286535_cap = A286535_cap ? A286535_cap * 2 : 1024;
            A286535_res = (unsigned int *)realloc(A286535_res, A286535_cap * sizeof(unsigned int));
        }
        A286535_res[A286535_cnt++] = (unsigned int)found;
    }
    return (seq_t)A286535_res[(size_t)n];
}
