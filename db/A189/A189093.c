/*
 * A189093  Positions of 1 in A189091; complement of A189092.
 * https://oeis.org/A189093
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   positions m of 1 in A189091, where A189091(1)=1 and for m>1,
 *            s=floor(m/sqrt(5)): if m=floor((s+1)*sqrt(5)) then v(m)=v(s+1)
 *            else v(m)=1-v(m-s); computed by sieve-like scan
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/isqrt.h"

static unsigned char *A189093_v = NULL;
static size_t A189093_vcap = 0;
static idx_t *A189093_pos = NULL;
static size_t A189093_pcap = 0;
static size_t A189093_pcnt = 0;
static idx_t A189093_m = 0;

seq_t a(idx_t n)
{
    while (A189093_pcnt < (size_t)n) {
        idx_t m = A189093_m + 1;
        if ((size_t)m >= A189093_vcap) {
            size_t nc = A189093_vcap ? A189093_vcap * 2 : 1024;
            A189093_v = (unsigned char *)realloc(A189093_v, nc);
            if (!A189093_v) abort();
            A189093_vcap = nc;
        }
        unsigned char val;
        if (m == 1) {
            val = 1;
        } else {
            idx_t s = isqrt((idx_t)(((unsigned __int128)m * m) / 5));
            idx_t k1 = s + 1;
            idx_t u = isqrt((idx_t)(((unsigned __int128)5 * k1 * k1)));
            if (u == m) val = A189093_v[k1];
            else val = (unsigned char)(1 - A189093_v[m - s]);
        }
        A189093_v[m] = val;
        A189093_m = m;
        if (val) {
            if (A189093_pcnt >= A189093_pcap) {
                size_t nc = A189093_pcap ? A189093_pcap * 2 : 256;
                A189093_pos = (idx_t *)realloc(A189093_pos, nc * sizeof(idx_t));
                if (!A189093_pos) abort();
                A189093_pcap = nc;
            }
            A189093_pos[A189093_pcnt++] = m;
        }
    }
    return (seq_t)A189093_pos[n - 1];
}
