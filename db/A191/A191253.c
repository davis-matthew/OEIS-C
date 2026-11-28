/*
 * A191253  Positions of 2 in A191250.
 * https://oeis.org/A191253
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- generate the fixed point of 0->01, 1->02, 2->001
 *            (A191250) incrementally and record the positions where the
 *            symbol is 2
 * Range:     u8 n <= 38, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *s_str = NULL;
static uint64_t s_len = 0, s_cap = 0, s_read = 0, s_scan = 0;
static uint64_t *s_pos = NULL;
static uint64_t s_cnt = 0, s_pcap = 0;

static void A191253_push(unsigned char c)
{
    if (s_len == s_cap) {
        s_cap = s_cap ? s_cap * 2 : 1024;
        s_str = (unsigned char *)realloc(s_str, (size_t)s_cap);
    }
    s_str[s_len++] = c;
}

/* Append the image of the next unexpanded symbol. Because the word is a
   fixed point, the image of s[0..k-1] is s[0..len-1]. */
static void A191253_expand(void)
{
    unsigned char v = s_str[s_read++];
    if (v == 0) {
        A191253_push(0); A191253_push(1);
    } else if (v == 1) {
        A191253_push(0); A191253_push(2);
    } else {
        A191253_push(0); A191253_push(0); A191253_push(1);
    }
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    if (s_str == NULL) {
        s_cap = 1024;
        s_str = (unsigned char *)malloc((size_t)s_cap);
        /* image of s[0] = 0 is "01", which is s[0..1] */
        s_str[0] = 0;
        s_str[1] = 1;
        s_len = 2;
        s_read = 1;
    }
    while (s_cnt < (uint64_t)n) {
        while (s_scan >= s_len)
            A191253_expand();
        if (s_str[s_scan] == 2) {
            if (s_cnt == s_pcap) {
                s_pcap = s_pcap ? s_pcap * 2 : 256;
                s_pos = (uint64_t *)realloc(s_pos, (size_t)(s_pcap * sizeof(uint64_t)));
            }
            s_pos[s_cnt++] = s_scan + 1;
        }
        s_scan++;
    }
    return (seq_t)s_pos[n - 1];
}
