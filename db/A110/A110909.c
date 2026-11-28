/*
 * A110909  First "Fractal Jump Sequence" (FJS) having its first ten digits
 *          different one from another, then the next ten, then the next ten,
 *          etc.
 * https://oeis.org/A110909
 *
 * Offset:    9    (a(9) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   Self-generating digit sequence S (S(1)=9, S(n)=a(n+8)). Let
 *            p(1)=1, p(k+1)=p(k)+S(k)+1; then S(p(k))=S(k) for all k. Each
 *            block of ten digits S(10m+1..10m+10) is a permutation of 0..9,
 *            with free positions filled greedily by the smallest unused
 *            digit. Computed by direct construction
 * Range:     u8 n <= 113, u16 n <= 113, u32 n <= 113, u64 n <= 113,
 *            u128 n <= 113, big any n
 * Validated: partial, pass, 105 terms through n = 113 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    size_t t = (size_t)(n - 8);              /* position in S, 1-based */
    size_t L = ((t + 9) / 10) * 10;          /* round up to full blocks */
    unsigned char *arr = (unsigned char *)malloc(L + 2);
    size_t i, b, k, pk;
    unsigned char res;

    for (i = 0; i < L + 2; i++) arr[i] = 255;
    arr[1] = 9;
    k = 1;
    pk = 1;
    for (b = 0; b < L; b += 10) {
        size_t kb = (b < 1) ? 1 : b;
        int used[10];
        int d, c;
        /* place all forced values whose source term is already known */
        while (k <= kb && pk <= L) {
            arr[pk] = arr[k];
            pk += (size_t)arr[k] + 1;
            k++;
        }
        for (d = 0; d < 10; d++) used[d] = 0;
        for (i = b + 1; i <= b + 10; i++)
            if (arr[i] != 255) used[arr[i]] = 1;
        d = 0;
        for (i = b + 1; i <= b + 10; i++) {
            if (arr[i] == 255) {
                while (d < 10 && used[d]) d++;
                c = d;
                arr[i] = (unsigned char)c;
                used[c] = 1;
            }
        }
    }
    res = arr[t];
    free(arr);
    return (seq_t)res;
}
