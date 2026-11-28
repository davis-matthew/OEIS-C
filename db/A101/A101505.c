/*
 * A101505  Smallest m such that A101504(m) = n.
 * https://oeis.org/A101505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A101504(m) = n, where
 *            A101504(0)=A101504(1)=1 and A101504(k+1) = A101504(k)/x + x, x =
 *            max{A101504(j): j<k, A101504(j) | A101504(k)}; found by
 *            generating A101504 and recording first occurrences
 * Range:     u8 n <= 35, u16 n <= 514, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint32_t *fo_first = NULL;   /* first index + 1 of each value, 0 = unseen */
static uint32_t *fo_spf = NULL;     /* smallest prime factor */
static uint64_t fo_cap = 0;
static uint64_t fo_t = 1;           /* index of current term */
static uint64_t fo_cur = 1;         /* current term */
static int fo_init = 0;

static void fo_grow(uint64_t newcap)
{
    uint32_t *nf = (uint32_t *)realloc(fo_first, (size_t)(newcap + 1) * sizeof(uint32_t));
    if (!nf) exit(1);
    fo_first = nf;
    memset(fo_first + fo_cap + (fo_cap ? 1 : 0), 0,
           (size_t)(newcap - fo_cap + (fo_cap ? 0 : 1)) * sizeof(uint32_t));
    uint32_t *ns = (uint32_t *)realloc(fo_spf, (size_t)(newcap + 1) * sizeof(uint32_t));
    if (!ns) exit(1);
    fo_spf = ns;
    memset(fo_spf, 0, (size_t)(newcap + 1) * sizeof(uint32_t));
    for (uint64_t i = 2; i <= newcap; i++) {
        if (fo_spf[i] == 0) {
            fo_spf[i] = (uint32_t)i;
            for (uint64_t j = i * i; j <= newcap; j += i)
                if (fo_spf[j] == 0) fo_spf[j] = (uint32_t)i;
        }
    }
    fo_cap = newcap;
}

static void fo_step(void)
{
    uint64_t cur = fo_cur;
    while (cur >= fo_cap) fo_grow(fo_cap * 2);
    uint64_t x = 1;
    if (fo_first[cur]) {
        x = cur;
    } else {
        static uint64_t divs[8192];
        size_t nd = 1;
        divs[0] = 1;
        uint64_t m = cur;
        while (m > 1) {
            uint64_t p = fo_spf[m];
            size_t base = nd;
            uint64_t pk = 1;
            while (m % p == 0) {
                m /= p;
                pk *= p;
                for (size_t i = 0; i < base; i++)
                    divs[nd++] = divs[i] * pk;
            }
        }
        for (size_t i = 0; i < nd; i++)
            if (divs[i] > x && fo_first[divs[i]]) x = divs[i];
    }
    if (!fo_first[cur]) fo_first[cur] = (uint32_t)(fo_t + 1);
    fo_cur = cur / x + x;
    fo_t++;
}

seq_t a(idx_t n)
{
    if (!fo_init) {
        fo_init = 1;
        fo_grow(1024);
        fo_first[1] = 1;   /* A101504(0) = 1 */
    }
    while ((uint64_t)n >= fo_cap) fo_grow(fo_cap * 2);
    while (fo_first[(size_t)n] == 0) {
        fo_step();
        while ((uint64_t)n >= fo_cap) fo_grow(fo_cap * 2);
    }
    return (seq_t)(fo_first[(size_t)n] - 1);
}
