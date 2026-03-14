#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

// Define a struct for thread specific data.
typedef struct
{
    int start;
    int end;
    int primeCount;
} ThreadData;

void* find_primes(void*);
bool is_prime(int);

// Added test comment.
int main()
{
    // Get the systems logical processor count.
    long logicalProcessors = sysconf(_SC_NPROCESSORS_ONLN);

    printf("Machine Specs\nLogical Processors: %ld\n------------------------\n\n", logicalProcessors);

    struct timespec startTime;
    struct timespec endTime;
    int numberOfThreads = 1;
    char mode;

    // Prompt user for execution mode.
    printf("Run single-threaded (s) or multi-threaded (m): ");
    scanf(" %c", &mode);
    mode = tolower(mode);

    if (mode == 's')
    {
        printf("\nFinding prime numbers between 1 & 500,000 on 1 thread...\n\n");
    }
    else if (mode == 'm')
    {
        // Set the number of threads to logical processor amount.
        numberOfThreads = (int)logicalProcessors;

        printf("\nFinding prime numbers between 1 & 500,000 on %d threads...\n\n", numberOfThreads);
    }

    // Create arrays for threads and their data.
    pthread_t threadArray[numberOfThreads];
    ThreadData threadDataArray[numberOfThreads];

    int min = 5;
    int max = 500000;
    int totalNumbers = max - min + 1;
    int baseSize = totalNumbers / numberOfThreads;

    // Start timer.
    clock_gettime(CLOCK_MONOTONIC, &startTime);

    // Inititalize thread data and create the threads.
    for (int i = 0; i < numberOfThreads; i++)
    {
        int start = min + i * baseSize;
        int end = 0;

        if (i == numberOfThreads - 1)
        {
            end = max;
        }
        else
        {
            end = start + baseSize - 1;
        }

        threadDataArray[i] = (ThreadData){.start = start, .end = end, .primeCount = 0};

        // Creates thread passing the function of execution in.
        pthread_create(&threadArray[i], NULL, find_primes, &threadDataArray[i]);
    }

    // Join each thread back to the main thread once completed.
    for (int i = 0; i < numberOfThreads; i++)
    {
        pthread_join(threadArray[i], NULL);
    }

    // Stop timer.
    clock_gettime(CLOCK_MONOTONIC, &endTime);

    int total = 2;

    // Sum the prime count from each thread.
    for (int i = 0; i < numberOfThreads; i++)
    {
        total += threadDataArray[i].primeCount;
    }

    // Get execution time in milliseconds.
    double time = ((endTime.tv_sec - startTime.tv_sec) * 1000.0) + ((endTime.tv_nsec - startTime.tv_nsec) / 1000000.0);

    printf("Total primes found: %d\n", total);
    printf("Execution Time: %.6f milliseconds\n", time);

    return 0;
}

void* find_primes(void* arg)
{
    // Cast arg void* into ThreadData pointer.
    ThreadData* threadData = (ThreadData*)arg;

    for (int i = threadData->start; i <= threadData->end; i++)
    {
        if (is_prime(i))
        {
            threadData->primeCount++;
        }
    }

    return NULL;
}

bool is_prime(int number)
{
    if (number <= 1)
    {
        return false;
    }

    if (number <= 3)
    {
        return true;
    }

    if (number % 2 == 0 || number % 3 == 0)
    {
        return false;
    }

    for (int i = 5; i * i <= number; i += 6)
    {
        if (number % i == 0 || number % (i + 2) == 0)
        {
            return false;
        }
    }

    return true;
}