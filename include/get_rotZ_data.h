/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_rotZ_data.h
 *
 * Code generation for function 'get_rotZ_data'
 *
 */

#ifndef GET_ROTZ_DATA_H
#define GET_ROTZ_DATA_H

/* Include files */
#include "rtwtypes.h"
#include "fftw3.h"
#include "omp.h"
#include <stddef.h>
#include <stdlib.h>

/* Variable Declarations */
extern double freq;
extern bool freq_not_empty;
extern omp_nest_lock_t get_rotZ_nestLockGlobal;
extern const fftw_iodim r;
extern const fftwf_iodim r1;
extern bool isInitialized_get_rotZ;

#endif
/* End of code generation (get_rotZ_data.h) */
