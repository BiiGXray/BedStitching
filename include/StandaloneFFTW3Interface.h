/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * StandaloneFFTW3Interface.h
 *
 * Code generation for function 'StandaloneFFTW3Interface'
 *
 */

#ifndef STANDALONEFFTW3INTERFACE_H
#define STANDALONEFFTW3INTERFACE_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include "fftw3.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
fftw_plan c_StandaloneFFTW3Interface_getC(const fftw_iodim iodims[3],
                                          int b_sign, unsigned int flags,
                                          const emxArray_real_T *x,
                                          const emxArray_creal_T *y);

fftw_plan d_StandaloneFFTW3Interface_getC(const fftw_iodim iodims[2],
                                          int b_sign, unsigned int flags,
                                          const emxArray_real_T *x,
                                          const emxArray_creal_T *y);

fftw_plan e_StandaloneFFTW3Interface_getC(const fftw_iodim iodims[2],
                                          int b_sign, unsigned int flags,
                                          const emxArray_creal_T *x,
                                          const emxArray_creal_T *y);

fftwf_plan f_StandaloneFFTW3Interface_getC(const fftwf_iodim iodims[3],
                                           int b_sign, unsigned int flags,
                                           const emxArray_real32_T *x,
                                           const emxArray_creal32_T *y);

fftwf_plan g_StandaloneFFTW3Interface_getC(const fftwf_iodim iodims[3],
                                           int b_sign, unsigned int flags,
                                           const emxArray_creal32_T *x,
                                           const emxArray_creal32_T *y);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (StandaloneFFTW3Interface.h) */
