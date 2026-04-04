//#define _CRT_SECURE_NO_WARNINGS 1
//#include <stdio.h>
//#include <stdlib.h>
//
//// 双向链表节点定义
//typedef struct Node {
//    int key, val;           // key-value 数据
//    struct Node* prior;     // 前驱指针（双向链表）
//    struct Node* next;      // 后继指针（双向链表）
//    struct Node* hnext;     // 哈希链指针（解决哈希冲突）
//} Node, * DLinklist;
//
//// 创建一个新节点
//Node* CreateNode(int key, int val) {
//    Node* node = (Node*)malloc(sizeof(Node));
//    node->key = key;
//    node->val = val;
//
//    // 初始化所有指针为空
//    node->prior = node->next = node->hnext = NULL;
//    return node;
//}
//
//// 哈希表定义
//#define HASH_SIZE 10007   // 选质数，减少冲突
//
//Node* hashTable[HASH_SIZE];   // 哈希桶数组
//
//// LRU全局变量
//Node* head, * tail;   // 双向链表的头尾哨兵节点
//int capacity;         // 缓存容量
//int size;             // 当前元素个数
//
//// 从链表中删除一个节点
//void removeNode(Node* node) {
//    node->prior->next = node->next;
//    node->next->prior = node->prior;
//}
//
//
//// 将节点插入到链表头部（表示最近使用）
//void addNodeToHead(Node* node) {
//    node->next = head->next;
//    node->prior = head;
//
//    head->next->prior = node;
//    head->next = node;
//}
//
//// 哈希查找
//Node* findNode(int key) {
//    int idx = abs(key) % HASH_SIZE;   // 计算哈希位置
//
//    Node* p = hashTable[idx];
//
//    // 遍历哈希链（链地址法）
//    while (p) {
//        if (p->key == key)
//            return p;
//        p = p->hnext;
//    }
//    return NULL;   // 未找到
//}
//
//// get 操作
//int get(int key) {
//    Node* node = findNode(key);
//
//    if (!node)
//        return -1;
//
//    // 更新为最近使用
//    removeNode(node);
//    addNodeToHead(node);
//
//    return node->val;
//}
//
//// put 操作
//void put(int key, int value) {
//    int idx = abs(key) % HASH_SIZE;
//
//    Node* node = findNode(key);
//
//    // 情况1：key已存在
//    if (node) {
//        node->val = value;
//
//        // 移到头部（最近使用）
//        removeNode(node);
//        addNodeToHead(node);
//        return;
//    }
//
//    // 情况2：key不存在 → 新建节点
//    Node* newNode = CreateNode(key, value);
//
//    // 插入链表头
//    addNodeToHead(newNode);
//
//    // 插入哈希表（头插法）
//    newNode->hnext = hashTable[idx];
//    hashTable[idx] = newNode;
//
//    size++;
//
//    // 超出容量 → 删除尾节点
//    if (size > capacity) {
//        Node* del = tail->prior;   // 最久未使用节点
//
//        removeNode(del);
//
//        // 从哈希表中删除该节点
//        int del_idx = abs(del->key) % HASH_SIZE;
//
//        Node* cur = hashTable[del_idx];
//        Node* pre = NULL;
//
//        while (cur) {
//            if (cur->key == del->key) {
//                if (pre == NULL)
//                    hashTable[del_idx] = cur->hnext;
//                else
//                    pre->hnext = cur->hnext;
//                break;
//            }
//            pre = cur;
//            cur = cur->hnext;
//        }
//
//        free(del);
//        size--;
//    }
//}
//
//// 初始化LRU
//void LRUInit(int cap) {
//    capacity = cap;
//    size = 0;
//
//    // 创建头尾头尾节点
//    head = CreateNode(0, 0);
//    tail = CreateNode(0, 0);
//
//    head->next = tail;
//    tail->prior = head;
//
//    // 初始化哈希表
//    for (int i = 0; i < HASH_SIZE; i++)
//        hashTable[i] = NULL;
//}
//
//int main() {
//    int cap;
//
//    printf("请输入缓存容量 capacity：");
//    scanf("%d", &cap);
//
//    LRUInit(cap);
//
//    int n;
//    printf("请输入操作次数：");
//    scanf("%d", &n);
//
//    printf("请依次输入 %d 个操作（格式：get key 或 put key val）：\n", n);
//
//    char op[10];
//
//    //用数组保存所有输出结果（避免边输入边输出）
//    char result[1000][20];
//    int idx = 0;
//
//    for (int i = 0; i < n; i++) {
//        scanf("%s", op);
//
//        // get 操作
//        if (op[0] == 'g') {
//            int key;
//            scanf("%d", &key);
//
//            int val = get(key);
//
//            sprintf(result[idx++], "%d", val);
//        }
//        // put 操作
//        else {
//            int key, val;
//            scanf("%d%d", &key, &val);
//
//            put(key, val);
//
//            sprintf(result[idx++], "null");
//        }
//    }
//
//    // 统一输出
//    printf("[");
//
//    for (int i = 0; i < idx; i++) {
//        printf("%s", result[i]);
//        if (i != idx - 1)
//            printf(",");
//    }
//
//    printf("]\n");
//
//    return 0;
//}