/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ifft2.c
 *
 * Code generation for function 'ifft2'
 *
 */

/* Include files */
#include "ifft2.h"
#include "StandaloneFFTW3Interface.h"
#include "get_rotZ_data.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"
#include "fftw3.h"

/* Function Definitions */
void ifft2(const emxArray_creal_T *x, emxArray_creal_T *y)
{
  cell_wrap_0 b_index[2];
  emxArray_creal_T *b_r1;
  emxArray_creal_T *xPadded;
  emxArray_int32_T *b_r;
  emxArray_int32_T *r2;
  const creal_T *x_data;
  creal_T *y_data;
  int lens[2];
  int ySize[2];
  int dimsIndex;
  int i;
  int k;
  bool guard1;
  x_data = x->data;
  lens[0] = 360;
  lens[1] = x->size[1];
  emxInitMatrix_cell_wrap_01(b_index);
  emxInit_creal_T(&xPadded, 2);
  emxInit_int32_T(&b_r, 1);
  emxInit_creal_T(&b_r1, 2);
  emxInit_int32_T(&r2, 1);
  guard1 = false;
  if (x->size[1] == 0) {
    guard1 = true;
  } else {
    bool b_x;
    bool exitg1;
    b_x = false;
    k = 0;
    exitg1 = false;
    while ((!exitg1) && (k < 2)) {
      if (lens[k] == 0) {
        b_x = true;
        exitg1 = true;
      } else {
        k++;
      }
    }
    if (b_x) {
      guard1 = true;
    } else {
      int b_sign;
      fftw_iodim iodims[2];
      double b_y;
      int accInStride;
      int accOutStride;
      ySize[0] = 360;
      ySize[1] = x->size[1];
      b_sign = FFTW_BACKWARD;
      iodims[0].n = 0;
      iodims[0].is = 0;
      iodims[0].os = 0;
      iodims[1].n = 0;
      iodims[1].is = 0;
      iodims[1].os = 0;
      dimsIndex = 0;
      accInStride = 1;
      accOutStride = 1;
      for (i = 0; i < 2; i++) {
        b_x = false;
        k = 0;
        exitg1 = false;
        while ((!exitg1) && (k < 2)) {
          if (i == k) {
            b_x = true;
            exitg1 = true;
          } else {
            k++;
          }
        }
        if (b_x) {
          iodims[dimsIndex].n = ySize[i];
          iodims[dimsIndex].is = accInStride;
          iodims[dimsIndex].os = accOutStride;
          dimsIndex++;
        } else {
          /* A check that is always false is detected at compile-time.
           * Eliminating code that follows. */
        }
        accInStride *= x->size[i];
        accOutStride *= ySize[i];
      }
      fftw_plan plan;
      dimsIndex = y->size[0] * y->size[1];
      y->size[0] = 360;
      y->size[1] = x->size[1];
      emxEnsureCapacity_creal_T(y, dimsIndex);
      y_data = y->data;
      plan = e_StandaloneFFTW3Interface_getC(iodims, b_sign,
                                             (unsigned int)FFTW_PRESERVE_INPUT |
                                                 (unsigned int)FFTW_ESTIMATE,
                                             x, y);
      fftw_execute_dft(plan, (fftw_complex *)&x_data[0],
                       (fftw_complex *)&y_data[0]);
      b_y = 360.0 * (double)x->size[1];
      k = 360 * y->size[1];
      dimsIndex = y->size[0] * y->size[1];
      y->size[0] = 360;
      emxEnsureCapacity_creal_T(y, dimsIndex);
      y_data = y->data;
      for (dimsIndex = 0; dimsIndex < k; dimsIndex++) {
        double ai;
        double im;
        double re;
        im = y_data[dimsIndex].re;
        ai = y_data[dimsIndex].im;
        if (ai == 0.0) {
          re = im / b_y;
          im = 0.0;
        } else if (im == 0.0) {
          re = 0.0;
          im = ai / b_y;
        } else {
          re = im / b_y;
          im = ai / b_y;
        }
        y_data[dimsIndex].re = re;
        y_data[dimsIndex].im = im;
      }
    }
  }
  if (guard1) {
    dimsIndex = y->size[0] * y->size[1];
    y->size[0] = 360;
    y->size[1] = x->size[1];
    emxEnsureCapacity_creal_T(y, dimsIndex);
    y_data = y->data;
    k = 360 * x->size[1];
    for (dimsIndex = 0; dimsIndex < k; dimsIndex++) {
      y_data[dimsIndex].re = 0.0;
      y_data[dimsIndex].im = 0.0;
    }
  }
  emxFree_int32_T(&r2);
  emxFree_creal_T(&b_r1);
  emxFree_int32_T(&b_r);
  emxFree_creal_T(&xPadded);
  emxFreeMatrix_cell_wrap_01(b_index);
}

/* End of code generation (ifft2.c) */
