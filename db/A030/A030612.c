/*
 * A030612  Length of n-th run of digit 0 in A030604.
 * https://oeis.org/A030612
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0's in the base-6 digit
 *            stream formed by concatenating the Fibonacci numbers F(0), F(1),
 *            F(2), ... (A030604); computed by streaming the digits
 * Range:     u8 n <= 3, u16 n <= 9, u32 n <= 33, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static unsigned *runs = NULL;
    static size_t cnt = 0, cap = 0;
    static seq_t fp = 0, fc = 1;
    static unsigned cur = 0;

    if (n < 1) return 0;
    while (cnt < (size_t)n) {
        seq_t val = fp;
        int tmp[8192];
        int tc = 0;
        if (val == 0) {
            tmp[tc++] = 0;
        } else {
            seq_t t = val;
            while (t > 0 && tc < 8192) {
                tmp[tc++] = (int)(long long)(t % 6);
                t = t / 6;
            }
        }
        for (int i = tc - 1; i >= 0; --i) {
            if (tmp[i] == 0) {
                cur++;
            } else if (cur > 0) {
                if (cnt >= cap) {
                    size_t nc = cap ? cap * 2 : 64;
                    unsigned *p = (unsigned *)realloc(runs, nc * sizeof(unsigned));
                    if (!p) return 0;
                    runs = p;
                    cap = nc;
                }
                runs[cnt++] = cur;
                cur = 0;
            }
        }
        seq_t next = fp + fc;
        fp = fc;
        fc = next;
    }
    return (seq_t)runs[(size_t)n - 1];
}
