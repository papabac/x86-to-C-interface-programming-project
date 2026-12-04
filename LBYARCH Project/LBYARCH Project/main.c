
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#define RUNS 20

extern float dotProductC(int n, float A[], float B[]);
extern float dotProductASM(int n, float A[], float B[]);


// Compare two floating-point results
int isCorrect(float expected, float actual)
{
    float difference = fabsf(expected - actual);
    float tolerance = 1e-6f + 1e-5f * fabsf(expected);

    return isfinite(expected) &&
        isfinite(actual) &&
        difference <= tolerance;
}


// Test both kernels using a known answer
int sanityCheck(void)
{
    int n = 4;

    float A[] = { 1.0f, 2.0f, 3.0f, 4.0f };
    float B[] = { 5.0f, 6.0f, 7.0f, 8.0f };

    float expected = 70.0f;

    float sdotC = dotProductC(n, A, B);
    float sdotASM = dotProductASM(n, A, B);

    int correctC = isCorrect(expected, sdotC);
    int correctASM = isCorrect(expected, sdotASM);

    printf("\n========== SANITY CHECK ==========\n");

    printf("Expected Result : %.6f\n", expected);
    printf("C Result        : %.6f\n", sdotC);
    printf("ASM Result      : %.6f\n", sdotASM);

    printf("C Correctness   : %s\n",
        correctC ? "PASSED" : "FAILED");

    printf("ASM Correctness : %s\n",
        correctASM ? "PASSED" : "FAILED");

    return correctC && correctASM;
}


// Benchmark both kernels for one vector size
int benchmark(int exponent)
{
    int n = 1 << exponent;

    float* A = malloc((size_t)n * sizeof(float));
    float* B = malloc((size_t)n * sizeof(float));

    if (A == NULL || B == NULL)
    {
        printf("\nMemory allocation failed for 2^%d.\n",
            exponent);

        free(A);
        free(B);

        return 0;
    }

    printf("\n========================================\n");
    printf("Vector Size: 2^%d (%d elements)\n",
        exponent, n);
    printf("Initializing vectors...\n");

    // Use the same random seed for reproducibility
    srand(42);

    // Initialize random values
    for (int i = 0; i < n; i++)
    {
        A[i] = 2.0f * ((float)rand() / RAND_MAX) - 1.0f;
        B[i] = 2.0f * ((float)rand() / RAND_MAX) - 1.0f;
    }

    double reference = 0.0;

    for (int i = 0; i < n; i++)
    {
        reference += (double)A[i] * (double)B[i];
    }
    LARGE_INTEGER start, end, frequency;

    QueryPerformanceFrequency(&frequency);

    double totalTimeC = 0.0;
    double totalTimeASM = 0.0;

    float sdotC = 0.0f;
    float sdotASM = 0.0f;

    int correctRuns = 0;

    printf("Running benchmark (%d runs per kernel)...\n",
        RUNS);

    for (int i = 0; i < RUNS; i++)
    {
        if (i % 2 == 0)
        {
            // Time C kernel
            QueryPerformanceCounter(&start);

            sdotC = dotProductC(n, A, B);

            QueryPerformanceCounter(&end);

            totalTimeC +=
                (double)(end.QuadPart - start.QuadPart)
                / frequency.QuadPart;


            // Time assembly kernel
            QueryPerformanceCounter(&start);

            sdotASM = dotProductASM(n, A, B);

            QueryPerformanceCounter(&end);

            totalTimeASM +=
                (double)(end.QuadPart - start.QuadPart)
                / frequency.QuadPart;
        }
        else
        {
            // Time assembly kernel first
            QueryPerformanceCounter(&start);

            sdotASM = dotProductASM(n, A, B);

            QueryPerformanceCounter(&end);

            totalTimeASM +=
                (double)(end.QuadPart - start.QuadPart)
                / frequency.QuadPart;


            // Time C kernel second
            QueryPerformanceCounter(&start);

            sdotC = dotProductC(n, A, B);

            QueryPerformanceCounter(&end);

            totalTimeC +=
                (double)(end.QuadPart - start.QuadPart)
                / frequency.QuadPart;
        }

        // Correctness check outside timed region
        if (isCorrect(sdotC, sdotASM))
        {
            correctRuns++;
        }
    }

    // Calculate average execution time in milliseconds
    double averageTimeC = (totalTimeC / RUNS) * 1000.0;

    double averageTimeASM =
        (totalTimeASM / RUNS) * 1000.0;

    // Display results
    printf("Reference Result : %.6f\n", reference);
    printf("\nC Result         : %.6f\n", sdotC);
    printf("ASM Result       : %.6f\n", sdotASM);

    printf("C Absolute Error : %.6f\n",
        fabs(reference - (double)sdotC));

    printf("ASM Absolute Error: %.6f\n",
        fabs(reference - (double)sdotASM));

    printf("Difference       : %.6f\n",
        fabsf(sdotC - sdotASM));

    printf("Correct Runs     : %d/%d\n",
        correctRuns, RUNS);

    printf("Correctness Check: %s\n",
        correctRuns == RUNS ? "PASSED" : "FAILED");

    printf("\nC Average Time   : %.6f ms\n",
        averageTimeC);

    printf("ASM Average Time : %.6f ms\n",
        averageTimeASM);

    if (averageTimeASM > 0.0)
    {
        printf("ASM Speedup      : %.4fx\n",
            averageTimeC / averageTimeASM);
    }

    // Release allocated memory
    free(A);
    free(B);

    return 1;
}


int main(void)
{
    printf("========================================\n");
    printf("       DOT PRODUCT BENCHMARK\n");
    printf("========================================\n");

#ifdef _DEBUG
    printf("Build Mode: DEBUG\n");
#else
    printf("Build Mode: RELEASE\n");
#endif

    printf("Runs per Kernel: %d\n", RUNS);

    // Verify both kernels before benchmarking
    if (!sanityCheck())
    {
        printf("\nSanity check failed. Benchmark stopped.\n");
        return 1;
    }

    // Required vector sizes
    benchmark(20);
    benchmark(24);

    // Try the largest required vector size
    if (!benchmark(30))
    {
        printf("\nTrying reduced vector size: 2^29\n");

        if (!benchmark(29))
        {
            printf("\nTrying reduced vector size: 2^28\n");

            if (!benchmark(28))
            {
                printf("\nUnable to allocate required memory.\n");
            }
        }
    }

    printf("\n========================================\n");
    printf("Benchmark completed.\n");
    printf("========================================\n");

    return 0;
}
