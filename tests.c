#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <memory.h>
#include <time.h>

#define FNT_IMPL
#define FNT_BITS 64
#define FNT_SLOW_TRIG
#include "fnt.c"

#define TEST_COUNTS 1000000
// #define TEST_COUNTS 100

typedef struct testCase {
    const char* name;
    float precision;
    float min, max;
    float (*mathFunc)(float);
    fnt   (*fntFunc)(fnt);
} TestCase;

typedef struct testInfo {
    fnt rands[TEST_COUNTS];
    float expecteds[TEST_COUNTS];
} TestInfo;

unsigned run_case(TestCase t);

float randf(float min, float max) {
    return min + (float)rand() / RAND_MAX * (max - min);
}

TestInfo* testInfo;

int main() {
    srand(123);

    testInfo = malloc(sizeof(TestInfo));

    printf("\n\nMIN: %d, MAX: %d\n\n", (int)FNT_MINVAL, (int)FNT_MAXVAL);

    TestCase cases[] = {
        { "sqrt", 0.001f, 0.001f,     (float)FNT_MAXVAL, sqrtf, fnt_sqrt },
        { "cos",  0.01f,  FNT_MINVAL, (float)FNT_MAXVAL, cosf,  fnt_cos  },
        { "sin",  0.01f,  FNT_MINVAL, (float)FNT_MAXVAL, sinf,  fnt_sin  },
        { "tan",  0.01f,  FNT_MINVAL, (float)FNT_MAXVAL, tanf,  fnt_tan  },
    };

    for (int i = 0; i < sizeof cases / sizeof cases[0]; i += 1) {
        printf("Preparing '%s'\n", cases[i].name);
        for (int j = 0; j < TEST_COUNTS; j += 1) {
            const float r = randf(cases[i].min, cases[i].max);
            testInfo->rands[j] = FNT_ROUND_CONST(r);
            testInfo->expecteds[j] = cases[i].mathFunc(r);
        }
        printf("Running   '%s'\n", cases[i].name);

        const int iterations = 3;
        double avgTime = 0.0;
        uint64_t avgCorrect = 0;

        for (int j = 0; j < iterations; j += 1) {
            struct timespec start;
            clock_gettime(CLOCK_MONOTONIC, &start);
    
            avgCorrect += run_case(cases[i]);
    
            struct timespec end;
            clock_gettime(CLOCK_MONOTONIC, &end);
    
            avgTime += (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
        
            printf("Completed %d / %d\n", j + 1, iterations);
        }

        avgCorrect /= iterations;
        avgTime /= iterations;

        printf(" > %s: %lu / %d (%.2f%%), %f seconds avg\n\n",
            cases[i].name, avgCorrect, TEST_COUNTS, (double)avgCorrect / TEST_COUNTS * 100, avgTime);
    }

    printf("\n\n");

    free(testInfo);

    return 0;
}

unsigned run_case(TestCase t) {
    unsigned correct = 0;

    for (int i = 0; i < TEST_COUNTS; i += 1) {
        const fnt f = t.fntFunc(testInfo->rands[i]);
        // printf(" %s(%.3f) = %.3f (%.3f)\n", t.name, x, c, FNT_TO_FLOAT(f));
        if (fabsf(FNT_TO_FLOAT(f) - testInfo->expecteds[i]) < t.precision) {
            correct += 1;
        }
    }

    return correct;
}
