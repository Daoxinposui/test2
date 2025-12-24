
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {          // 需要n-1轮
        for (int j = 0; j < n-i-1; j++) {    // 每轮比较的次数减少
            if (arr[j] > arr[j+1]) {         // 如果前面的数比后面大
                // 交换它们
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        // 1. 找到从i到n-1的最小值的索引
        int min_idx = i;  // 假设i位置是最小值
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;  // 找到更小的
            }
        }
        
        // 2. 把最小值交换到i位置
        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
    }
}
void generate_random_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;  // 生成0-999的随机数
    }
}

void test_different_sizes() {
    int sizes[] = {1000, 5000, 10000, 50000};  // 四种规模
    
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        int* arr = (int*)malloc(n * sizeof(int));
        
        generate_random_array(arr, n);
        
        // 测试冒泡排序
        clock_t start = clock();
        bubble_sort(arr, n);
        clock_t end = clock();
        double time_bubble = ((double)(end-start))/CLOCKS_PER_SEC;
        
        // 重新生成数据（重要！）
        generate_random_array(arr, n);
        
        // 测试选择排序
        start = clock();
        selection_sort(arr, n);
        end = clock();
        double time_selection = ((double)(end-start))/CLOCKS_PER_SEC;
         printf("规模%d: 冒泡%.4f秒, 选择%.4f秒\n", 
               n, time_bubble, time_selection);
        
        free(arr);
    }
}

int main() {
    srand(time(NULL));  // 初始化随机数种子
    
    printf("=== 排序算法性能比较 ===\n");
    printf("数据规模 | 冒泡排序(秒) | 选择排序(秒)\n");
    printf("--------|--------------|-------------\n");
    
    test_different_sizes();
    
    return 0;
}