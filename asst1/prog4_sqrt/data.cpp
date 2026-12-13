#include <algorithm>

// Generate random data
void initRandom(float *values, int N) {
    for (int i=0; i<N; i++)
    {
        // random input values
        values[i] = .001f + 2.998f * static_cast<float>(rand()) / RAND_MAX;
    }
}

// Generate data that gives high relative speedup
void initGood(float *values, int N) {
    for (int i=0; i<N; i++)
    {
        // Todo: Choose values
        values[i] = 0.06f + 0.03f * static_cast<float>(rand()) / RAND_MAX;
    }
}

// Generate data that gives low relative speedup
void initBad(float *values, int N) {
    for (int i=0; i<N; i++)
    {
        // Todo: Choose values
        if(i%8 == 1)
        {
            values[i] = 2.990f + 0.003f * static_cast<float>(rand()) / RAND_MAX; 
        }
        else{
            values[i] = 1.0f;
        }
    }
}

