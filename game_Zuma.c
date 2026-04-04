//#define _CRT_SECURE_NO_WARNINGS 1
//
//#include <stdio.h>
//#include <stdlib.h>
//
//// 双向链表节点定义
//typedef struct DNode {
//	char data;                  // 当前珠子的颜色
//	struct DNode* prior;        // 前驱指针
//	struct DNode* next;         // 后继指针
//} DNode, * DLinklist;
//
//
//// 初始化双向链表（带头结点）
//int InitDLinkList(DLinklist* L) {
//	*L = (DNode*)malloc(sizeof(DNode));
//	if (*L == NULL)
//		return 0;
//	(*L)->prior = NULL;
//	(*L)->next = NULL;
//	return 1;
//}
//
//
//// 在第 i 个位置插入元素 e（0-based）
//// 思想：找到第 i 个位置的“前驱节点”，在其后插入
//int ListInsert(DLinklist L, int i, char e) {
//	if (i < 0)
//		return 0;
//
//	DNode* p = L;   // 从头结点开始
//	int j = 0;
//
//	// 找到第 i 个位置的前驱节点
//	while (p->next != NULL && j < i) {
//		p = p->next;
//		j++;
//	}
//
//	// 创建新节点
//	DNode* s = (DNode*)malloc(sizeof(DNode));
//	s->data = e;
//
//	// 插入操作（双向链表标准插入）
//	s->next = p->next;
//	if (p->next)
//		p->next->prior = s;
//	s->prior = p;
//	p->next = s;
//
//	return 1;
//}
//
//
//// 将输入的字符串转换为双向链表
//void StrToDLinkList(DLinklist L) {
//	DNode* tail = L;   // 尾指针
//	char ch;
//
//	printf("请输入：\n");
//	// 逐字符读取，直到遇到换行
//	while (scanf("%c", &ch) == 1 && ch != '\n') {
//		DNode* s = (DNode*)malloc(sizeof(DNode));
//		s->data = ch;
//
//		// 尾插法
//		s->next = NULL;
//		s->prior = tail;
//		tail->next = s;
//
//		tail = s;
//	}
//}
//
//
//// 将链表内容保存到字符串（用于延迟输出）
//void SaveLinklist(DLinklist L, char* str) {
//	DNode* p = L->next;
//	int i = 0;
//
//	// 如果链表为空，输出 "-"
//	if (p == NULL) {
//		str[0] = '-';
//		str[1] = '\0';
//		return;
//	}
//
//	// 遍历链表存入字符串
//	while (p != NULL) {
//		str[i++] = p->data;
//		p = p->next;
//	}
//	str[i] = '\0';  // 字符串结束标志
//}
//
//
//// 检查并删除连续 >=3 的相同颜色珠子（含连锁反应）
//void CheckAndRemove(DLinklist L) {
//	DNode* p, * left, * right;
//	char c;
//	int flag;
//
//	do {
//		flag = 0;              // 是否发生删除
//		p = L->next;
//
//		// 至少要有3个节点才可能消除
//		while (p != NULL && p->next != NULL && p->next->next != NULL) {
//
//			// 发现连续三个相同
//			if (p->data == p->next->data && p->next->data == p->next->next->data) {
//				flag = 1;
//				c = p->data;
//
//				// 向左扩展
//				left = p;
//				while (left->prior != L && left->prior->data == c)
//					left = left->prior;
//
//				// 向右扩展
//				right = p->next->next;
//				while (right->next != NULL && right->next->data == c)
//					right = right->next;
//
//				// 记录删除区间前后节点
//				DNode* pre = left->prior;
//				DNode* nxt = right->next;
//
//				// 删除区间 [left, right]
//				DNode* temp = left;
//				DNode* nextDel;
//				while (temp != right) {
//					nextDel = temp->next;
//					free(temp);
//					temp = nextDel;
//				}
//				free(right);
//
//				// 重新连接链表
//				if (pre != NULL)
//					pre->next = nxt;
//				else
//					L->next = nxt;
//
//				if (nxt != NULL)
//					nxt->prior = pre;
//
//				// 从头重新检查（处理连锁反应）
//				p = L->next;
//			}
//			else {
//				p = p->next;
//			}
//		}
//	} while (flag);   // 如果发生过删除，继续检查
//}
//
//
//// 获取当前链表长度（用于动态分配空间）
//int GetLength(DLinklist L) {
//	int len = 0;
//	DNode* p = L->next;
//	while (p) {
//		len++;
//		p = p->next;
//	}
//	return len;
//}
//
//
//int main() {
//	DLinklist L;
//	InitDLinkList(&L);
//
//	// 构建初始珠子序列
//	StrToDLinkList(L);
//
//	int n, k;
//	char ch;
//
//	scanf("%d", &n);
//
//	// 动态申请结果数组（每一步一个字符串）
//	char** result = (char**)malloc(n * sizeof(char*));
//
//	for (int i = 0; i < n; i++) {
//		scanf("%d %c", &k, &ch);
//
//		// 插入新珠子
//		ListInsert(L, k, ch);
//
//		// 检查并消除（可能连锁）
//		CheckAndRemove(L);
//
//		// 根据当前链表长度分配刚好够用的空间
//		int len = GetLength(L);
//		result[i] = (char*)malloc((len + 2) * sizeof(char));
//		// +2 用于存 '-' 和 '\0'
//
//		// 保存当前结果
//		SaveLinklist(L, result[i]);
//	}
//
//	printf("输出：\n");
//	// 统一输出结果
//	for (int i = 0; i < n; i++) {
//		printf("%s\n", result[i]);
//	}
//
//	// 释放所有动态内存
//	for (int i = 0; i < n; i++) {
//		free(result[i]);
//	}
//	free(result);
//
//	return 0;
//}