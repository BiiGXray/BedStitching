/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * PlanCacheManager.h
 *
 * Code generation for function 'PlanCacheManager'
 *
 */

#ifndef PLANCACHEMANAGER_H
#define PLANCACHEMANAGER_H

/* Include files */
#include "get_rotZ_internal_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
d_coder_internal_fft_fftw_PlanC *c_getSingletonDoubleBoundedArra(void);

f_coder_internal_fft_fftw_PlanC *c_getSingletonSingleBoundedArra(void);

void d_getSingletonDoubleBoundedArra(void);

void d_getSingletonSingleBoundedArra(void);

void deallocateCacheManager(void);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (PlanCacheManager.h) */
