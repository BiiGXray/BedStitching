/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * interp2.c
 *
 * Code generation for function 'interp2'
 *
 */

/* Include files */
#include "interp2.h"
#include "bsearch.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"
#include "omp.h"

/* Function Definitions */
void binary_expand_op_1(emxArray_real_T *in1, const emxArray_real_T *in2,
                        const emxArray_real_T *in3, const emxArray_real_T *in4,
                        const emxArray_real_T *in5, const emxArray_real_T *in6,
                        const emxArray_real_T *in7)
{
  emxArray_real_T *b_in3;
  emxArray_real_T *c_in3;
  const double *in3_data;
  const double *in4_data;
  const double *in5_data;
  double *b_in3_data;
  int aux_0_1;
  int aux_1_1;
  int i;
  int i1;
  int loop_ub;
  int stride_0_1_tmp;
  int stride_1_1;
  in5_data = in5->data;
  in4_data = in4->data;
  in3_data = in3->data;
  emxInit_real_T(&b_in3, 2);
  i = b_in3->size[0] * b_in3->size[1];
  b_in3->size[0] = 360;
  if (in4->size[1] == 1) {
    loop_ub = in3->size[1];
  } else {
    loop_ub = in4->size[1];
  }
  b_in3->size[1] = loop_ub;
  emxEnsureCapacity_real_T(b_in3, i);
  b_in3_data = b_in3->data;
  stride_0_1_tmp = (in3->size[1] != 1);
  stride_1_1 = (in4->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 360; i1++) {
      b_in3_data[i1 + 360 * i] =
          in3_data[i1 + 360 * aux_0_1] * in4_data[i1 + 360 * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1_tmp;
  }
  emxInit_real_T(&c_in3, 2);
  i = c_in3->size[0] * c_in3->size[1];
  c_in3->size[0] = 360;
  if (in5->size[1] == 1) {
    loop_ub = in3->size[1];
  } else {
    loop_ub = in5->size[1];
  }
  c_in3->size[1] = loop_ub;
  emxEnsureCapacity_real_T(c_in3, i);
  b_in3_data = c_in3->data;
  stride_1_1 = (in5->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 360; i1++) {
      b_in3_data[i1 + 360 * i] =
          in3_data[i1 + 360 * aux_0_1] * in5_data[i1 + 360 * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1_tmp;
  }
  interp2_local(in2, b_in3, c_in3, in6, in7, in1);
  emxFree_real_T(&c_in3);
  emxFree_real_T(&b_in3);
}

void interp2_local(const emxArray_real_T *V, const emxArray_real_T *Xq,
                   const emxArray_real_T *Yq, const emxArray_real_T *X,
                   const emxArray_real_T *Y, emxArray_real_T *Vq)
{
  const double *V_data;
  const double *X_data;
  const double *Xq_data;
  const double *Y_data;
  const double *Yq_data;
  double d;
  double d1;
  double qx1;
  double qx2;
  double rx;
  double zx1y1;
  double zx1y2;
  double *Vq_data;
  int ix;
  int iy;
  int k;
  int ub_loop;
  Y_data = Y->data;
  X_data = X->data;
  Yq_data = Yq->data;
  Xq_data = Xq->data;
  V_data = V->data;
  ub_loop = Vq->size[0] * Vq->size[1];
  Vq->size[0] = 360;
  Vq->size[1] = Xq->size[1];
  emxEnsureCapacity_real_T(Vq, ub_loop);
  Vq_data = Vq->data;
  ub_loop = 360 * Xq->size[1] - 1;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
    rx, d, ix, iy, zx1y1, qx1, zx1y2, qx2, d1)

  for (k = 0; k <= ub_loop; k++) {
    rx = Xq_data[k];
    if ((rx >= X_data[0]) && (rx <= X_data[X->size[1] - 1])) {
      d = Yq_data[k];
      if ((d >= Y_data[0]) && (d <= Y_data[Y->size[1] - 1])) {
        ix = b_bsearch(X, rx);
        iy = b_bsearch(Y, d);
        zx1y1 = V_data[(iy + V->size[0] * (ix - 1)) - 1];
        qx1 = V_data[(iy + V->size[0] * ix) - 1];
        zx1y2 = V_data[iy + V->size[0] * (ix - 1)];
        qx2 = V_data[iy + V->size[0] * ix];
        d1 = X_data[ix - 1];
        if (rx == d1) {
          qx1 = zx1y1;
          qx2 = zx1y2;
        } else if (!(rx == X_data[ix])) {
          rx = (rx - d1) / (X_data[ix] - d1);
          if (zx1y1 == qx1) {
            qx1 = zx1y1;
          } else {
            qx1 = (1.0 - rx) * zx1y1 + rx * qx1;
          }
          if (zx1y2 == qx2) {
            qx2 = zx1y2;
          } else {
            qx2 = (1.0 - rx) * zx1y2 + rx * qx2;
          }
        }
        rx = Y_data[iy - 1];
        if ((d == rx) || (qx1 == qx2)) {
          Vq_data[k] = qx1;
        } else if (d == Y_data[iy]) {
          Vq_data[k] = qx2;
        } else {
          rx = (d - rx) / (Y_data[iy] - rx);
          Vq_data[k] = (1.0 - rx) * qx1 + rx * qx2;
        }
      } else {
        Vq_data[k] = rtNaN;
      }
    } else {
      Vq_data[k] = rtNaN;
    }
  }
}

/* End of code generation (interp2.c) */
