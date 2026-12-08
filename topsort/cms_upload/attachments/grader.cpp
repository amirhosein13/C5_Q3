#include "topsort.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

int main() {
	int N, M;
	if (scanf("%d %d", &N, &M) != 2) {
		fprintf(stderr, "grader: invalid input\n");
		return 1;
	}
	std::vector<int> U(M), V(M);
	for (int i = 0; i < M; i++)
		if (scanf("%d %d", &U[i], &V[i]) != 2) {
			fprintf(stderr, "grader: invalid input\n");
			return 1;
		}
	fclose(stdin);

	int res = longest_sequence(N, M, U, V);

	printf("%d\n", res);
	fclose(stdout);
	return 0;
}
