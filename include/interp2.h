/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * interp2.h
 *
 * Code generation for function 'interp2'
 *
 */

#ifndef INTERP2_H
#define INTERP2_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void binary_expand_op_1(emxArray_real_T *in1, const emxArray_real_T *in2,
                        const emxArray_real_T *in3, const emxArray_real_T *in4,
                        const emxArray_real_T *in5, const emxArray_real_T *in6,
                        const emxArray_real_T *in7);

void interp2_local(const emxArray_real_T *V, const emxArray_real_T *Xq,
                   const emxArray_real_T *Yq, const emxArray_real_T *X,
                   const emxArray_real_T *Y, emxArray_real_T *Vq);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (interp2.h) */
