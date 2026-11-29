#include <stdio.h>

// 이 문제의 정답은 카탈란 수와 같다
// (의 갯수가 )보다 항상 같거나 많게 유지하는 dp로도 해결 가능하다

#define MAX_IDX (5000 / 2)
const int MOD = (int)(1e9 + 7);

int dp[MAX_IDX + 1][MAX_IDX + 1];

void init() {
	dp[0][0] = 1;
	for (int i = 1; i <= MAX_IDX; ++i) {
		dp[i][0] = dp[i - 1][0] % MOD;
		for (int j = 1; j <= i; ++j) {
			dp[i][j] = (dp[i - 1][j] + dp[i][j - 1]) % MOD;
		}
	}
	return;
}

int main() {
	init();
	int t;
	scanf("%d", &t);
	while (t--) {
		int l;
		scanf("%d", &l);
		if (l % 2 != 0) {
			printf("0\n");
		} else {
			printf("%d\n", dp[l / 2][l / 2]);
		}
	}
	return 0;
}