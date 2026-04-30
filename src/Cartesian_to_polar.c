/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Cartesian_to_polar.c
 *
 * Code generation for function 'Cartesian_to_polar'
 *
 */

/* Include files */
#include "Cartesian_to_polar.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "interp2.h"
#include "linspace.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
void Cartesian_to_polar(const emxArray_real_T *img, double n_r,
                        emxArray_real_T *img_polar)
{
  emxArray_real_T *R;
  emxArray_real_T *Theta;
  emxArray_real_T *X;
  emxArray_real_T *Y;
  emxArray_real_T *b_R;
  emxArray_real_T *c_R;
  emxArray_real_T *x;
  emxArray_real_T *y;
  double *R_data;
  double *Theta_data;
  double *X_data;
  double *Y_data;
  double *b_R_data;
  double *x_data;
  double *y_data;
  int b_i;
  int i;
  int j;
  int nx;
  int ny;
  /*  Author: alorente */
  emxInit_real_T(&x, 2);
  linspace(img->size[1], x);
  x_data = x->data;
  emxInit_real_T(&y, 2);
  linspace(img->size[0], y);
  y_data = y->data;
  nx = x->size[1];
  ny = y->size[1];
  emxInit_real_T(&X, 2);
  i = X->size[0] * X->size[1];
  X->size[0] = y->size[1];
  X->size[1] = x->size[1];
  emxEnsureCapacity_real_T(X, i);
  X_data = X->data;
  emxInit_real_T(&Y, 2);
  i = Y->size[0] * Y->size[1];
  Y->size[0] = y->size[1];
  Y->size[1] = x->size[1];
  emxEnsureCapacity_real_T(Y, i);
  Y_data = Y->data;
  if ((x->size[1] != 0) && (y->size[1] != 0)) {
    for (j = 0; j < nx; j++) {
      for (b_i = 0; b_i < ny; b_i++) {
        X_data[b_i + X->size[0] * j] = x_data[j];
        Y_data[b_i + Y->size[0] * j] = y_data[b_i];
      }
    }
  }
  linspace(n_r, x);
  x_data = x->data;
  nx = x->size[1];
  emxInit_real_T(&R, 2);
  i = R->size[0] * R->size[1];
  R->size[0] = 360;
  R->size[1] = x->size[1];
  emxEnsureCapacity_real_T(R, i);
  R_data = R->data;
  emxInit_real_T(&Theta, 2);
  i = Theta->size[0] * Theta->size[1];
  Theta->size[0] = 360;
  Theta->size[1] = x->size[1];
  emxEnsureCapacity_real_T(Theta, i);
  Theta_data = Theta->data;
  if (x->size[1] != 0) {
    for (j = 0; j < nx; j++) {
      for (b_i = 0; b_i < 360; b_i++) {
        i = b_i + 360 * j;
        R_data[i] = x_data[j];
        Theta_data[i] = 0.0087266462599716477 * (double)b_i;
      }
    }
  }
  emxInit_real_T(&b_R, 2);
  i = b_R->size[0] * b_R->size[1];
  b_R->size[0] = 360;
  b_R->size[1] = Theta->size[1];
  emxEnsureCapacity_real_T(b_R, i);
  b_R_data = b_R->data;
  nx = 360 * Theta->size[1];
  for (i = 0; i < nx; i++) {
    b_R_data[i] = Theta_data[i];
  }
  for (j = 0; j < nx; j++) {
    b_R_data[j] = cos(b_R_data[j]);
  }
  for (j = 0; j < nx; j++) {
    Theta_data[j] = sin(Theta_data[j]);
  }
  ny = X->size[1];
  i = x->size[0] * x->size[1];
  x->size[0] = 1;
  x->size[1] = X->size[1];
  emxEnsureCapacity_real_T(x, i);
  x_data = x->data;
  for (j = 0; j < ny; j++) {
    x_data[j] = X_data[X->size[0] * j];
  }
  emxFree_real_T(&X);
  ny = Y->size[0];
  i = y->size[0] * y->size[1];
  y->size[0] = 1;
  y->size[1] = Y->size[0];
  emxEnsureCapacity_real_T(y, i);
  y_data = y->data;
  for (j = 0; j < ny; j++) {
    y_data[j] = Y_data[j];
  }
  emxFree_real_T(&Y);
  if ((R->size[1] == b_R->size[1]) && (R->size[1] == Theta->size[1])) {
    emxInit_real_T(&c_R, 2);
    i = c_R->size[0] * c_R->size[1];
    c_R->size[0] = 360;
    c_R->size[1] = R->size[1];
    emxEnsureCapacity_real_T(c_R, i);
    x_data = c_R->data;
    for (i = 0; i < nx; i++) {
      x_data[i] = R_data[i] * b_R_data[i];
    }
    i = b_R->size[0] * b_R->size[1];
    b_R->size[0] = 360;
    b_R->size[1] = R->size[1];
    emxEnsureCapacity_real_T(b_R, i);
    b_R_data = b_R->data;
    for (i = 0; i < nx; i++) {
      b_R_data[i] = R_data[i] * Theta_data[i];
    }
    interp2_local(img, c_R, b_R, x, y, img_polar);
    x_data = img_polar->data;
    emxFree_real_T(&c_R);
  } else {
    binary_expand_op_1(img_polar, img, R, b_R, Theta, x, y);
    x_data = img_polar->data;
  }
  emxFree_real_T(&b_R);
  emxFree_real_T(&Theta);
  emxFree_real_T(&R);
  emxFree_real_T(&y);
  emxFree_real_T(&x);
  nx = 360 * img_polar->size[1] - 1;
  for (b_i = 0; b_i <= nx; b_i++) {
    if (rtIsNaN(x_data[b_i])) {
      x_data[b_i] = 0.0;
    }
  }
}

/* End of code generation (Cartesian_to_polar.c) */
