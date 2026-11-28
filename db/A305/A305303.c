/*
 * A305303  Restricted growth sequence transform of ordered pair
 *          [A278222(A304760(n)), A278222(A291760(n))], constructed from
 *          runlengths of 1-digits and 2-digits in base-3 representation of
 *          A254103(n).
 * https://oeis.org/A305303
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = RGS transform of the pairs [A278222(A304760(n)),
 *            A278222(A291760(n))], i.e. of A290093(A254103(n)); each pair is
 *            identified by its two sorted exponent signatures, and ids are
 *            assigned by first occurrence (starting at 1)
 * Range:     u8 n <= 2077, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int sig_of(uint64_t m, int *out)
{
    int e[80];
    int i, j, cnt = 0, idx = 0;
    for (i = 0; i < 80; i++) e[i] = 0;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
    }
    for (i = 0; i < 80; i++) if (e[i] > 0) out[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = out[i];
        j = i - 1;
        while (j >= 0 && out[j] < x) { out[j + 1] = out[j]; j--; }
        out[j + 1] = x;
    }
    return cnt;
}

static uint64_t A305303_t(idx_t n)
{
    uint64_t v = 0;
    if (n == 0) return 0;
    int h = 63;
    while (!((n >> h) & 1)) h--;
    for (int i = h; i >= 0; i--) {
        if ((n >> i) & 1) v = (3 * (v + 1)) / 2;
        else v = 3 * v - 1;
    }
    return v;
}

static uint32_t *A305303_res = NULL;
static size_t A305303_have = 0, A305303_cap = 0;
static int *A305303_pool = NULL;
static size_t A305303_plen = 0, A305303_pcap = 0;
static size_t *A305303_eoff = NULL;
static int *A305303_elen = NULL;
static uint64_t *A305303_ehash = NULL;
static size_t A305303_nd = 0, A305303_ecap = 0;
static uint32_t *A305303_tab = NULL;
static size_t A305303_tcap = 0;

static void A305303_rebuild(size_t ncap)
{
    free(A305303_tab);
    A305303_tab = (uint32_t *)calloc(ncap, sizeof(uint32_t));
    A305303_tcap = ncap;
    for (size_t i = 0; i < A305303_nd; i++) {
        size_t p = (size_t)(A305303_ehash[i] & (ncap - 1));
        while (A305303_tab[p]) p = (p + 1) & (ncap - 1);
        A305303_tab[p] = (uint32_t)(i + 1);
    }
}

seq_t a(idx_t n)
{
    if (A305303_tcap == 0) A305303_rebuild(1024);
    if ((size_t)n >= A305303_cap) {
        size_t nc = A305303_cap ? A305303_cap * 2 : 1024;
        while (nc <= (size_t)n) nc *= 2;
        A305303_res = (uint32_t *)realloc(A305303_res, nc * sizeof(uint32_t));
        A305303_cap = nc;
    }
    int key[170];
    while (A305303_have <= (size_t)n) {
        idx_t k = (idx_t)A305303_have;
        uint64_t t = A305303_t(k);
        uint64_t m1 = 0, m2 = 0, pw = 1;
        uint64_t tt = t;
        unsigned pos = 0;
        while (tt > 0) {
            unsigned d = (unsigned)(tt % 3);
            if (d == 1) m1 |= (uint64_t)1 << pos;
            else if (d == 2) m2 |= (uint64_t)1 << pos;
            tt /= 3; pos++;
        }
        (void)pw;
        int c1 = sig_of(m1, key);
        key[c1] = 0;
        int c2 = sig_of(m2, key + c1 + 1);
        int len = c1 + 1 + c2;
        uint64_t hs = 1469598103934665603ULL;
        for (int i = 0; i < len; i++) {
            hs ^= (uint64_t)(unsigned)key[i] + 0x9e3779b97f4a7c15ULL;
            hs *= 1099511628211ULL;
            hs ^= hs >> 29;
        }
        size_t p = (size_t)(hs & (A305303_tcap - 1));
        uint32_t found = 0;
        while (A305303_tab[p]) {
            size_t e = A305303_tab[p] - 1;
            if (A305303_ehash[e] == hs && A305303_elen[e] == len &&
                memcmp(A305303_pool + A305303_eoff[e], key, (size_t)len * sizeof(int)) == 0) {
                found = (uint32_t)(e + 1);
                break;
            }
            p = (p + 1) & (A305303_tcap - 1);
        }
        if (!found) {
            if (A305303_nd >= A305303_ecap) {
                A305303_ecap = A305303_ecap ? A305303_ecap * 2 : 1024;
                A305303_eoff = (size_t *)realloc(A305303_eoff, A305303_ecap * sizeof(size_t));
                A305303_elen = (int *)realloc(A305303_elen, A305303_ecap * sizeof(int));
                A305303_ehash = (uint64_t *)realloc(A305303_ehash, A305303_ecap * sizeof(uint64_t));
            }
            if (A305303_plen + (size_t)len > A305303_pcap) {
                A305303_pcap = A305303_pcap ? A305303_pcap * 2 : 4096;
                while (A305303_plen + (size_t)len > A305303_pcap) A305303_pcap *= 2;
                A305303_pool = (int *)realloc(A305303_pool, A305303_pcap * sizeof(int));
            }
            memcpy(A305303_pool + A305303_plen, key, (size_t)len * sizeof(int));
            A305303_eoff[A305303_nd] = A305303_plen;
            A305303_elen[A305303_nd] = len;
            A305303_ehash[A305303_nd] = hs;
            A305303_plen += (size_t)len;
            A305303_nd++;
            A305303_tab[p] = (uint32_t)A305303_nd;
            found = (uint32_t)A305303_nd;
            if (A305303_nd * 2 > A305303_tcap) A305303_rebuild(A305303_tcap * 2);
        }
        A305303_res[A305303_have++] = found;
    }
    return (seq_t)A305303_res[n];
}
