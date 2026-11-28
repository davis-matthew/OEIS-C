/*
 * A109592  Sequence and first differences include all even numbers exactly
 *          once and no odd numbers.
 * https://oeis.org/A109592
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = 2*A005228(n), where A005228(1) = 1, A005228(n) =
 *            A005228(n-1) + c(n-1), and c = A030124 is the complement of
 *            A005228
 * Range:     u8 n <= 13, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A005228_a(idx_t n) {
    static uint64_t *an = 0;
    static seq_t *av = 0;
    static idx_t cnt = 0, cap = 0;
    static uint64_t cval = 0;
    static idx_t j = 1;

    if (cnt == 0) {
        cap = 64;
        an = (uint64_t *)malloc((size_t)cap * sizeof(uint64_t));
        av = mem_new(seq_t, (size_t)cap);
        an[1] = 1;
        av[1] = 1;
        cnt = 1;
        cval = 0;
        j = 1;
    }

    if (n + 2 > cap) {
        idx_t ncap = cap;
        while (ncap < n + 2) ncap *= 2;
        uint64_t *nan = (uint64_t *)malloc((size_t)ncap * sizeof(uint64_t));
        seq_t *nav = mem_new(seq_t, (size_t)ncap);
        for (idx_t i = 1; i <= cnt; i++) {
            nan[i] = an[i];
            nav[i] = av[i];
        }
        free(an);
        mem_free(av);
        an = nan;
        av = nav;
        cap = ncap;
    }

    while (cnt < n) {
        cval++;
        while (j <= cnt && an[j] < cval) j++;
        while (j <= cnt && an[j] == cval) {
            cval++;
            j++;
        }
        an[cnt + 1] = an[cnt] + cval;
        av[cnt + 1] = av[cnt] + (seq_t)cval;
        cnt++;
    }

    return av[n];
}

seq_t a(idx_t n) {
    return (seq_t)2 * A005228_a(n);
}
