/*
 * A285598  Positions of 1 in A285596; complement of A285597.
 * https://oeis.org/A285598
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th position of the symbol 1 in A285596 (0-limiting word
 *            of 0->11, 1->0111); computed by generating the word via the
 *            squared morphism 0->01110111, 1->11011101110111
 * Range:     u8 n <= 199, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static unsigned char *A285598_w = NULL;
static size_t A285598_len = 0, A285598_cap = 0, A285598_rd = 0, A285598_sc = 0;
static size_t *A285598_pos = NULL;
static size_t A285598_cnt = 0, A285598_pcap = 0;

static const unsigned char A285598_I0[8]  = {0,1,1,1,0,1,1,1};
static const unsigned char A285598_I1[14] = {1,1,0,1,1,1,0,1,1,1,0,1,1,1};

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;

    if (A285598_w == NULL) {
        A285598_cap = 1024;
        A285598_w = (unsigned char *)malloc(A285598_cap);
        if (!A285598_w) return (seq_t)0;
        memcpy(A285598_w, A285598_I0, 8);
        A285598_len = 8;
        A285598_rd = 1;
        A285598_sc = 0;
        A285598_pcap = 1024;
        A285598_pos = (size_t *)malloc(A285598_pcap * sizeof(size_t));
        if (!A285598_pos) return (seq_t)0;
        A285598_cnt = 0;
    }

    while (A285598_cnt < N) {
        if (A285598_sc >= A285598_len) {
            if (A285598_len + 14 > A285598_cap) {
                size_t nc = A285598_cap * 2;
                unsigned char *nb = (unsigned char *)realloc(A285598_w, nc);
                if (!nb) return (seq_t)0;
                A285598_w = nb;
                A285598_cap = nc;
            }
            if (A285598_w[A285598_rd] == 0) {
                memcpy(A285598_w + A285598_len, A285598_I0, 8);
                A285598_len += 8;
            } else {
                memcpy(A285598_w + A285598_len, A285598_I1, 14);
                A285598_len += 14;
            }
            A285598_rd++;
        } else {
            if (A285598_w[A285598_sc]) {
                if (A285598_cnt >= A285598_pcap) {
                    size_t np = A285598_pcap * 2;
                    size_t *nq = (size_t *)realloc(A285598_pos, np * sizeof(size_t));
                    if (!nq) return (seq_t)0;
                    A285598_pos = nq;
                    A285598_pcap = np;
                }
                A285598_pos[A285598_cnt++] = A285598_sc + 1;
            }
            A285598_sc++;
        }
    }
    return (seq_t)A285598_pos[N - 1];
}
