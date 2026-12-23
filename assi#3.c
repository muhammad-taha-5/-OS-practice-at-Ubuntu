#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>


double angleRad;
int* startTerm;
int* endTerm;
double* partialSum;


double computeSingleTerm(double rad, int k){
    double termVal = rad;
    for (int step = 1; step <= k; step++){
        termVal = (-termVal * rad * rad) / ((2.0 * step) * (2.0 * step + 1.0));
    }
    return termVal;
}

// threads receives only int ....
void* evaluateSegment(void* arg) {
    int id = *(int*)arg;
    double localTotal = 0.0;

    for (int k = startTerm[id]; k <= endTerm[id]; k++) {
        localTotal += computeSingleTerm(angleRad, k);
    }

    partialSum[id] = localTotal;
    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Usage: %s <Angle_D > <Terms> <Threads_ :no ? enter  these requrirments >\n", argv[0]);
        return 1;
    }

    double angleDeg = atof(argv[1]);
    int totalTerms = atoi(argv[2]);
    int threadCount = atoi(argv[3]);

    if (totalTerms <= 0 || threadCount <= 0 || threadCount > totalTerms) {
        printf(" T > 0, N > 0, and N <= T  then ER. \n");
        return 1;
    }

    const double PI = 3.14159265358979323846;
    angleRad = angleDeg * (PI / 180.0);

    pthread_t* workers = (pthread_t*)malloc(threadCount * sizeof(pthread_t));
    int* threadIds = (int*)malloc(threadCount * sizeof(int));
    startTerm = (int*)malloc(threadCount * sizeof(int));
    endTerm = (int*)malloc(threadCount * sizeof(int));
    partialSum = (double*)malloc(threadCount * sizeof(double));

    int baseChunk = totalTerms / threadCount;
    int extraTerms = totalTerms % threadCount;
    int currentStart = 0;

    for (int i = 0; i < threadCount; i++) {
        int count = baseChunk + (i < extraTerms ? 1 : 0);

        threadIds[i] = i;
        startTerm[i] = currentStart;
        endTerm[i] = currentStart + count - 1;
        partialSum[i] = 0.0;
        currentStart += count;

        // Pass just the address of threadIds[i]
        pthread_create(&workers[i], NULL, evaluateSegment, &threadIds[i]);
    }

    double seriesSine = 0.0;
    for (int i = 0; i < threadCount; i++) {
        pthread_join(workers[i], NULL);
        seriesSine += partialSum[i];
    }

    double builtinSine = sin(angleRad);

    printf("Angle = %f\n", angleDeg);
    printf("Terms = %d\n", totalTerms);

    printf("Threads = %d\n", threadCount);
   printf("Computed sin(x) (Series)  : %.10f\n", seriesSine);

    printf("Built-in sin(x) (Library) : %.10f\n", builtinSine);
    printf("Difference                : %.10e\n", fabs(seriesSine - builtinSine));

    free(workers);
    free(threadIds);

    free(startTerm);
    free(endTerm);
    
    free(partialSum);
    
    return 0;
}