/*
 * stats.c - Basic Statistics Calculator (Procedural Approach)
 *
 * Calculates mean, median, and mode for a list of integers.
 * Demonstrates procedural programming in C with manual memory management.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/*  Comparison function for qsort                                     */
/* ------------------------------------------------------------------ */
int compare_ints(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

/* ------------------------------------------------------------------ */
/*  Mean – returns the arithmetic average                              */
/* ------------------------------------------------------------------ */
double calculate_mean(const int *data, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum / size;
}

/* ------------------------------------------------------------------ */
/*  Median – returns the middle value of the sorted list               */
/* ------------------------------------------------------------------ */
double calculate_median(int *data, int size) {
    /* Sort a copy so we don't mutate the caller's array */
    int *sorted = (int *)malloc(size * sizeof(int));
    if (!sorted) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    memcpy(sorted, data, size * sizeof(int));
    qsort(sorted, size, sizeof(int), compare_ints);

    double median;
    if (size % 2 == 0) {
        median = (sorted[size / 2 - 1] + sorted[size / 2]) / 2.0;
    } else {
        median = sorted[size / 2];
    }
    free(sorted);
    return median;
}

/* ------------------------------------------------------------------ */
/*  Mode – prints the most frequently occurring integer(s)             */
/*  Returns the count of modes found via *mode_count.                  */
/* ------------------------------------------------------------------ */
int *calculate_mode(const int *data, int size, int *mode_count, int *max_freq) {
    /* Sort a working copy to group identical values */
    int *sorted = (int *)malloc(size * sizeof(int));
    int *modes  = (int *)malloc(size * sizeof(int));
    if (!sorted || !modes) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    memcpy(sorted, data, size * sizeof(int));
    qsort(sorted, size, sizeof(int), compare_ints);

    *max_freq   = 0;
    *mode_count = 0;

    int i = 0;
    while (i < size) {
        int current = sorted[i];
        int freq = 0;
        while (i < size && sorted[i] == current) {
            freq++;
            i++;
        }
        if (freq > *max_freq) {
            *max_freq   = freq;
            *mode_count = 0;
            modes[(*mode_count)++] = current;
        } else if (freq == *max_freq) {
            modes[(*mode_count)++] = current;
        }
    }

    free(sorted);
    return modes;     /* caller must free this */
}

/* ------------------------------------------------------------------ */
/*  Display helper                                                     */
/* ------------------------------------------------------------------ */
void print_array(const int *data, int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", data[i]);
        if (i < size - 1) printf(", ");
    }
    printf("]\n");
}

/* ------------------------------------------------------------------ */
/*  Main                                                               */
/* ------------------------------------------------------------------ */
int main(void) {
    int dataset[] = {4, 7, 2, 7, 1, 3, 4, 7, 5, 4};
    int size = sizeof(dataset) / sizeof(dataset[0]);

    printf("===========================================\n");
    printf("   Statistics Calculator (C - Procedural)\n");
    printf("===========================================\n\n");

    printf("Dataset: ");
    print_array(dataset, size);
    printf("\n");

    /* Mean */
    double mean = calculate_mean(dataset, size);
    printf("Mean:    %.2f\n", mean);

    /* Median */
    double median = calculate_median(dataset, size);
    printf("Median:  %.2f\n", median);

    /* Mode */
    int mode_count, max_freq;
    int *modes = calculate_mode(dataset, size, &mode_count, &max_freq);
    printf("Mode:    ");
    for (int i = 0; i < mode_count; i++) {
        printf("%d", modes[i]);
        if (i < mode_count - 1) printf(", ");
    }
    printf(" (frequency: %d)\n", max_freq);

    free(modes);

    printf("\n--- Additional test with even-length dataset ---\n\n");

    int dataset2[] = {10, 20, 30, 40, 50, 60};
    int size2 = sizeof(dataset2) / sizeof(dataset2[0]);

    printf("Dataset: ");
    print_array(dataset2, size2);
    printf("\n");
    printf("Mean:    %.2f\n", calculate_mean(dataset2, size2));
    printf("Median:  %.2f\n", calculate_median(dataset2, size2));

    int mc2, mf2;
    int *modes2 = calculate_mode(dataset2, size2, &mc2, &mf2);
    printf("Mode:    ");
    for (int i = 0; i < mc2; i++) {
        printf("%d", modes2[i]);
        if (i < mc2 - 1) printf(", ");
    }
    printf(" (frequency: %d)\n", mf2);
    free(modes2);

    return 0;
}
