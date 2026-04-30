/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * fftn.h
 *
 * Code generation for function 'fftn'
 *
 */

#ifndef FFTN_H
#define FFTN_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_fftn(const emxArray_real32_T *x, emxArray_creal32_T *y);

void fftn(const emxArray_real_T *x, emxArray_creal_T *y);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (fftn.h) */
