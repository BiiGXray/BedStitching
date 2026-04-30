/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * div.c
 *
 * Code generation for function 'div'
 *
 */

/* Include files */
#include "div.h"
#include "get_rotZ_data.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void binary_expand_op(emxArray_creal_T *in1, const emxArray_creal_T *in2,
                      const emxArray_real_T *in3, const emxArray_real_T *in4)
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
  int in2_re_tmp;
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
  i = in1->size[0] * in1->size[1];
  in1->size[0] = 360;
  in1->size[1] = b_in1->size[1];
  emxEnsureCapacity_creal_T(in1, i);
  in1_data = in1->data;
  loop_ub = b_in1->size[1];
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 360; i1++) {
      in2_re_tmp = i1 + 360 * i;
      in1_data[in2_re_tmp] = b_in1_data[in2_re_tmp];
    }
  }
  emxFree_creal_T(&b_in1);
}

void binary_expand_op_2(emxArray_creal_T *in1, const emxArray_creal_T *in2,
                        const emxArray_real_T *in3, const emxArray_real_T *in4)
{
  emxArray_creal_T *b_in1;
  const creal_T *in2_data;
  creal_T *b_in1_data;
  creal_T *in1_data;
  const double *in3_data;
  const double *in4_data;
  int aux_0_2;
  int aux_1_2;
  int aux_2_2;
  int aux_3_2;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_0_2;
  int stride_1_0;
  int stride_1_1;
  int stride_1_2;
  int stride_2_0;
  int stride_2_1;
  int stride_2_2;
  int stride_3_0;
  int stride_3_1;
  int stride_3_2;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_creal_T(&b_in1, 3);
  if (in4->size[0] == 1) {
    i = in3->size[0];
  } else {
    i = in4->size[0];
  }
  if (i == 1) {
    if (in2->size[0] == 1) {
      loop_ub = in1->size[0];
    } else {
      loop_ub = in2->size[0];
    }
  } else {
    loop_ub = i;
  }
  i = b_in1->size[0] * b_in1->size[1] * b_in1->size[2];
  b_in1->size[0] = loop_ub;
  if (in4->size[1] == 1) {
    i1 = in3->size[1];
  } else {
    i1 = in4->size[1];
  }
  if (i1 == 1) {
    if (in2->size[1] == 1) {
      b_loop_ub = in1->size[1];
    } else {
      b_loop_ub = in2->size[1];
    }
  } else {
    b_loop_ub = i1;
  }
  b_in1->size[1] = b_loop_ub;
  if (in4->size[2] == 1) {
    i1 = in3->size[2];
  } else {
    i1 = in4->size[2];
  }
  if (i1 == 1) {
    if (in2->size[2] == 1) {
      c_loop_ub = in1->size[2];
    } else {
      c_loop_ub = in2->size[2];
    }
  } else {
    c_loop_ub = i1;
  }
  b_in1->size[2] = c_loop_ub;
  emxEnsureCapacity_creal_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_0_2 = (in1->size[2] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  stride_1_2 = (in2->size[2] != 1);
  stride_2_0 = (in3->size[0] != 1);
  stride_2_1 = (in3->size[1] != 1);
  stride_2_2 = (in3->size[2] != 1);
  stride_3_0 = (in4->size[0] != 1);
  stride_3_1 = (in4->size[1] != 1);
  stride_3_2 = (in4->size[2] != 1);
  aux_0_2 = 0;
  aux_1_2 = 0;
  aux_2_2 = 0;
  aux_3_2 = 0;
  for (i = 0; i < c_loop_ub; i++) {
    int aux_0_1;
    int aux_1_1;
    int aux_2_1;
    int aux_3_1;
    aux_0_1 = 0;
    aux_1_1 = 0;
    aux_2_1 = 0;
    aux_3_1 = 0;
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        double b_in1_re_tmp;
        double c_in1_re_tmp;
        double in1_im;
        double in1_re;
        double in1_re_tmp;
        int b_in1_re_tmp_tmp;
        int in1_re_tmp_tmp;
        in1_re_tmp_tmp = i2 * stride_0_0;
        in1_im = in1_data[(in1_re_tmp_tmp + in1->size[0] * aux_0_1) +
                          in1->size[0] * in1->size[1] * aux_0_2]
                     .re;
        b_in1_re_tmp_tmp = i2 * stride_1_0;
        in1_re_tmp = in2_data[(b_in1_re_tmp_tmp + in2->size[0] * aux_1_1) +
                              in2->size[0] * in2->size[1] * aux_1_2]
                         .im;
        b_in1_re_tmp = in1_data[(in1_re_tmp_tmp + in1->size[0] * aux_0_1) +
                                in1->size[0] * in1->size[1] * aux_0_2]
                           .im;
        c_in1_re_tmp = in2_data[(b_in1_re_tmp_tmp + in2->size[0] * aux_1_1) +
                                in2->size[0] * in2->size[1] * aux_1_2]
                           .re;
        in1_re = in1_im * c_in1_re_tmp - b_in1_re_tmp * in1_re_tmp;
        in1_im = in1_im * in1_re_tmp + b_in1_re_tmp * c_in1_re_tmp;
        in1_re_tmp = in3_data[(i2 * stride_2_0 + in3->size[0] * aux_2_1) +
                              in3->size[0] * in3->size[1] * aux_2_2] *
                     in4_data[(i2 * stride_3_0 + in4->size[0] * aux_3_1) +
                              in4->size[0] * in4->size[1] * aux_3_2];
        if (in1_im == 0.0) {
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .re = in1_re / in1_re_tmp;
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .im = 0.0;
        } else if (in1_re == 0.0) {
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .re = 0.0;
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .im = in1_im / in1_re_tmp;
        } else {
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .re = in1_re / in1_re_tmp;
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .im = in1_im / in1_re_tmp;
        }
      }
      aux_3_1 += stride_3_1;
      aux_2_1 += stride_2_1;
      aux_1_1 += stride_1_1;
      aux_0_1 += stride_0_1;
    }
    aux_3_2 += stride_3_2;
    aux_2_2 += stride_2_2;
    aux_1_2 += stride_1_2;
    aux_0_2 += stride_0_2;
  }
  i = in1->size[0] * in1->size[1] * in1->size[2];
  in1->size[0] = b_in1->size[0];
  in1->size[1] = b_in1->size[1];
  in1->size[2] = b_in1->size[2];
  emxEnsureCapacity_creal_T(in1, i);
  in1_data = in1->data;
  loop_ub = b_in1->size[2];
  for (i = 0; i < loop_ub; i++) {
    b_loop_ub = b_in1->size[1];
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      c_loop_ub = b_in1->size[0];
      for (i2 = 0; i2 < c_loop_ub; i2++) {
        in1_data[(i2 + in1->size[0] * i1) + in1->size[0] * in1->size[1] * i] =
            b_in1_data[(i2 + b_in1->size[0] * i1) +
                       b_in1->size[0] * b_in1->size[1] * i];
      }
    }
  }
  emxFree_creal_T(&b_in1);
}

/* End of code generation (div.c) */
