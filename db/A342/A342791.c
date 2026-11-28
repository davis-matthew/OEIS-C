/*
 * A342791  Positions in A342753 of words in which #0's - #1's is odd.
 * https://oeis.org/A342791
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that len(w(k)) is odd, where len(w(1)) = 1,
 *            len(w(k)) = 1 + len(w(c(k))), len(w(0)) = 0, and c(k) = (k-1)/3
 *            if 3|k, else (k-1) - floor((k-1)/3); computed by a sieve-like
 *            scan
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A342791_len = NULL;
static idx_t A342791_lcap = 0;
static idx_t A342791_k = 0;
static idx_t *A342791_pos = NULL;
static idx_t A342791_pcap = 0;
static idx_t A342791_pn = 0;

seq_t a(idx_t n)
{
    if (A342791_len == NULL) {
        A342791_lcap = 1024;
        A342791_len = (unsigned char *)malloc((size_t)A342791_lcap);
        A342791_pcap = 256;
        A342791_pos = (idx_t *)malloc((size_t)A342791_pcap * sizeof(idx_t));
        if (!A342791_len || !A342791_pos) exit(EXIT_FAILURE);
        A342791_len[0] = 0;
        A342791_k = 0;
        A342791_pn = 0;
    }
    while (A342791_pn < n) {
        idx_t k = A342791_k + 1;
        if (k >= A342791_lcap) {
            idx_t nc = A342791_lcap * 2;
            unsigned char *t = (unsigned char *)realloc(A342791_len, (size_t)nc);
            if (!t) exit(EXIT_FAILURE);
            A342791_len = t;
            A342791_lcap = nc;
        }
        unsigned char L;
        if (k == 1) {
            L = 1;
        } else {
            idx_t am = k - 1;
            idx_t tp = am / 3;
            idx_t child = (k % 3 == 0) ? tp : (am - tp);
            L = (unsigned char)(1 + A342791_len[child]);
        }
        A342791_len[k] = L;
        A342791_k = k;
        if ((L & 1) == 1) {
            if (A342791_pn >= A342791_pcap) {
                idx_t nc = A342791_pcap * 2;
                idx_t *t = (idx_t *)realloc(A342791_pos, (size_t)nc * sizeof(idx_t));
                if (!t) exit(EXIT_FAILURE);
                A342791_pos = t;
                A342791_pcap = nc;
            }
            A342791_pos[A342791_pn++] = k;
        }
    }
    return (seq_t)A342791_pos[n - 1];
}
