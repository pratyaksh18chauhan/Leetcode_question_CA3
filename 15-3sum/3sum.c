#include <stdlib.h>
static int compareInts(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    int capacity = 16;
    int count = 0;
    int** result = malloc(capacity * sizeof(int*));
    int* columnSizes = malloc(capacity * sizeof(int));

    qsort(nums, numsSize, sizeof(int), compareInts);

    for (int i = 0; i < numsSize - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long sum = (long)nums[i] + nums[left] + nums[right];

            if (sum == 0) {
                if (count == capacity) {
                    capacity *= 2;
                    result = realloc(result, capacity * sizeof(int*));
                    columnSizes = realloc(columnSizes, capacity * sizeof(int));
                }

                result[count] = malloc(3 * sizeof(int));
                result[count][0] = nums[i];
                result[count][1] = nums[left];
                result[count][2] = nums[right];
                columnSizes[count] = 3;
                count++;

                left++;
                right--;

                while (left < right && nums[left] == nums[left - 1]) {
                    left++;
                }
                while (left < right && nums[right] == nums[right + 1]) {
                    right--;
                }
            } else if (sum < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    *returnSize = count;
    *returnColumnSizes = columnSizes;
    return result;
}