/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Cartesian_to_polar.h
 *
 * Code generation for function 'Cartesian_to_polar'
 *
 */

#ifndef CARTESIAN_TO_POLAR_H
#define CARTESIAN_TO_POLAR_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void Cartesian_to_polar(const emxArray_real_T *img, double n_r,
                        emxArray_real_T *img_polar);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (Cartesian_to_polar.h) */
