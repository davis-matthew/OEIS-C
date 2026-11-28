/*
 * A024667  a(n) = position of 2*n^3 in A003325.
 * https://oeis.org/A024667
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct sums x^3+y^3 (1<=x<=y) that are <=
 *            2*n^3; computed by search, sort and dedupe
 * Range:     u8 n <= 19, u16 n <= 306, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int a24667_cmp(const void *p, const void *q) {
	uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
	return (x > y) - (x < y);
}

seq_t a(idx_t n) {
	uint64_t N = (uint64_t)n;
	uint64_t X = 2 * N * N * N;
	uint64_t b = 1, i, cap = 0, cnt = 0, u;
	uint64_t *v;
	int pass;
	if (n == 0) return 0;
	while ((b + 1) * (b + 1) * (b + 1) < X) b++;
	v = NULL;
	for (pass = 0; pass < 2; pass++) {
		uint64_t bm = b;
		cnt = 0;
		for (i = 1; 2 * i * i * i <= X; i++) {
			uint64_t i3 = i * i * i;
			uint64_t j;
			while (bm > i && i3 + bm * bm * bm > X) bm--;
			for (j = i; j <= bm; j++) {
				if (pass == 1) v[cnt] = i3 + j * j * j;
				cnt++;
			}
		}
		if (pass == 0) {
			cap = cnt;
			v = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
		}
	}
	qsort(v, (size_t)cnt, sizeof(uint64_t), a24667_cmp);
	u = 0;
	for (i = 0; i < cnt; i++)
		if (u == 0 || v[i] != v[u - 1]) v[u++] = v[i];
	free(v);
	return (seq_t)u;
}
