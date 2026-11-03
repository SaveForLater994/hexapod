#include<stdio.h>
#include<time.h>
#include<math.h>


#define BENCHMARK_START(name, count) \
    float avg_time_bm = 0; \
    for(int i = 0; i < count; i++) { \
        clock_t start = clock(); 

#define BENCHMARK_END(name, count) \
    clock_t end = clock(); \
    clock_t ticks = (end - start); \
    avg_time_bm += (float)ticks; \
    } \
    printf("%s took an average of %f ticks to execute.\n", name, avg_time_bm / count);


int main() {
    BENCHMARK_START("Hello World Benchmark", 1024);
    for(int i = 0; i < 1000; i++) {
       volatile float f = sin(0.5);
    }
    BENCHMARK_END("Hello World Benchmark", 1024);
    return 0;
}


