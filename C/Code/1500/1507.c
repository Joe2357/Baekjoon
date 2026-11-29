#include <stdio.h>

typedef char bool;
const bool true = 1;
const bool false = 0;

#define MAX_IDX 20

int orig[MAX_IDX][MAX_IDX];
int copy[MAX_IDX][MAX_IDX];
int n;

void read_input() {
	scanf("%d", &n);
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			scanf("%d", &orig[i][j]);
		}
	}
	return;
}

bool is_valid() {
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			copy[i][j] = orig[i][j];
		}
	}

	// 플로이드 워셜 알고리즘
	for (int k = 0; k < n; ++k) {
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j < n; ++j) {
				if (copy[i][k] + copy[k][j] < copy[i][j]) {
					copy[i][j] = copy[i][k] + copy[k][j];
				}
			}
		}
	}

	// 원래 행렬이 유효한지 확인
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			if (copy[i][j] != orig[i][j]) {
				return false;
			}
		}
	}
	return true;
}

int solve() {
	int ans = 0;

	// orig 배열이 가능하도록 간선을 최소한으로 유지할 것
	// 그 때의 간선 합이 정답이 된다.

	// 플로이드 워셜 알고리즘을 하면서, 불필요한 직접간선들은 제거하는 방향?
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			copy[i][j] = orig[i][j];
		}
	}

	for (int k = 0; k < n; ++k) {
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j < n; ++j) {
				if (i != j && j != k && i != k) {
					if (orig[i][j] == orig[i][k] + orig[k][j]) {
						copy[i][j] = 0;
					}
				}
			}
		}
	}

	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			ans += copy[i][j];
		}
	}
	return ans / 2;
}

int main() {
	read_input();
	if (is_valid() == false) {
		printf("-1");
		return 0;
	}

	printf("%d", solve());
	return 0;
}