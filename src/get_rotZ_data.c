/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_rotZ_data.c
 *
 * Code generation for function 'get_rotZ_data'
 *
 */

/* Include files */
#include "get_rotZ_data.h"
#include "rt_nonfinite.h"
#include "fftw3.h"

/* Variable Definitions */
double freq;

bool freq_not_empty;

omp_nest_lock_t get_rotZ_nestLockGlobal;

const fftw_iodim r = {
    0, /* n */
    0, /* is */
    0  /* os */
};

const fftwf_iodim r1 = {
    0, /* n */
    0, /* is */
    0  /* os */
};

bool isInitialized_get_rotZ = false;

/* End of code generation (get_rotZ_data.c) */
