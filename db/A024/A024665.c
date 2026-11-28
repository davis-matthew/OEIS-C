/*
 * A024665  Positions of even numbers in A003325.
 * https://oeis.org/A024665
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th even term of A003325 (sums of 2
 *            positive cubes); computed by search: list a^3+b^3 <= X, sort,
 *            dedupe, record positions of even values, enlarging X as needed
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int a24665_cmp(const void *p, const void *q) {
	uint64_t x = *(const uint64_t *)p, y = *(const uint64_t *)q;
	return (x > y) - (x < y);
}

static uint64_t *a24665_pos = NULL;
static uint64_t a24665_cnt = 0;

static void a24665_build(uint64_t X) {
	uint64_t B = 1, i, j, cap = 0, cnt = 0, u, k, pc = 0;
	uint64_t *v, *pos;
	while ((B + 1) * (B + 1) * (B + 1) < X) B++;
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			if (i3 + j * j * j > X) break;
			cap++;
		}
	}
	v = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
	for (i = 1; i <= B; i++) {
		uint64_t i3 = i * i * i;
		if (2 * i3 > X) break;
		for (j = i; j <= B; j++) {
			uint64_t s = i3 + j * j * j;
			if (s > X) break;
			v[cnt++] = s;
		}
	}
	qsort(v, (size_t)cnt, sizeof(uint64_t), a24665_cmp);
	u = 0;
	for (i = 0; i < cnt; i++)
		if (u == 0 || v[i] != v[u - 1]) v[u++] = v[i];
	pos = (uint64_t *)malloc((u + 1) * sizeof(uint64_t));
	for (k = 0; k < u; k++)
		if ((v[k] & 1) == 0) pos[pc++] = k + 1;
	free(v);
	free(a24665_pos);
	a24665_pos = pos;
	a24665_cnt = pc;
}

seq_t a(idx_t n) {
	if (n == 0) return 0;
	if (n > a24665_cnt) {
		uint64_t X = 1024;
		while (X < (uint64_t)n * 16) X *= 2;
		for (;;) {
			a24665_build(X);
			if (a24665_cnt >= n) break;
			X *= 4;
		}
	}
	return (seq_t)a24665_pos[n - 1];
}
