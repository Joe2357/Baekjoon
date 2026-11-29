int main() {
	int t = 1;

	while (1) {
		int n, temp;
		scanf("%d", &n);
		if (n == 0) {
			break;
		}
		for (int i = 0; i < n; ++i) {
			scanf("%d", &temp);
		}
		printf("Case %d: Sorting... done!\n", t++);
	}
	return 0;
}