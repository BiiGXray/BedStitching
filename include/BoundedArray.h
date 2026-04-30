/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * BoundedArray.h
 *
 * Code generation for function 'BoundedArray'
 *
 */

#ifndef BOUNDEDARRAY_H
#define BOUNDEDARRAY_H

/* Include files */
#include "rtwtypes.h"
#include "fftw3.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
bool BoundedArray_isequal(const int x_fSize[2], const fftw_iodim x_fData[4],
                          const int y_fSize[2], const fftw_iodim y_fData[4]);

bool b_BoundedArray_isequal(const int x_fSize[2], const fftwf_iodim x_fData[4],
                            const int y_fSize[2], const fftwf_iodim y_fData[4]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (BoundedArray.h) */
