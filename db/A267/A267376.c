/*
 * A267376  First differences of A267374.
 * https://oeis.org/A267376
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A267374(n+1) - A267374(n), where A267374 lists the
 *            positions of 1's in A267371 (computed by simulation with the
 *            Z-function)
 * Range:     u8 n <= 130, u16 n <= 130, u32 n <= 130, u64 n <= 130,
 *            u128 n <= 130, big any n
 * Validated: partial, pass, 130 terms through n = 130 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A267376_S = NULL;
static size_t A267376_len = 0, A267376_cap = 0;
static size_t *A267376_pos = NULL;
static size_t A267376_np = 0, A267376_pcap = 0, A267376_scanned = 0;

static void A267376_reserve(size_t need)
{
    if (need <= A267376_cap) return;
    size_t nc = A267376_cap ? A267376_cap : 64;
    while (nc < need) nc <<= 1;
    unsigned char *t = (unsigned char *)realloc(A267376_S, nc);
    if (!t) abort();
    A267376_S = t;
    A267376_cap = nc;
}

static void A267376_scan(void)
{
    for (; A267376_scanned < A267376_len; ++A267376_scanned) {
        if (A267376_S[A267376_scanned]) {
            if (A267376_np == A267376_pcap) {
                size_t nc = A267376_pcap ? A267376_pcap * 2 : 64;
                size_t *t = (size_t *)realloc(A267376_pos, nc * sizeof(size_t));
                if (!t) abort();
                A267376_pos = t;
                A267376_pcap = nc;
            }
            A267376_pos[A267376_np++] = A267376_scanned + 1;
        }
    }
}

static void A267376_step(void)
{
    size_t n = A267376_len;
    const unsigned char *s = A267376_S;
    size_t *z = (size_t *)malloc(n * sizeof(size_t));
    if (!z) abort();
    size_t M = 0, l = 0, r = 0;
    z[0] = n;
    for (size_t i = 1; i < n; ++i) {
        size_t k = 0;
        if (i < r) {
            k = z[i - l];
            if (k > r - i) k = r - i;
        }
        while (i + k < n && s[k] == s[i + k]) ++k;
        z[i] = k;
        if (i + k > r) { l = i; r = i + k; }
        if (k > M) M = k;
    }
    free(z);
    size_t L = M + 1;
    if (L > n) L = n;
    A267376_reserve(n + L);
    memcpy(A267376_S + n, A267376_S, L);
    A267376_len = n + L;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A267376_len == 0) {
        A267376_reserve(2);
        A267376_S[0] = 0;
        A267376_S[1] = 1;
        A267376_len = 2;
        A267376_scan();
    }
    while (A267376_np < (size_t)n + 1) {
        A267376_step();
        A267376_scan();
    }
    return (seq_t)(A267376_pos[(size_t)n] - A267376_pos[(size_t)n - 1]);
}
