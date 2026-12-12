#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t max_size(size_t a, size_t b)
{
    return (a > b) ? a : b;
}
void print_array(int array[], size_t n)
{
    for (size_t i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}
bool binary_search(int array[], size_t n, int key, size_t* index_out)
{
    if (array == NULL || index_out == NULL) {
        return false;
    }
    size_t low = 0;
    size_t high = n;

    while (low < high) {
        size_t mid = low + (high - low) / 2;

        if (array[mid] == key) {
            *index_out = mid;
            return true;
        }
        if (key < array[mid]) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    return false;
}
void divide_and_conquer(void)
{
    int array[] = { 1, 3, 5, 7, 9, 11, 13 };
    size_t n = sizeof(array) / sizeof(array[0]);
    int key = 7;
    size_t index;

    if (binary_search(array, n, key, &index)) {
        printf("index: %zu\n", index);
    }
}
typedef struct {
    int id;
    double weight;
    double value;
    double ratio;
} Item;

bool fractional_knapsack(Item items[], size_t n, double capacity, double* max_value_out)
{
    if (items == NULL || capacity < 0.0 || max_value_out == NULL) {
        return false;
    }
    *max_value_out = 0.0;

    for (size_t i = 0; i < n; i++) {
        if (items[i].weight <= 0.0 || items[i].value < 0.0) {
            return false;
        }
        items[i].ratio = items[i].value / items[i].weight;
    }
    for (size_t i = 1; i < n; i++) {
        Item key = items[i];
        size_t j = i;

        while (j > 0 && items[j - 1].ratio < key.ratio) {
            items[j] = items[j - 1];
            j--;
        }
        items[j] = key;
    }
    for (size_t i = 0; i < n && capacity > 0.0; i++) {
        const double fraction = (items[i].weight <= capacity)
                                    ? 1.0
                                    : capacity / items[i].weight;
        double obtained_value = items[i].value * fraction;

        *max_value_out += obtained_value;
        capacity -= items[i].weight * fraction;

        printf("item %d: value = %.2f, selected = %.2f%%, obtained value = %.2f\n",
               items[i].id, items[i].value, fraction * 100.0, obtained_value);
    }
    return true;
}
void greedy_algorithm(void)
{
    Item items[] = {
        { 1, 10.0, 60.0, 0.0 },
        { 2, 20.0, 100.0, 0.0 },
        { 3, 30.0, 120.0, 0.0 },
        { 4, 5.0, 50.0, 0.0 },
        { 5, 15.0, 45.0, 0.0 }
    };
    size_t n = sizeof(items) / sizeof(items[0]);
    double capacity = 50.0;
    double max_value;

    if (fractional_knapsack(items, n, capacity, &max_value)) {
        printf("max value: %.2f\n", max_value);
    }
}
bool fibonacci(size_t index, int* value_out)
{
    if (value_out == NULL) {
        return false;
    }
    if (index == 0) {
        *value_out = 0;
        return true;
    }
    int prev = 1;
    int current = 1;

    for (size_t i = 2; i < index; i++) {
        int next = prev + current;
        prev = current;
        current = next;
    }
    *value_out = current;

    return true;
}
bool max_subarray_sum(int array[], size_t n, int* max_sum_out, size_t* low_out, size_t* high_out)
{
    if (array == NULL || max_sum_out == NULL || low_out == NULL || high_out == NULL || n == 0) {
        return false;
    }
    *low_out = 0;
    *high_out = 1;
    size_t prev_low = 0;
    *max_sum_out = array[0];
    int prev_max_sum = array[0];

    for (size_t i = 1; i < n; i++) {
        if (prev_max_sum <= 0) {
            prev_max_sum = array[i];
            prev_low = i;
        } else {
            prev_max_sum += array[i];
        }
        if (prev_max_sum > *max_sum_out) {
            *max_sum_out = prev_max_sum;
            *low_out = prev_low;
            *high_out = i + 1;
        }
    }
    return true;
}
bool create_table(size_t** table_out[], size_t m, size_t n, size_t initial)
{
    if (table_out == NULL) {
        return false;
    }
    if (m == 0 || n == 0) {
        return false;
    }
    *table_out = NULL;
    size_t** table = malloc(m * sizeof(*table));
    if (table == NULL) {
        return false;
    }
    for (size_t i = 0; i < m; i++) {
        table[i] = malloc(n * sizeof(*table[i]));

        if (table[i] == NULL) {

            for (size_t j = 0; j < i; j++) {
                free(table[j]);
            }
            free(table);
            return false;
        }
        for (size_t j = 0; j < n; j++) {
            table[i][j] = initial;
        }
    }
    *table_out = table;

    return true;
}
bool matrix_chain_order(size_t dims[], size_t n, size_t* min_cost_out, size_t** splits_out[])
{
    if (dims == NULL || n == 0 || min_cost_out == NULL || splits_out == NULL) {
        return false;
    }
    *min_cost_out = 0;
    *splits_out = NULL;

    size_t** costs = NULL;
    if (create_table(&costs, n, n, 0) == false) {
        return false;
    }
    size_t** splits = NULL;
    if (create_table(&splits, n, n, 0) == false) {
        for (size_t i = 0; i < n; i++) {
            free(costs[i]);
        }
        free(costs);
        return false;
    }
    for (size_t length = 2; length <= n; length++) {
        for (size_t i = 0; i < n - length + 1; i++) {
            size_t j = i + length - 1;
            costs[i][j] = SIZE_MAX;

            for (size_t k = i; k < j; k++) {
                size_t left = costs[i][k];
                size_t right = costs[k + 1][j];
                size_t cost = left + right + dims[i] * dims[k + 1] * dims[j + 1];

                if (cost < costs[i][j]) {
                    costs[i][j] = cost;
                    splits[i][j] = k;
                }
            }
        }
    }
    *min_cost_out = costs[0][n - 1];
    *splits_out = splits;

    for (size_t i = 0; i < n; i++) {
        free(costs[i]);
    }
    free(costs);

    return true;
}
void print_matrix_optimal(size_t* splits[], size_t i, size_t j)
{
    if (i == j) {
        printf("A%zu", i);
        return;
    }
    size_t k = splits[i][j];

    printf("(");
    print_matrix_optimal(splits, i, k);
    printf(" * ");
    print_matrix_optimal(splits, k + 1, j);
    printf(")");
}
bool l_c_s(char x[], char y[], size_t* length_out, char* sequence_out[])
{
    if (x == NULL || y == NULL || length_out == NULL) {
        return false;
    }
    *length_out = 0;
    if (sequence_out != NULL) {
        *sequence_out = NULL;
    }
    size_t m = strlen(x);
    size_t n = strlen(y);
    size_t** dp = NULL;

    size_t rows = m + 1;
    size_t cols = n + 1;
    if (create_table(&dp, rows, cols, 0) == false) {
        return false;
    }
    for (size_t i = 1; i < rows; i++) {
        for (size_t j = 1; j < cols; j++) {
            if (x[i - 1] == y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max_size(dp[i][j - 1], dp[i - 1][j]);
            }
        }
    }
    size_t length = dp[m][n];

    if (sequence_out != NULL) {
        *sequence_out = NULL;
        char* sequence = malloc((length + 1) * sizeof(*sequence));
        if (sequence == NULL) {
            for (size_t i = 0; i < rows; i++) {
                free(dp[i]);
            }
            free(dp);
            return false;
        }
        size_t i = m;
        size_t j = n;
        size_t k = length;
        sequence[k] = '\0';

        while (i > 0 && j > 0) {
            if (x[i - 1] == y[j - 1]) {
                sequence[--k] = x[i - 1];
                i--;
                j--;
            } else if (dp[i][j - 1] >= dp[i - 1][j]) {
                j--;
            } else {
                i--;
            }
        }
        *sequence_out = sequence;
    }
    *length_out = length;
    for (size_t i = 0; i < rows; i++) {
        free(dp[i]);
    }
    free(dp);

    return true;
}
void dynamic_programming(void)
{
    size_t dp = 3;

    switch (dp) {
    case 0: {
        size_t index = 5;
        int value;

        if (fibonacci(index, &value)) {
            printf("%d\n", value);
        }
        break;
    }
    case 1: {
        int array[] = { -2, 1, -3, 4, -1, 2, 1, -5, 4 };
        size_t n = sizeof(array) / sizeof(array[0]);
        int max_sum;
        size_t low;
        size_t high;

        if (max_subarray_sum(array, n, &max_sum, &low, &high)) {
            printf("max subarray sum: %d\n", max_sum);
            printf("subarray: ");
            for (size_t i = low; i < high; i++) {
                printf("%d ", array[i]);
            }
            printf("\n");
        }
        break;
    }
    case 2: {
        size_t dims[] = { 10, 20, 30, 40, 50 };
        size_t min_cost;
        size_t n = sizeof(dims) / sizeof(dims[0]) - 1;

        size_t** splits = NULL;
        if (matrix_chain_order(dims, n, &min_cost, &splits)) {
            printf("min cost: %zu\n", min_cost);
            print_matrix_optimal(splits, 0, n - 1);
            printf("\n");

            for (size_t i = 0; i < n; i++) {
                free(splits[i]);
            }
            free(splits);
        }
        break;
    }
    case 3: {
        char x[] = "abc";
        char y[] = "bacde";
        size_t length;
        char* sequence = NULL;

        if (l_c_s(x, y, &length, &sequence)) {
            printf("Length of LCS is %zu\n", length);
            printf("LCS: %s\n", sequence);

            free(sequence);
        }
        break;
    }
    }
}
void backtracking(void)
{
}
int main(void)
{
    size_t paradigm = 2;

    switch (paradigm) {
    case 0:
        divide_and_conquer();
        break;
    case 1:
        greedy_algorithm();
        break;
    case 2:
        dynamic_programming();
        break;
    case 3:
        backtracking();
        break;
    }
    return 0;
}