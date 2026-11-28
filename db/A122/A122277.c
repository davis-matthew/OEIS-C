/*
 * A122277  Length of n-th run of zeros in A122276.
 * https://oeis.org/A122277
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th maximal run of consecutive j >= 2 with
 *            A096535(j) = A096535(j-1) + A096535(j-2) (no mod reduction);
 *            A096535(0)=A096535(1)=1, A096535(j)=(A096535(j-1)+A096535(j-2))
 *            mod j
 * Range:     u8 n <= 34, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *runs = NULL;
static idx_t runs_cnt = 0;
static idx_t runs_cap = 0;
static idx_t st_j = 2;
static seq_t st_p1 = 1; /* A096535(j-1) */
static seq_t st_p2 = 1; /* A096535(j-2) */
static idx_t st_run = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (runs_cnt < n) {
        seq_t sum = st_p1 + st_p2;
        seq_t jj = (seq_t)st_j;
        seq_t nv;
        if (sum >= jj) {
            nv = sum % jj;
            if (st_run > 0) {
                if (runs_cnt >= runs_cap) {
                    idx_t nc = runs_cap ? runs_cap * 2 : 1024;
                    seq_t *nr = mem_resize(seq_t, runs, nc);
                    if (!nr) return (seq_t)0;
                    runs = nr;
                    runs_cap = nc;
                }
                runs[runs_cnt++] = (seq_t)st_run;
                st_run = 0;
            }
        } else {
            nv = sum;
            st_run++;
        }
        st_p2 = st_p1;
        st_p1 = nv;
        st_j++;
    }
    return runs[n - 1];
}
