/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_rotZ.c
 *
 * Code generation for function 'get_rotZ'
 *
 */

/* Include files */
#include "get_rotZ.h"
#include "Cartesian_to_polar.h"
#include "fft2.h"
#include "fftn.h"
#include "fftshift.h"
#include "get_rotZ_data.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_initialize.h"
#include "get_rotZ_types.h"
#include "ifft2.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Declarations */
static void binary_expand_op(emxArray_creal_T *in1, const emxArray_creal_T *in2,
                             const emxArray_real_T *in3,
                             const emxArray_real_T *in4);

static double rt_hypotd_snf(double u0, double u1);

static double rt_roundd_snf(double u);

/* Function Definitions */
static void binary_expand_op(emxArray_creal_T *in1, const emxArray_creal_T *in2,
                             const emxArray_real_T *in3,
                             const emxArray_real_T *in4)
{
  emxArray_creal_T *b_in1;
  const creal_T *in2_data;
  creal_T *b_in1_data;
  creal_T *in1_data;
  const double *in3_data;
  const double *in4_data;
  int aux_0_1;
  int aux_1_1;
  int aux_2_1;
  int aux_3_1;
  int i;
  int i1;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  int stride_2_1;
  int stride_3_1;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_creal_T(&b_in1, 2);
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = 360;
  if (in4->size[1] == 1) {
    i1 = in3->size[1];
  } else {
    i1 = in4->size[1];
  }
  if (i1 == 1) {
    if (in2->size[1] == 1) {
      loop_ub = in1->size[1];
    } else {
      loop_ub = in2->size[1];
    }
  } else {
    loop_ub = i1;
  }
  b_in1->size[1] = loop_ub;
  emxEnsureCapacity_creal_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_1 = (in1->size[1] != 1);
  stride_1_1 = (in2->size[1] != 1);
  stride_2_1 = (in3->size[1] != 1);
  stride_3_1 = (in4->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  aux_2_1 = 0;
  aux_3_1 = 0;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 360; i1++) {
      double b_in1_re_tmp;
      double in1_re;
      double in1_re_tmp;
      double in2_im;
      double in2_re;
      int in2_re_tmp;
      in2_re_tmp = i1 + 360 * aux_1_1;
      in2_re = in2_data[in2_re_tmp].re;
      in2_im = -in2_data[in2_re_tmp].im;
      in2_re_tmp = i1 + 360 * aux_0_1;
      in1_re_tmp = in1_data[in2_re_tmp].re;
      b_in1_re_tmp = in1_data[in2_re_tmp].im;
      in1_re = in1_re_tmp * in2_re - b_in1_re_tmp * in2_im;
      in2_re = in1_re_tmp * in2_im + b_in1_re_tmp * in2_re;
      in2_im = in3_data[i1 + 360 * aux_2_1] * in4_data[i1 + 360 * aux_3_1];
      if (in2_re == 0.0) {
        in2_re_tmp = i1 + 360 * i;
        b_in1_data[in2_re_tmp].re = in1_re / in2_im;
        b_in1_data[in2_re_tmp].im = 0.0;
      } else if (in1_re == 0.0) {
        in2_re_tmp = i1 + 360 * i;
        b_in1_data[in2_re_tmp].re = 0.0;
        b_in1_data[in2_re_tmp].im = in2_re / in2_im;
      } else {
        in2_re_tmp = i1 + 360 * i;
        b_in1_data[in2_re_tmp].re = in1_re / in2_im;
        b_in1_data[in2_re_tmp].im = in2_re / in2_im;
      }
    }
    aux_3_1 += stride_3_1;
    aux_2_1 += stride_2_1;
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  ifft2(b_in1, in1);
  emxFree_creal_T(&b_in1);
}

static double rt_hypotd_snf(double u0, double u1)
{
  double a;
  double b;
  double y;
  a = fabs(u0);
  b = fabs(u1);
  if (a < b) {
    a /= b;
    y = b * sqrt(a * a + 1.0);
  } else if (a > b) {
    b /= a;
    y = a * sqrt(b * b + 1.0);
  } else if (rtIsNaN(b)) {
    y = rtNaN;
  } else {
    y = a * 1.4142135623730951;
  }
  return y;
}

static double rt_roundd_snf(double u)
{
  double y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }
  return y;
}

