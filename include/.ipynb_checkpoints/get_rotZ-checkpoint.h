/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_rotZ.h
 *
 * Code generation for function 'get_rotZ'
 *
 */

#ifndef GET_ROTZ_H
#define GET_ROTZ_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void get_rotZ(const emxArray_real32_T *overlap_vol1,
                     const emxArray_real32_T *overlap_vol2,
                     emxArray_real_T *theta_rot);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (get_rotZ.h) */
