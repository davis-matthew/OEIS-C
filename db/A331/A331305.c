/*
 * A331305  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A286153(i) = A286153(j) for all i, j.
 * https://oeis.org/A331305
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, look
 * Formula:   a(n) = restricted growth sequence transform of A286153, i.e.
 *            a(n) = number of distinct values among A286153(1..n) at first
 *            occurrence up to the first occurrence of A286153(n); computed by
 *            sorting the coordinate pairs defining A286153
 * Range:     u8 n <= 317, u16 n <= 25425, u32 n <= 25425, u64 n <= 25425,
 *            u128 n <= 25425, big any n
 * Validated: full, pass, 25425 terms through n = 25425 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct { uint64_t x, y, i; } A331305_rec;

static int A331305_cmp(const void *pa, const void *pb) {
    const A331305_rec *a = (const A331305_rec *)pa;
    const A331305_rec *b = (const A331305_rec *)pb;
    if (a->x != b->x) return a->x < b->x ? -1 : 1;
    if (a->y != b->y) return a->y < b->y ? -1 : 1;
    if (a->i != b->i) return a->i < b->i ? -1 : 1;
    return 0;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    A331305_rec *r = (A331305_rec *)malloc(sizeof(A331305_rec) * (N + 1));
    char *first = (char *)calloc(N + 2, 1);
    size_t idx = 0;
    uint64_t d = 1;
    while (idx < N) {
        for (uint64_t i = 0; i < d && idx < N; i++) {
            uint64_t row = i + 1, col = d - i;
            uint64_t x = row ^ col;
            A331305_rec t;
            if (row > col) { t.x = x; t.y = col; }
            else { t.x = row; t.y = x; }
            t.i = (uint64_t)idx + 1;
            r[idx++] = t;
        }
        d++;
    }
    qsort(r, N, sizeof(A331305_rec), A331305_cmp);
    uint64_t f = 0;
    for (size_t k = 0; k < N; k++) {
        if (k == 0 || r[k].x != r[k - 1].x || r[k].y != r[k - 1].y) {
            first[r[k].i] = 1;
        }
    }
    /* find first index of the group containing n */
    for (size_t k = 0; k < N; k++) {
        if (r[k].i == (uint64_t)n) {
            size_t j = k;
            while (j > 0 && r[j - 1].x == r[k].x && r[j - 1].y == r[k].y) j--;
            f = r[j].i;
            break;
        }
    }
    uint64_t cnt = 0;
    for (uint64_t i = 1; i <= f; i++) cnt += first[i];
    free(r);
    free(first);
    return (seq_t)cnt;
}