void get_rotZ(const emxArray_real32_T *overlap_vol1,
              const emxArray_real32_T *overlap_vol2, emxArray_real_T *theta_rot)
{
  emxArray_boolean_T *b_x;
  emxArray_creal_T *fft_mag_vol1;
  emxArray_creal_T *fft_mag_vol2;
  emxArray_creal_T *fft_vol1;
  emxArray_creal_T *fft_vol2;
  emxArray_creal_T *x;
  emxArray_int32_T *i_tmp;
  emxArray_real_T *b_overlap1_padd;
  emxArray_real_T *mag_vol1_pol;
  emxArray_real_T *mag_vol2_pol;
  emxArray_real_T *overlap1_padd;
  emxArray_real_T *overlap2_padd;
  creal_T *fft_mag_vol1_data;
  creal_T *fft_vol2_data;
  creal_T *x_data;
  double fft_mag_vol1_im;
  double fft_mag_vol1_re;
  double *b_overlap1_padd_data;
  double *mag_vol2_pol_data;
  double *overlap1_padd_data;
  double *overlap2_padd_data;
  const float *overlap_vol1_data;
  const float *overlap_vol2_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int idx;
  int jj;
  int loop_ub;
  int loop_ub_tmp;
  unsigned int n_r;
  int nx;
  unsigned int y_idx_0_tmp;
  unsigned int y_idx_1_tmp;
  unsigned int y_idx_2_tmp;
  int *i_tmp_data;
  bool exitg1;
  bool *b_x_data;
  if (!isInitialized_get_rotZ) {
    get_rotZ_initialize();
  }
  overlap_vol2_data = overlap_vol2->data;
  overlap_vol1_data = overlap_vol1->data;
  /*  Author: alorente, gcastroleal */
  /*  Assumes image has a square slice */
  n_r = (unsigned int)overlap_vol1->size[0] << 1;
  /*      overlap_vol2_2D = overlap_vol2(:, :, size(overlap_vol2, 3)/2); */
  /*      overlap_vol1_2D = overlap_vol1(:, :, size(overlap_vol1, 3)/2); */
  /*  %     overlap_vol2_2D = overlap_vol2; */
  /*  %     overlap_vol1_2D = overlap_vol1; */
  /*  %     FFT 3D cartesian */
  /*   */
  /*      overlap1_padd = zeros([size(overlap_vol1_2D, 1)*resol,
   * size(overlap_vol1_2D, 2)*resol, size(overlap_vol1_2D, 3)]); */
  /*      overlap1_padd(1:size(overlap_vol1,1), 1:size(overlap_vol1, 2), :) =
   * overlap_vol1_2D; */
  /*       */
  /*      overlap2_padd = zeros([size(overlap_vol2_2D, 1)*resol,
   * size(overlap_vol2_2D, 2)*resol, size(overlap_vol2_2D, 3)]); */
  /*      overlap2_padd(1:size(overlap_vol2,1), 1:size(overlap_vol2, 2), :) =
   * overlap_vol2_2D; */
  /*  FFT 3D cartesian */
  y_idx_0_tmp = (unsigned int)overlap_vol2->size[0] << 1;
  y_idx_1_tmp = (unsigned int)overlap_vol2->size[1] << 1;
  y_idx_2_tmp = (unsigned int)overlap_vol2->size[2] << 1;
  emxInit_real_T(&overlap1_padd, 3);
  i = overlap1_padd->size[0] * overlap1_padd->size[1] * overlap1_padd->size[2];
  overlap1_padd->size[0] = (int)y_idx_0_tmp;
  overlap1_padd->size[1] = (int)y_idx_1_tmp;
  overlap1_padd->size[2] = (int)y_idx_2_tmp;
  emxEnsureCapacity_real_T(overlap1_padd, i);
  overlap1_padd_data = overlap1_padd->data;
  loop_ub_tmp = (int)y_idx_0_tmp * (int)y_idx_1_tmp * (int)y_idx_2_tmp;
  for (i = 0; i < loop_ub_tmp; i++) {
    overlap1_padd_data[i] = 0.0;
  }
  nx = overlap_vol1->size[0];
  jj = overlap_vol1->size[1];
  idx = overlap_vol1->size[2];
  for (i = 0; i < idx; i++) {
    loop_ub = overlap_vol1->size[1];
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_loop_ub = overlap_vol1->size[0];
      for (i2 = 0; i2 < b_loop_ub; i2++) {
        overlap1_padd_data[(i2 + overlap1_padd->size[0] * i1) +
                           overlap1_padd->size[0] * overlap1_padd->size[1] *
                               i] =
            overlap_vol1_data[(i2 + nx * i1) + nx * jj * i];
      }
    }
  }
  emxInit_real_T(&overlap2_padd, 3);
  i = overlap2_padd->size[0] * overlap2_padd->size[1] * overlap2_padd->size[2];
  overlap2_padd->size[0] = (int)y_idx_0_tmp;
  overlap2_padd->size[1] = (int)y_idx_1_tmp;
  overlap2_padd->size[2] = (int)y_idx_2_tmp;
  emxEnsureCapacity_real_T(overlap2_padd, i);
  overlap2_padd_data = overlap2_padd->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    overlap2_padd_data[i] = 0.0;
  }
  nx = overlap_vol2->size[0];
  jj = overlap_vol2->size[1];
  idx = overlap_vol2->size[2];
  for (i = 0; i < idx; i++) {
    loop_ub = overlap_vol2->size[1];
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_loop_ub = overlap_vol2->size[0];
      for (i2 = 0; i2 < b_loop_ub; i2++) {
        overlap2_padd_data[(i2 + overlap2_padd->size[0] * i1) +
                           overlap2_padd->size[0] * overlap2_padd->size[1] *
                               i] =
            overlap_vol2_data[(i2 + nx * i1) + nx * jj * i];
      }
    }
  }
  /*      n_z = size(overlap2_padd, 3); */
  emxInit_creal_T(&fft_vol2, 3);
  fftn(overlap2_padd, fft_vol2);
  emxInit_creal_T(&fft_vol1, 3);
  fftn(overlap1_padd, fft_vol1);
  /*      fft_vol2 = fft2(overlap2_padd); */
  /*      fft_vol1 = fft2(overlap1_padd); */
  /*  Edit to alorente code based on the following paper: */
  /*  "An FFT-Based Technique  for Translation, Rotation, and */
  /*  Scale-Invariant Image Registration" */
  /*  Get the magnitude images  */
  fftshift(fft_vol2);
  fft_vol2_data = fft_vol2->data;
  nx = fft_vol2->size[0] * fft_vol2->size[1] * fft_vol2->size[2];
  i = overlap1_padd->size[0] * overlap1_padd->size[1] * overlap1_padd->size[2];
  overlap1_padd->size[0] = fft_vol2->size[0];
  overlap1_padd->size[1] = fft_vol2->size[1];
  overlap1_padd->size[2] = fft_vol2->size[2];
  emxEnsureCapacity_real_T(overlap1_padd, i);
  overlap1_padd_data = overlap1_padd->data;
  for (jj = 0; jj < nx; jj++) {
    overlap1_padd_data[jj] =
        rt_hypotd_snf(fft_vol2_data[jj].re, fft_vol2_data[jj].im);
  }
  emxFree_creal_T(&fft_vol2);
  fftshift(fft_vol1);
  fft_vol2_data = fft_vol1->data;
  nx = fft_vol1->size[0] * fft_vol1->size[1] * fft_vol1->size[2];
  i = overlap2_padd->size[0] * overlap2_padd->size[1] * overlap2_padd->size[2];
  overlap2_padd->size[0] = fft_vol1->size[0];
  overlap2_padd->size[1] = fft_vol1->size[1];
  overlap2_padd->size[2] = fft_vol1->size[2];
  emxEnsureCapacity_real_T(overlap2_padd, i);
  overlap2_padd_data = overlap2_padd->data;
  for (jj = 0; jj < nx; jj++) {
    overlap2_padd_data[jj] =
        rt_hypotd_snf(fft_vol2_data[jj].re, fft_vol2_data[jj].im);
  }
  emxFree_creal_T(&fft_vol1);
  i = (int)rt_roundd_snf((double)overlap1_padd->size[2] / 2.0);
  emxInit_real_T(&b_overlap1_padd, 2);
  i1 = b_overlap1_padd->size[0] * b_overlap1_padd->size[1];
  b_overlap1_padd->size[0] = overlap1_padd->size[0];
  b_overlap1_padd->size[1] = overlap1_padd->size[1];
  emxEnsureCapacity_real_T(b_overlap1_padd, i1);
  b_overlap1_padd_data = b_overlap1_padd->data;
  idx = overlap1_padd->size[1];
  for (i1 = 0; i1 < idx; i1++) {
    loop_ub = overlap1_padd->size[0];
    for (i2 = 0; i2 < loop_ub; i2++) {
      b_overlap1_padd_data[i2 + b_overlap1_padd->size[0] * i1] =
          overlap1_padd_data[(i2 + overlap1_padd->size[0] * i1) +
                             overlap1_padd->size[0] * overlap1_padd->size[1] *
                                 (i - 1)];
    }
  }
  emxFree_real_T(&overlap1_padd);
  emxInit_real_T(&mag_vol2_pol, 2);
  Cartesian_to_polar(b_overlap1_padd, n_r, mag_vol2_pol);
  mag_vol2_pol_data = mag_vol2_pol->data;
  i = (int)rt_roundd_snf((double)overlap2_padd->size[2] / 2.0);
  i1 = b_overlap1_padd->size[0] * b_overlap1_padd->size[1];
  b_overlap1_padd->size[0] = overlap2_padd->size[0];
  b_overlap1_padd->size[1] = overlap2_padd->size[1];
  emxEnsureCapacity_real_T(b_overlap1_padd, i1);
  b_overlap1_padd_data = b_overlap1_padd->data;
  idx = overlap2_padd->size[1];
  for (i1 = 0; i1 < idx; i1++) {
    loop_ub = overlap2_padd->size[0];
    for (i2 = 0; i2 < loop_ub; i2++) {
      b_overlap1_padd_data[i2 + b_overlap1_padd->size[0] * i1] =
          overlap2_padd_data[(i2 + overlap2_padd->size[0] * i1) +
                             overlap2_padd->size[0] * overlap2_padd->size[1] *
                                 (i - 1)];
    }
  }
  emxFree_real_T(&overlap2_padd);
  emxInit_real_T(&mag_vol1_pol, 2);
  Cartesian_to_polar(b_overlap1_padd, n_r, mag_vol1_pol);
  overlap1_padd_data = mag_vol1_pol->data;
  emxFree_real_T(&b_overlap1_padd);
  /*      mag_vol2_pol = zeros([nangle, n_r, size(mag_vol2, 3)]); */
  /*      mag_vol1_pol = zeros([nangle, n_r, size(mag_vol1, 3)]); */
  /*      for k=1:size(mag_vol1, 3) */
  /*       */
  /*          mag_vol2_pol(:,:,k) = Cartesian_to_polar(mag_vol2(:,:,k),
   * max_angle, nangle, n_r); */
  /*          mag_vol1_pol(:,:,k) = Cartesian_to_polar(mag_vol1(:,:,k),
   * max_angle, nangle, n_r); */
  /*             */
  /*      end */
  /*  Compute phase correlation on the magnitude images and get the angle */
  /*  shift. The log of the magnitude images ensure a better contrast for */
  /*  lowere values. */
  /*  Right now it only searches for the angle on the middle slice from the */
  /*  magnnitude image, ideally, all images should be filtered allowing to */
  /*  use the whole magnitude image. */
  /*  Edit to alorente code: further robustness to intensity differences */
  /*  between the image is achived using the normalized phase correlation */
  /*  due to f_x_pol_rot_2D can be zero --> */
  /*  abs(F1.*conj(F1)) != abs(F1).*abs(conj(F1)) */
  nx = 360 * mag_vol2_pol->size[1];
  for (jj = 0; jj < nx; jj++) {
    mag_vol2_pol_data[jj] = log(mag_vol2_pol_data[jj]);
  }
  emxInit_creal_T(&fft_mag_vol2, 2);
  fft2(mag_vol2_pol, fft_mag_vol2);
  fft_vol2_data = fft_mag_vol2->data;
  nx = 360 * mag_vol1_pol->size[1];
  for (jj = 0; jj < nx; jj++) {
    overlap1_padd_data[jj] = log(overlap1_padd_data[jj]);
  }
  emxInit_creal_T(&fft_mag_vol1, 2);
  fft2(mag_vol1_pol, fft_mag_vol1);
  fft_mag_vol1_data = fft_mag_vol1->data;
  /*      fft_mag_vol2 = fft2(log(mag_vol2_pol)); */
  /*      fft_mag_vol1 = fft2(log(mag_vol1_pol)); */
  /*       */
  nx = 360 * fft_mag_vol2->size[1];
  i = mag_vol2_pol->size[0] * mag_vol2_pol->size[1];
  mag_vol2_pol->size[0] = 360;
  mag_vol2_pol->size[1] = fft_mag_vol2->size[1];
  emxEnsureCapacity_real_T(mag_vol2_pol, i);
  mag_vol2_pol_data = mag_vol2_pol->data;
  for (jj = 0; jj < nx; jj++) {
    mag_vol2_pol_data[jj] =
        rt_hypotd_snf(fft_vol2_data[jj].re, fft_vol2_data[jj].im);
  }
  emxInit_creal_T(&x, 2);
  i = x->size[0] * x->size[1];
  x->size[0] = 360;
  x->size[1] = fft_mag_vol1->size[1];
  emxEnsureCapacity_creal_T(x, i);
  x_data = x->data;
  loop_ub_tmp = 360 * fft_mag_vol1->size[1];
  for (i = 0; i < loop_ub_tmp; i++) {
    x_data[i].re = fft_mag_vol1_data[i].re;
    x_data[i].im = -fft_mag_vol1_data[i].im;
  }
  i = mag_vol1_pol->size[0] * mag_vol1_pol->size[1];
  mag_vol1_pol->size[0] = 360;
  mag_vol1_pol->size[1] = x->size[1];
  emxEnsureCapacity_real_T(mag_vol1_pol, i);
  overlap1_padd_data = mag_vol1_pol->data;
  for (jj = 0; jj < loop_ub_tmp; jj++) {
    overlap1_padd_data[jj] = rt_hypotd_snf(x_data[jj].re, x_data[jj].im);
  }
  /*      result3 = real(ifft2(cross_corr2)); */
  /*      result3(isnan(result3))=0; */
  /*      result2 = sum(result3, 3); */
  if ((fft_mag_vol2->size[1] == fft_mag_vol1->size[1]) &&
      (mag_vol2_pol->size[1] == mag_vol1_pol->size[1])) {
    i = x->size[0] * x->size[1];
    x->size[0] = 360;
    x->size[1] = fft_mag_vol2->size[1];
    emxEnsureCapacity_creal_T(x, i);
    x_data = x->data;
    for (i = 0; i < nx; i++) {
      double b_fft_mag_vol2_re_tmp;
      double fft_mag_vol2_re;
      double fft_mag_vol2_re_tmp;
      fft_mag_vol1_re = fft_mag_vol1_data[i].re;
      fft_mag_vol1_im = -fft_mag_vol1_data[i].im;
      fft_mag_vol2_re_tmp = fft_vol2_data[i].re;
      b_fft_mag_vol2_re_tmp = fft_vol2_data[i].im;
      fft_mag_vol2_re = fft_mag_vol2_re_tmp * fft_mag_vol1_re -
                        b_fft_mag_vol2_re_tmp * fft_mag_vol1_im;
      fft_mag_vol1_re = fft_mag_vol2_re_tmp * fft_mag_vol1_im +
                        b_fft_mag_vol2_re_tmp * fft_mag_vol1_re;
      fft_mag_vol1_im = mag_vol2_pol_data[i] * overlap1_padd_data[i];
      if (fft_mag_vol1_re == 0.0) {
        x_data[i].re = fft_mag_vol2_re / fft_mag_vol1_im;
        x_data[i].im = 0.0;
      } else if (fft_mag_vol2_re == 0.0) {
        x_data[i].re = 0.0;
        x_data[i].im = fft_mag_vol1_re / fft_mag_vol1_im;
      } else {
        x_data[i].re = fft_mag_vol2_re / fft_mag_vol1_im;
        x_data[i].im = fft_mag_vol1_re / fft_mag_vol1_im;
      }
    }
    ifft2(x, fft_mag_vol2);
    fft_vol2_data = fft_mag_vol2->data;
  } else {
    binary_expand_op(fft_mag_vol2, fft_mag_vol1, mag_vol2_pol, mag_vol1_pol);
    fft_vol2_data = fft_mag_vol2->data;
  }
  emxFree_creal_T(&x);
  emxFree_creal_T(&fft_mag_vol1);
  emxFree_real_T(&mag_vol1_pol);
  i = mag_vol2_pol->size[0] * mag_vol2_pol->size[1];
  mag_vol2_pol->size[0] = 360;
  mag_vol2_pol->size[1] = fft_mag_vol2->size[1];
  emxEnsureCapacity_real_T(mag_vol2_pol, i);
  mag_vol2_pol_data = mag_vol2_pol->data;
  loop_ub_tmp = 360 * fft_mag_vol2->size[1];
  for (i = 0; i < loop_ub_tmp; i++) {
    mag_vol2_pol_data[i] = fft_vol2_data[i].re;
  }
  emxFree_creal_T(&fft_mag_vol2);
  nx = 360 * mag_vol2_pol->size[1] - 1;
  for (jj = 0; jj <= nx; jj++) {
    if (rtIsNaN(mag_vol2_pol_data[jj])) {
      mag_vol2_pol_data[jj] = 0.0;
    }
  }
  if (360 * mag_vol2_pol->size[1] <= 2) {
    if (360 * mag_vol2_pol->size[1] == 1) {
      fft_mag_vol1_re = mag_vol2_pol_data[0];
    } else {
      fft_mag_vol1_re = mag_vol2_pol_data[nx];
      if ((!(mag_vol2_pol_data[0] < fft_mag_vol1_re)) &&
          ((!rtIsNaN(mag_vol2_pol_data[0])) || rtIsNaN(fft_mag_vol1_re))) {
        fft_mag_vol1_re = mag_vol2_pol_data[0];
      }
    }
  } else {
    if (!rtIsNaN(mag_vol2_pol_data[0])) {
      idx = 1;
    } else {
      idx = 0;
      jj = 2;
      exitg1 = false;
      while ((!exitg1) && (jj <= loop_ub_tmp)) {
        if (!rtIsNaN(mag_vol2_pol_data[jj - 1])) {
          idx = jj;
          exitg1 = true;
        } else {
          jj++;
        }
      }
    }
    if (idx == 0) {
      fft_mag_vol1_re = mag_vol2_pol_data[0];
    } else {
      fft_mag_vol1_re = mag_vol2_pol_data[idx - 1];
      i = idx + 1;
      for (jj = i; jj <= loop_ub_tmp; jj++) {
        fft_mag_vol1_im = mag_vol2_pol_data[jj - 1];
        if (fft_mag_vol1_re < fft_mag_vol1_im) {
          fft_mag_vol1_re = fft_mag_vol1_im;
        }
      }
    }
  }
  emxInit_boolean_T(&b_x);
  i = b_x->size[0] * b_x->size[1];
  b_x->size[0] = 360;
  b_x->size[1] = mag_vol2_pol->size[1];
  emxEnsureCapacity_boolean_T(b_x, i);
  b_x_data = b_x->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    b_x_data[i] = (mag_vol2_pol_data[i] == fft_mag_vol1_re);
  }
  emxFree_real_T(&mag_vol2_pol);
  emxInit_int32_T(&i_tmp, 1);
  i_tmp_data = i_tmp->data;
  if (loop_ub_tmp == 0) {
    i_tmp->size[0] = 0;
  } else {
    idx = 0;
    i = i_tmp->size[0];
    i_tmp->size[0] = loop_ub_tmp;
    emxEnsureCapacity_int32_T(i_tmp, i);
    i_tmp_data = i_tmp->data;
    nx = 1;
    jj = 1;
    exitg1 = false;
    while ((!exitg1) && (jj <= b_x->size[1])) {
      bool guard1;
      guard1 = false;
      if (b_x_data[(nx + 360 * (jj - 1)) - 1]) {
        idx++;
        i_tmp_data[idx - 1] = nx;
        if (idx >= loop_ub_tmp) {
          exitg1 = true;
        } else {
          guard1 = true;
        }
      } else {
        guard1 = true;
      }
      if (guard1) {
        nx++;
        if (nx > 360) {
          nx = 1;
          jj++;
        }
      }
    }
    if (loop_ub_tmp == 1) {
      if (idx == 0) {
        i_tmp->size[0] = 0;
      }
    } else {
      i = i_tmp->size[0];
      if (idx < 1) {
        i_tmp->size[0] = 0;
      } else {
        i_tmp->size[0] = idx;
      }
      emxEnsureCapacity_int32_T(i_tmp, i);
      i_tmp_data = i_tmp->data;
    }
  }
  emxFree_boolean_T(&b_x);
  i = theta_rot->size[0] * theta_rot->size[1];
  theta_rot->size[0] = 1;
  theta_rot->size[1] = i_tmp->size[0];
  emxEnsureCapacity_real_T(theta_rot, i);
  overlap1_padd_data = theta_rot->data;
  idx = i_tmp->size[0];
  for (i = 0; i < idx; i++) {
    overlap1_padd_data[i] =
        180.0 - 57.295779513082323 *
                    (0.0087266462599716477 * (double)(i_tmp_data[i] - 1));
  }
  emxFree_int32_T(&i_tmp);
  /* memo = memory().MemUsedMATLAB / 1048576; */
}

/* End of code generation (get_rotZ.c) */
