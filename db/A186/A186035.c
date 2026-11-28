/*
 * A186035  a(n) = (-1)^A186034(n).
 * https://oeis.org/A186035
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = (-1)^A007814(A001006(n)); A001006 computed mod 2^64 via
 *            M(0)=M(1)=1, M(n) = M(n-1) + Sum_{k=0..n-2} M(k)*M(n-2-k)
 * Range:     i8 n <= 4095, i16 n <= 4095, i32 n <= 4095, i64 n <= 4095,
 *            i128 n <= 4095, big any n
 * Validated: full, pass, 4096 terms through n = 4095 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *mot_cache = NULL;
static size_t mot_cnt = 0, mot_cap = 0;

seq_t a(idx_t n) {
    if (mot_cache == NULL) {
        mot_cap = 4096;
        mot_cache = (uint64_t *)malloc(mot_cap * sizeof(uint64_t));
        mot_cache[0] = 1;
        mot_cache[1] = 1;
        mot_cnt = 2;
    }
    if ((size_t)n >= mot_cap) {
        size_t nc = mot_cap;
        while ((size_t)n >= nc) nc *= 2;
        mot_cache = (uint64_t *)realloc(mot_cache, nc * sizeof(uint64_t));
        mot_cap = nc;
    }
    while (mot_cnt <= (size_t)n) {
        size_t i = mot_cnt;
        uint64_t sum = mot_cache[i - 1];
        for (size_t k = 0; k + 2 <= i; k++)
            sum += mot_cache[k] * mot_cache[i - 2 - k];
        mot_cache[i] = sum;
        mot_cnt++;
    }
    uint64_t v = mot_cache[n];
    int cnt = 0;
    if (v == 0) return (seq_t)1;
    while ((v & 1) == 0) {
        cnt++;
        v >>= 1;
    }
    return (seq_t)((cnt & 1) ? -1 : 1);
}
