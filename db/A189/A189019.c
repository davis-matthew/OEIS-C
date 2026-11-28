/*
 * A189019  Positions of 1 in A189017; complement of A189018.
 * https://oeis.org/A189019
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with A189017(m)=1, where A189017(1)=0, and for m>1
 *            with t=max{k: k(k+1)(k+2)/6<=m}: A189017(m)=A189017(t) if m is
 *            tetrahedral, else 1-A189017(m-t). Computed by incremental scan
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned char *A189019_v = 0;   /* values of A189017, index m */
static uint64_t A189019_vcap = 0;
static uint64_t A189019_m = 1;         /* last computed index */
static uint64_t *A189019_pos = 0;
static uint64_t A189019_pcnt = 0, A189019_pcap = 0;
static uint64_t A189019_t = 1;

static uint64_t A189019_tet(uint64_t k)
{
    return k * (k + 1) * (k + 2) / 6;
}

seq_t a(idx_t n)
{
    if (!A189019_v) {
        A189019_vcap = 1024;
        A189019_v = (unsigned char *)malloc(A189019_vcap);
        A189019_v[0] = 0;
        A189019_v[1] = 0;
        A189019_pcap = 1024;
        A189019_pos = (uint64_t *)malloc(A189019_pcap * sizeof(uint64_t));
    }
    while (A189019_pcnt < (uint64_t)n) {
        uint64_t m = ++A189019_m;
        if (m >= A189019_vcap) {
            A189019_vcap *= 2;
            A189019_v = (unsigned char *)realloc(A189019_v, A189019_vcap);
        }
        while (A189019_tet(A189019_t + 1) <= m)
            A189019_t++;
        unsigned char val;
        if (A189019_tet(A189019_t) == m)
            val = A189019_v[A189019_t];
        else
            val = (unsigned char)(1 - A189019_v[m - A189019_t]);
        A189019_v[m] = val;
        if (val) {
            if (A189019_pcnt >= A189019_pcap) {
                A189019_pcap *= 2;
                A189019_pos = (uint64_t *)realloc(A189019_pos, A189019_pcap * sizeof(uint64_t));
            }
            A189019_pos[A189019_pcnt++] = m;
        }
    }
    return (seq_t)A189019_pos[n - 1];
}
