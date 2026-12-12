#include <cstdio>
#include <algorithm>
#include <cmath>
#include "CMU418intrin.h"
#include "logger.h"
using namespace std;


void absSerial(float* values, float* output, int N) {
    for (int i=0; i<N; i++) {
	float x = values[i];
	if (x < 0) {
	    output[i] = -x;
	} else {
	    output[i] = x;
	}
    }
}

// implementation of absolute value using 15418 instrinsics
void absVector(float* values, float* output, int N) {
    __cmu418_vec_float x;
    __cmu418_vec_float result;
    __cmu418_vec_float zero = _cmu418_vset_float(0.f);
    __cmu418_mask maskAll, maskIsNegative, maskIsNotNegative;

    //  Note: Take a careful look at this loop indexing.  This example
    //  code is not guaranteed to work when (N % VECTOR_WIDTH) != 0.
    //  Why is that the case?
    for (int i=0; i<N; i+=VECTOR_WIDTH) {

	// All ones
	maskAll = _cmu418_init_ones();

	// All zeros
	maskIsNegative = _cmu418_init_ones(0);

	// Load vector of values from contiguous memory addresses
	_cmu418_vload_float(x, values+i, maskAll);               // x = values[i];

	// Set mask according to predicate
	_cmu418_vlt_float(maskIsNegative, x, zero, maskAll);     // if (x < 0) {

	// Execute instruction using mask ("if" clause)
	_cmu418_vsub_float(result, zero, x, maskIsNegative);      //   output[i] = -x;

	// Inverse maskIsNegative to generate "else" mask
	maskIsNotNegative = _cmu418_mask_not(maskIsNegative);     // } else {

	// Execute instruction ("else" clause)
	_cmu418_vload_float(result, values+i, maskIsNotNegative); //   output[i] = x; }

	// Write results back to memory
	_cmu418_vstore_float(output+i, result, maskAll);
    }
}

// Accepts an array of values and an array of exponents
// For each element, compute values[i]^exponents[i] and clamp value to
// 4.18.  Store result in outputs.
// Uses iterative squaring, so that total iterations is proportional
// to the log_2 of the exponent
void clampedExpSerial(float* values, int* exponents, float* output, int N) {
    for (int i=0; i<N; i++) {
	float x = values[i];
	float result = 1.f;
	int y = exponents[i];
	float xpower = x;
	while (y > 0) {
	    if (y & 0x1) {
			result *= xpower;
		}
	    xpower = xpower * xpower;
	    y >>= 1;
	}
	if (result > 4.18f) {
	    result = 4.18f;
	}
	output[i] = result;
    }
}

__cmu418_mask Vec_bitand_1(__cmu418_vec_int &Veca,__cmu418_mask &active){
	__cmu418_vec_int lowbit ;
	__cmu418_vec_int one = _cmu418_vset_int(1);
	__cmu418_mask odd = _cmu418_init_ones(0) ;// 这里如果不初始化，那么会导致没有使用的保留随机的值，影响最后的结果
	_cmu418_vbitand_int(lowbit, Veca, one ,active);
	_cmu418_veq_int(odd, lowbit , one ,active);
	return odd;
}

void clampedExpVector(float* values, int* exponents, float* output, int N) {
    // Implement your vectorized version of clampedExpSerial here
    //  ...
	__cmu418_mask maskGt4,maskAll,maskCanMult,active;
	__cmu418_vec_float xpower,result;
	__cmu418_vec_int y;
	__cmu418_vec_int zero = _cmu418_vset_int(0);
	__cmu418_vec_int one = _cmu418_vset_int(1);
	__cmu418_vec_float thd = _cmu418_vset_float(4.18);

	
	

	for(int i = 0 ; i < N ; i+=VECTOR_WIDTH ){
		int tail = std::min(VECTOR_WIDTH,N-i);
		maskAll = _cmu418_init_ones(tail);

		result = _cmu418_vset_float(1);
		_cmu418_vload_float(xpower, values + i  , maskAll);
		_cmu418_vload_int(y, exponents + i , maskAll );
		
		active = maskAll;
		while(_cmu418_cntbits(active)){// while(y>0){ 
			maskCanMult = Vec_bitand_1(y, active); // if(y&1)
			_cmu418_vmult_float(result, result , xpower , maskCanMult ); //result *= xpower
			
			_cmu418_vmult_float(xpower, xpower, xpower,active); // xpower *= xpower
			_cmu418_vshiftright_int(y, y , one , active); // y>>=1;
			_cmu418_vgt_int(active, y ,zero , active );
		}//}
		_cmu418_vgt_float(maskGt4, result ,thd, maskAll);
		_cmu418_vset_float(result,4.18f,maskGt4);
		_cmu418_vstore_float(output + i, result , maskAll );
	}
	
}


float arraySumSerial(float* values, int N) {
    float sum = 0;
    for (int i=0; i<N; i++) {
	sum += values[i];
    }

    return sum;
}

// Assume N % VECTOR_WIDTH == 0
// Assume VECTOR_WIDTH is a power of 2
float arraySumVector(float* values, int N) {
    // Implement your vectorized version here
    //  ...
	__cmu418_vec_float v,sum = _cmu418_vset_float(0);
	__cmu418_mask maskAll;
	

	for(int i=0; i < N ; i += VECTOR_WIDTH){
		int tail = std::min(VECTOR_WIDTH,N-i);
		maskAll = _cmu418_init_ones(tail);
		_cmu418_vload_float(v, values + i , maskAll );
		_cmu418_vadd_float(sum, sum , v , maskAll );
	}

	int w = VECTOR_WIDTH;
	__cmu418_vec_float tmp;
	while(w > 1){
		_cmu418_hadd_float(tmp, sum );
		_cmu418_interleave_float(sum, tmp); 
		w>>=1;
	}

	return sum.value[0];
}
