/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * div.h
 *
 * Code generation for function 'div'
 *
 */

#ifndef DIV_H
#define DIV_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void binary_expand_op(emxArray_creal_T *in1, const emxArray_creal_T *in2,
                      const emxArray_real_T *in3, const emxArray_real_T *in4);

void binary_expand_op_2(emxArray_creal_T *in1, const emxArray_creal_T *in2,
                        const emxArray_real_T *in3, const emxArray_real_T *in4);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (div.h) */
