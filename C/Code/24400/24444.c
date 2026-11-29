#include <stdio.h>
#include <stdlib.h>

typedef char bool;
const bool true = 1;
const bool false = 0;

typedef struct ListNode {
	int idx;
	struct ListNode* next;
} ListNode;
typedef struct Edge {
	int x, y;
} Edge;

#define MAX_IDX (int)(1e5)
#define MAX_EDGE (int)(2e5)

ListNode* map[MAX_IDX + 1];
Edge edges[MAX_EDGE];
bool visit[MAX_IDX + 1 + 1];
int n, m, r;

int ans[MAX_IDX + 1];
int visit_order = 1;

ListNode* createNewNode(int idx) {
	ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
	newNode->idx = idx;
	newNode->next = NULL;
	return newNode;
}

int desc(const void* a, const void* b) {
	Edge* edgeA = (Edge*)a;
	Edge* edgeB = (Edge*)b;

	if (edgeA->x > edgeB->x) {
		return -1;
	} else if (edgeA->x < edgeB->x) {
		return 1;
	} else {
		if (edgeA->y > edgeB->y) {
			return -1;
		} else if (edgeA->y < edgeB->y) {
			return 1;
		} else {
			return 0;
		}
	}
}

void read_input() {
	scanf("%d %d %d", &n, &m, &r);
	for (int i = 0; i < m; ++i) {
		scanf("%d %d", &edges[i].x, &edges[i].y);
	}

	qsort(edges, m, sizeof(Edge), desc); // 내림차순 정렬해서 map에 정순으로 넣을 수 있음

	// map에 정순으로 넣기
	for (int i = 0; i < m; ++i) {
		int x = edges[i].x;
		int y = edges[i].y;

		ListNode* newNodeX = createNewNode(y);
		newNodeX->next = map[x];
		map[x] = newNodeX;

		ListNode* newNodeY = createNewNode(x);
		newNodeY->next = map[y];
		map[y] = newNodeY;
	}

	return;
}

int queue[MAX_IDX + 1];
int front = 0, rear = 0;

void enqueue(int idx) {
	queue[rear++] = idx;
	return;
}

int dequeue() {
	return queue[front++];
}

void bfs(int start) {
	visit[start] = true;
	ans[start] = visit_order++;

	enqueue(start); // 시작 노드를 큐에 넣기
	while (front < rear) {
		int u = dequeue();
		for (ListNode* cur = map[u]; cur != NULL; cur = cur->next) {
			int v = cur->idx;
			if (visit[v] == false) {
				visit[v] = true;
				ans[v] = visit_order++;
				enqueue(v);
			}
		}
	}
	return;
}

void print_result() {
	for (int i = 1; i <= n; ++i) {
		printf("%d\n", ans[i]);
	}
	return;
}

int main() {
	read_input();
	bfs(r); // 시작지점이 정해진 상태에서의 bfs 진행
	print_result();
	return 0;
}