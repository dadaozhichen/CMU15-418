#include <smmintrin.h> // For _mm_stream_load_si128
#include <emmintrin.h> // For _mm_mul_ps
#include <assert.h>
#include <stdint.h>

extern void saxpySerial(int N,
			float scale,
			float X[],
			float Y[],
			float result[]);


void saxpyStreaming(int N,
                    float scale,
                    float X[],
                    float Y[],
                    float result[])
{
    // Replace this code with ones that make use of the streaming instructions
    __m128 s = _mm_set1_ps(scale);
    int i = 0;
    for( ; i+4 <= N ; i+=4 )
    {
        __m128 x = _mm_load_ps(X + i);
        __m128 y = _mm_load_ps(Y + i);
        __m128 res = _mm_add_ps(y, _mm_mul_ps(s, x) );
        _mm_stream_ps(result+i, res );
    }
    for( ; i < N; i++){
        result[i] = scale * X[i] + Y[i];
    }

}

