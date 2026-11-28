/*
 * A030614  Length of n-th run of digit 2 in A030604.
 * https://oeis.org/A030614
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in the
 *            concatenation of base-6 Fibonacci numbers F(0), F(1), F(2), ...
 *            (A030604); computed by generating digits and counting runs
 * Range:     u8 n <= 8, u16 n <= 11, u32 n <= 50, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static unsigned int *A030614_runs = NULL;
static size_t A030614_runs_len = 0, A030614_runs_cap = 0;
static unsigned char *A030614_buf = NULL;
static size_t A030614_buf_cap = 0;
static unsigned int A030614_cur = 0;
static bool A030614_init = false;
static seq_t A030614_fp, A030614_fc;

static void A030614_push(unsigned int v)
{
    if (A030614_runs_len >= A030614_runs_cap) {
        size_t nc = A030614_runs_cap ? A030614_runs_cap * 2 : 64;
        unsigned int *t = (unsigned int *)realloc(A030614_runs, nc * sizeof(unsigned int));
        if (!t) return;
        A030614_runs = t;
        A030614_runs_cap = nc;
    }
    A030614_runs[A030614_runs_len++] = v;
}

static void A030614_step(void)
{
    seq_t val = A030614_fp;
    size_t cnt = 0;
    if (val == 0) {
        if (A030614_buf_cap < 1) {
            A030614_buf_cap = 64;
            A030614_buf = (unsigned char *)realloc(A030614_buf, A030614_buf_cap);
        }
        A030614_buf[cnt++] = 0;
    } else {
        while (val > 0) {
            if (cnt >= A030614_buf_cap) {
                size_t nc = A030614_buf_cap ? A030614_buf_cap * 2 : 64;
                A030614_buf = (unsigned char *)realloc(A030614_buf, nc);
                A030614_buf_cap = nc;
            }
            A030614_buf[cnt++] = (unsigned char)(int)(val % 6);
            val = val / 6;
        }
    }
    for (size_t i = cnt; i > 0; --i) {
        unsigned char d = A030614_buf[i - 1];
        if (d == 2) {
            A030614_cur++;
        } else if (A030614_cur > 0) {
            A030614_push(A030614_cur);
            A030614_cur = 0;
        }
    }
    seq_t next = A030614_fp + A030614_fc;
    A030614_fp = A030614_fc;
    A030614_fc = next;
}

seq_t a(idx_t n)
{
    if (!A030614_init) {
        A030614_fp = 0;
        A030614_fc = 1;
        A030614_init = true;
    }
    if (n < 1) return 0;
    while ((idx_t)A030614_runs_len < n) A030614_step();
    return (seq_t)A030614_runs[(size_t)(n - 1)];
}
