/*
 * A260430  Involution of natural numbers: a(1) = 1, a(A257803(1+n)) =
 *          A257804(a(n)), a(A257804(n)) = A257803(1+a(n)), where A257803 and
 *          A257804 give the positions of odd and even terms in A233271, the
 *          infinite trunk of inverted binary beanstalk.
 * https://oeis.org/A260430
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; for n>1, if n=A257803(m) then a(n)=A257804(a(m-1)), else
 *            n=A257804(m) and a(n)=A257803(1+a(m)); positions come from
 *            A233271: b(0)=0, b(k+1)=b(k)+1+(number of 0 bits of b(k))
 * Range:     u8 n <= 19, u16 n <= 2248, u32 n <= 4453, u64 n <= 4453,
 *            u128 n <= 4453, big any n
 * Validated: full, pass, 4453 terms through n = 4453 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static idx_t *A260430_O = NULL;   /* O[m-1] = A257803(m) */
static idx_t *A260430_E = NULL;   /* E[m]   = A257804(m) */
static idx_t *A260430_rank = NULL;
static idx_t *A260430_par = NULL;
static idx_t A260430_cap = 0;
static idx_t A260430_nO = 0, A260430_nE = 0, A260430_n = 0; /* A260430_n = indices generated */
static uint64_t A260430_cur = 0;

static void A260430_gen(void)
{
    if (A260430_n >= A260430_cap)
    {
        idx_t nc = A260430_cap ? A260430_cap * 2 : 1024;
        A260430_O = mem_resize(idx_t, A260430_O, nc);
        A260430_E = mem_resize(idx_t, A260430_E, nc);
        A260430_rank = mem_resize(idx_t, A260430_rank, nc);
        A260430_par = mem_resize(idx_t, A260430_par, nc);
        A260430_cap = nc;
    }
    if (A260430_n == 0)
    {
        A260430_cur = 0;
    }
    else
    {
        uint64_t t = A260430_cur, z = 0;
        while (t)
        {
            if ((t & 1) == 0)
                z++;
            t >>= 1;
        }
        A260430_cur = A260430_cur + 1 + z;
    }
    idx_t k = A260430_n++;
    if (A260430_cur & 1)
    {
        A260430_O[A260430_nO] = k;
        A260430_nO++;
        A260430_rank[k] = A260430_nO; /* 1-based */
        A260430_par[k] = 1;
    }
    else
    {
        A260430_E[A260430_nE] = k;
        A260430_rank[k] = A260430_nE;
        A260430_nE++;
        A260430_par[k] = 0;
    }
}

static idx_t A260430_f(idx_t n)
{
    if (n == 1)
        return 1;
    while (A260430_n <= n)
        A260430_gen();
    idx_t m = A260430_rank[n];
    if (A260430_par[n] == 0)
    {
        idx_t v = A260430_f(m);
        idx_t j = v + 1;
        while (A260430_nO < j)
            A260430_gen();
        return A260430_O[j - 1];
    }
    else
    {
        idx_t v = A260430_f(m - 1);
        while (A260430_nE <= v)
            A260430_gen();
        return A260430_E[v];
    }
}

seq_t a(idx_t n)
{
    return (seq_t)A260430_f(n);
}
