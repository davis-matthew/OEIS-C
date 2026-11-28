/*
 * A030613  Length of n-th run of digit 1 in A030604.
 * https://oeis.org/A030613
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 1 in A030604
 *            (Fibonacci numbers F(0), F(1), ... written in base 6 and
 *            concatenated); computed by generating the digit stream
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 46, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static unsigned int *A030613_runs = NULL;
static size_t A030613_cnt = 0, A030613_cap = 0;
static unsigned char *A030613_buf = NULL;
static size_t A030613_bufcap = 0;

static void A030613_push(unsigned int r)
{
    if (A030613_cnt >= A030613_cap) {
        size_t nc = A030613_cap ? A030613_cap * 2 : 64;
        unsigned int *p = (unsigned int *)realloc(A030613_runs, nc * sizeof(unsigned int));
        if (!p) return;
        A030613_runs = p;
        A030613_cap = nc;
    }
    A030613_runs[A030613_cnt++] = r;
}

seq_t a(idx_t n)
{
    static seq_t f_prev = 0, f_curr = 1;
    static unsigned int run = 0;

    while ((idx_t)A030613_cnt < n) {
        seq_t val = f_prev;
        size_t len = 0;
        if (val == 0) {
            if (A030613_bufcap < 1) {
                A030613_buf = (unsigned char *)realloc(A030613_buf, 64);
                if (!A030613_buf) return 0;
                A030613_bufcap = 64;
            }
            A030613_buf[len++] = 0;
        } else {
            seq_t t = val;
            while (t > 0) {
                if (len >= A030613_bufcap) {
                    size_t nc = A030613_bufcap ? A030613_bufcap * 2 : 64;
                    unsigned char *p = (unsigned char *)realloc(A030613_buf, nc);
                    if (!p) return 0;
                    A030613_buf = p;
                    A030613_bufcap = nc;
                }
                A030613_buf[len++] = (unsigned char)(int)(t % 6);
                t = t / 6;
            }
        }
        /* digits stored least significant first; process from most significant */
        for (size_t i = len; i > 0; --i) {
            if (A030613_buf[i - 1] == 1) {
                run++;
            } else if (run > 0) {
                A030613_push(run);
                run = 0;
            }
        }
        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
    if (n == 0) return 0;
    return (seq_t)A030613_runs[(size_t)(n - 1)];
}
