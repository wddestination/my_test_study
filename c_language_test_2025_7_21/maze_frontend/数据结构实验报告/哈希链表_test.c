#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ====================== 顺序查找 ======================
int search(int A[], int x, int n) {
    int i = 0;
    while (i < n && A[i] != x)
        i++;
    if (i >= n)
        return -1;        // 查找失败
    else
        return i;         // 查找成功
}

void test_sequential_search() {
    int a[] = {2, 5, 56, 10, 12, 15, 8, 19, 25, 32};
    int i, d, n, result;
    
    printf("========== 顺序查找 ==========\n");
    printf("A数组：\n下标：");
    for (i = 0; i < 10; i++)
        printf("%3d", i);
    printf("\n值：  ");
    for (i = 0; i < 10; i++)
        printf("%3d", a[i]);
    
    // 测试1：查找存在的元素
    d = 10;
    printf("\n测试1：查找元素 %d\n", d);
    result = search(a, d, 10);
    if (result >= 0)
        printf("结果：A[%d]=%d (查找成功)\n", result, d);
    else
        printf("结果：%d未找到\n", d);
    
    // 测试2：查找不存在的元素
    d = 7;
    printf("\n测试2：查找元素 %d\n", d);
    result = search(a, d, 10);
    if (result >= 0)
        printf("结果：A[%d]=%d\n", result, d);
    else
        printf("结果：%d未找到 (查找失败)\n", d);
    printf("==============================\n\n");
}

// ====================== 快速排序 ======================
#define MAXSIZE 100

typedef struct {
    int key;
    int no;
} rectype;

typedef rectype seqlist[MAXSIZE];

int partition(seqlist r, int i, int j) {
    rectype pivot = r[i];
    while (i < j) {
        while (i < j && r[j].key >= pivot.key)
            j--;
        if (i < j) r[i] = r[j];
        while (i < j && r[i].key <= pivot.key)
            i++;
        if (i < j) r[j] = r[i];
    }
    r[i] = pivot;
    return i;
}

void quicksort(seqlist r, int low, int high) {
    int pivotpos;
    if (low < high) {
        pivotpos = partition(r, low, high);
        quicksort(r, low, pivotpos - 1);
        quicksort(r, pivotpos + 1, high);
    }
}

void test_quick_sort() {
    seqlist r;
    int i, n = 5;
    
    printf("========== 快速排序 ==========\n");
    
    // 初始化测试数据
    r[1].no = 101; r[1].key = 5;
    r[2].no = 102; r[2].key = 3;
    r[3].no = 103; r[3].key = 8;
    r[4].no = 104; r[4].key = 6;
    r[5].no = 105; r[5].key = 2;
    
    printf("排序前数据：\n");
    for (i = 1; i <= n; i++) {
        printf("编号%d: 键值%d\n", r[i].no, r[i].key);
    }
    
    quicksort(r, 1, n);
    
    printf("\n排序后结果（按键值升序）：\n");
    for (i = 1; i <= n; i++) {
        printf("编号%d: 键值%d\n", r[i].no, r[i].key);
    }
    printf("==============================\n\n");
}

// ====================== 二分查找（递归） ======================
int binary_search_recursive(int A[], int low, int high, int x) {
    if (low > high)
        return -1;
    
    int mid = (low + high) / 2;
    
    if (A[mid] == x)
        return mid;
    else if (A[mid] > x)
        return binary_search_recursive(A, low, mid - 1, x);
    else
        return binary_search_recursive(A, mid + 1, high, x);
}

