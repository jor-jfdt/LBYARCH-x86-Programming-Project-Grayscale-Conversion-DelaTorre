#include "header.h"
#include <windows.h>
#include <time.h>
#include <math.h>

#define NUM_RUNS 30

static double get_time_ms(LARGE_INTEGER s, LARGE_INTEGER e, LARGE_INTEGER f) {
    return (double)(e.QuadPart - s.QuadPart) * 1000.0 / (double)f.QuadPart;
}

static void run_benchmark(size_t r, size_t c, LARGE_INTEGER f) {
    size_t total_pixels = r * c;
    uint8_t *input = malloc(total_pixels * sizeof(uint8_t));
    if (!input) {
        fprintf(stderr, "Allocation failed for %llu x %llu\n",
                (unsigned long long)r, (unsigned long long)c);
        return;
    }

    double total_ms = 0.0;
    int correctness_ok = 1;
    
    for (size_t i = 0; i < total_pixels; i++) {
        input[i] = (uint8_t)(rand() % 256);
    }
    
    for (int run = 0; run < NUM_RUNS; run++) {
        LARGE_INTEGER t_start, t_end;

        QueryPerformanceCounter(&t_start);
        double *output = imgCvtGrayIntToDouble(r, c, input);
        QueryPerformanceCounter(&t_end);

        if (!output) {
            fprintf(stderr, "ASM malloc failed on run %d\n", run + 1);
            free(input);
            return;
        }

        total_ms += get_time_ms(t_start, t_end, f);
        
        if (run == 0) {
            for (size_t i = 0; i < total_pixels; i++) {
                double expected = (double)input[i] / 255.0;
                if (fabs(output[i] - expected) > 1e-9) {
                    correctness_ok = 0;
                    break;
                }
            }
        }

        free(output);
    }

    double avg_ms = total_ms / NUM_RUNS;
    printf("Size: %4llu x %-4llu (%7llu pixels) | Status: %s | Avg Time (%d runs): %.6f ms (%.3f us)\n",
           (unsigned long long)r, (unsigned long long)c,
           (unsigned long long)total_pixels,
           correctness_ok ? "PASS" : "FAIL",
           NUM_RUNS, avg_ms, avg_ms * 1000.0);

    free(input);
}

int main(void) {
    srand((unsigned int)time(NULL));

    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    printf("=== Grayscale Int-to-Double ASM Benchmark (%d runs each) ===\n\n", NUM_RUNS);

    run_benchmark(10, 10, freq);
    run_benchmark(100, 100, freq);
    run_benchmark(1000, 1000, freq);

    return 0;
}