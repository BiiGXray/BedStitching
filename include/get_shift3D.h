/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_shift3D.h
 *
 * Code generation for function 'get_shift3D'
 *
 */

#ifndef GET_SHIFT3D_H
#define GET_SHIFT3D_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void get_shift3D(const emxArray_real32_T *vol,
                        const emxArray_real32_T *template,
                        double shiftcoord[3]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (get_shift3D.h) */