void test_binary_search() {
    int A[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int n = 10, x, result;
    
    printf("========== 二分查找（递归） ==========\n");
    printf("有序数组：");
    for (int i = 0; i < n; i++)
        printf("%d ", A[i]);
    
    // 测试1：查找存在的元素
    x = 7;
    printf("\n测试1：查找元素 %d\n", x);
    result = binary_search_recursive(A, 0, n - 1, x);
    if (result != -1)
        printf("结果：元素%d在数组中的下标为：%d (查找成功)\n", x, result);
    else
        printf("结果：元素%d未找到\n", x);
    
    // 测试2：查找不存在的元素
    x = 10;
    printf("\n测试2：查找元素 %d\n", x);
    result = binary_search_recursive(A, 0, n - 1, x);
    if (result != -1)
        printf("结果：元素%d在数组中的下标为：%d\n", x, result);
    else
        printf("结果：元素%d未找到 (查找失败)\n", x);
    printf("======================================\n\n");
}

// ====================== 哈希表（链地址法） ======================
#define HASH_SIZE 11

typedef struct HashNode {
    int key;
    struct HashNode* next;
} HashNode;

HashNode* hashTable[HASH_SIZE];

int hash_function(int key) {
    return (3 * key) % HASH_SIZE;
}

void hash_insert(int key) {
    int index = hash_function(key);
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    newNode->key = key;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

int hash_search(int key, int* comparisons) {
    int index = hash_function(key);
    *comparisons = 0;
    HashNode* current = hashTable[index];
    
    while (current != NULL) {
        (*comparisons)++;
        if (current->key == key)
            return 1;  // 找到
        current = current->next;
    }
    return 0;  // 未找到
}

void display_hash_table() {
    printf("哈希表结构（链地址法）：\n");
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("[%d]: ", i);
        HashNode* current = hashTable[i];
        while (current != NULL) {
            printf("%d -> ", current->key);
            current = current->next;
        }
        printf("NULL\n");
    }
}

void test_hash_table() {
    int keys[] = {22, 41, 53, 46, 30, 13, 1, 67};
    int n = 8;
    int total_comparisons = 0;
    int comparisons;
    
    printf("========== 哈希表（链地址法） ==========\n");
    printf("关键字序列：");
    for (int i = 0; i < n; i++) {
        printf("%d ", keys[i]);
    }
    printf("\n\n");
    
    // 初始化哈希表
    for (int i = 0; i < HASH_SIZE; i++) {
        hashTable[i] = NULL;
    }
    
    // 插入所有关键字
    printf("哈希函数：H(k) = 3k MOD 11\n");
    printf("插入过程：\n");
    for (int i = 0; i < n; i++) {
        printf("  H(%d) = %d\n", keys[i], hash_function(keys[i]));
        hash_insert(keys[i]);
    }
    printf("\n");
    
    // 显示哈希表结构
    display_hash_table();
    printf("\n");
    
    // 计算查找成功的平均查找长度
    printf("查找过程：\n");
    for (int i = 0; i < n; i++) {
        hash_search(keys[i], &comparisons);
        printf("  查找 %d 的比较次数: %d\n", keys[i], comparisons);
        total_comparisons += comparisons;
    }
    
    printf("\n查找成功的平均查找长度(ASL) = %.2f\n", 
           (float)total_comparisons / n);
    printf("========================================\n\n");
}

// ====================== 冒泡排序 ======================
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void test_bubble_sort() {
    int arr[] = {5, 3, 8, 6, 2, 9, 1, 4, 7};
    int n = 9;
    
    printf("========== 冒泡排序 ==========\n");
    printf("排序前：");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    
    bubble_sort(arr, n);
    
    printf("\n排序后：");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n==============================\n\n");
}

// ====================== 选择排序 ======================
void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            int temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
    }
}

void test_selection_sort() {
    int arr[] = {64, 25, 12, 22, 11, 90, 34, 77};
    int n = 8;
    
    printf("========== 选择排序 ==========\n");
    printf("排序前：");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    
    selection_sort(arr, n);
    
    printf("\n排序后：");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n==============================\n\n");
}

// ====================== 堆排序 ======================
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && arr[left] > arr[largest])
        largest = left;
    
    if (right < n && arr[right] > arr[largest])
        largest = right;
    
    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}

void heap_sort(int arr[], int n) {
    // 构建最大堆
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    
    // 逐个提取元素
    for (int i = n - 1; i > 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
    }
}

void test_heap_sort() {
    int arr[] = {4, 10, 3, 5, 1, 9, 7, 2, 8, 6};
    int n = 10;
    
    printf("========== 堆排序 ==========\n");
    printf("排序前：");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    
    heap_sort(arr, n);
    
    printf("\n排序后：");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n============================\n\n");
}

// ====================== 主函数 ======================
int main() {
    printf("=====================================================\n");
    printf("         数据结构实验：查找和排序 - 程序运行\n");
    printf("=====================================================\n\n");
    
    // 运行所有实验功能
    test_sequential_search();
    test_quick_sort();
    test_binary_search();
    test_hash_table();
    test_bubble_sort();
    test_selection_sort();
    test_heap_sort();
    
    printf("=====================================================\n");
    printf("                 所有实验程序运行完毕\n");
    printf("=====================================================\n");
    
    return 0;
}