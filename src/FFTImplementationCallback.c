/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * FFTImplementationCallback.c
 *
 * Code generation for function 'FFTImplementationCallback'
 *
 */

/* Include files */
#include "FFTImplementationCallback.h"
#include "get_rotZ_data.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"
#include "omp.h"
#include <math.h>

/* Function Declarations */
static void c_FFTImplementationCallback_doH(const emxArray_real_T *x,
                                            int xoffInit, emxArray_creal_T *y,
                                            int unsigned_nRows,
                                            const emxArray_real_T *costab,
                                            const emxArray_real_T *sintab);

static void d_FFTImplementationCallback_doH(
    const emxArray_real_T *x, int xoffInit, emxArray_creal_T *y, int nrowsx,
    int nRows, int nfft, const emxArray_creal_T *wwc,
    const emxArray_real_T *costab, const emxArray_real_T *sintab,
    const emxArray_real_T *costabinv, const emxArray_real_T *sintabinv);

static void d_FFTImplementationCallback_r2b(const emxArray_creal_T *x,
                                            int unsigned_nRows,
                                            const emxArray_real_T *costab,
                                            const emxArray_real_T *sintab,
                                            emxArray_creal_T *y);

static int e_FFTImplementationCallback_doH(
    const emxArray_real_T *x, int xoffInit, creal_T y_data[], int nfft,
    const creal_T wwc_data[], int wwc_size, const double costab_data[],
    const int costab_size[2], const double sintab_data[],
    const double costabinv_data[], const double sintabinv_data[]);

static void f_FFTImplementationCallback_r2b(const emxArray_creal_T *x,
                                            int xoffInit, int unsigned_nRows,
                                            const emxArray_real_T *costab,
                                            const emxArray_real_T *sintab,
                                            emxArray_creal_T *y);

/* Function Definitions */
static void c_FFTImplementationCallback_doH(const emxArray_real_T *x,
                                            int xoffInit, emxArray_creal_T *y,
                                            int unsigned_nRows,
                                            const emxArray_real_T *costab,
                                            const emxArray_real_T *sintab)
{
  emxArray_creal_T *reconVar1;
  emxArray_creal_T *reconVar2;
  emxArray_int32_T *bitrevIndex;
  emxArray_int32_T *wrapIndex;
  emxArray_real_T *hcostab;
  emxArray_real_T *hsintab;
  creal_T *reconVar1_data;
  creal_T *reconVar2_data;
  creal_T *y_data;
  const double *costab_data;
  const double *sintab_data;
  const double *x_data;
  double b_y_re_tmp;
  double c_y_re_tmp;
  double d_y_re_tmp;
  double im;
  double re;
  double temp2_im;
  double temp2_re;
  double temp_im;
  double temp_im_tmp;
  double temp_re;
  double temp_re_tmp;
  double y_re_tmp;
  double z_tmp;
  double *hcostab_data;
  double *hsintab_data;
  int hszCostab;
  int i;
  int iDelta2;
  int iheight;
  int iterVar;
  int ju;
  int k;
  int nRows;
  int nRowsD2;
  int u0;
  int *bitrevIndex_data;
  int *wrapIndex_data;
  bool tst;
  sintab_data = sintab->data;
  costab_data = costab->data;
  y_data = y->data;
  x_data = x->data;
  nRows = unsigned_nRows / 2;
  u0 = y->size[0];
  if (u0 > nRows) {
    u0 = nRows;
  }
  iDelta2 = nRows - 2;
  nRowsD2 = nRows / 2;
  k = nRowsD2 / 2;
  hszCostab = (int)((unsigned int)costab->size[1] >> 1);
  emxInit_real_T(&hcostab, 2);
  iheight = hcostab->size[0] * hcostab->size[1];
  hcostab->size[0] = 1;
  hcostab->size[1] = hszCostab;
  emxEnsureCapacity_real_T(hcostab, iheight);
  hcostab_data = hcostab->data;
  emxInit_real_T(&hsintab, 2);
  iheight = hsintab->size[0] * hsintab->size[1];
  hsintab->size[0] = 1;
  hsintab->size[1] = hszCostab;
  emxEnsureCapacity_real_T(hsintab, iheight);
  hsintab_data = hsintab->data;
  for (i = 0; i < hszCostab; i++) {
    iterVar = ((i + 1) << 1) - 2;
    hcostab_data[i] = costab_data[iterVar];
    hsintab_data[i] = sintab_data[iterVar];
  }
  emxInit_creal_T(&reconVar1, 1);
  iheight = reconVar1->size[0];
  reconVar1->size[0] = nRows;
  emxEnsureCapacity_creal_T(reconVar1, iheight);
  reconVar1_data = reconVar1->data;
  emxInit_creal_T(&reconVar2, 1);
  iheight = reconVar2->size[0];
  reconVar2->size[0] = nRows;
  emxEnsureCapacity_creal_T(reconVar2, iheight);
  reconVar2_data = reconVar2->data;
  emxInit_int32_T(&wrapIndex, 2);
  iheight = wrapIndex->size[0] * wrapIndex->size[1];
  wrapIndex->size[0] = 1;
  wrapIndex->size[1] = nRows;
  emxEnsureCapacity_int32_T(wrapIndex, iheight);
  wrapIndex_data = wrapIndex->data;
  for (i = 0; i < nRows; i++) {
    temp2_re = sintab_data[i];
    temp2_im = costab_data[i];
    reconVar1_data[i].re = temp2_re + 1.0;
    reconVar1_data[i].im = -temp2_im;
    reconVar2_data[i].re = 1.0 - temp2_re;
    reconVar2_data[i].im = temp2_im;
    if (i + 1 != 1) {
      wrapIndex_data[i] = (nRows - i) + 1;
    } else {
      wrapIndex_data[0] = 1;
    }
  }
  z_tmp = (double)unsigned_nRows / 2.0;
  ju = 0;
  hszCostab = 1;
  emxInit_int32_T(&bitrevIndex, 1);
  iterVar = (int)z_tmp;
  iheight = bitrevIndex->size[0];
  bitrevIndex->size[0] = (int)z_tmp;
  emxEnsureCapacity_int32_T(bitrevIndex, iheight);
  bitrevIndex_data = bitrevIndex->data;
  for (iheight = 0; iheight < iterVar; iheight++) {
    bitrevIndex_data[iheight] = 0;
  }
  for (iheight = 0; iheight <= u0 - 2; iheight++) {
    bitrevIndex_data[iheight] = hszCostab;
    iterVar = (int)z_tmp;
    tst = true;
    while (tst) {
      iterVar >>= 1;
      ju ^= iterVar;
      tst = ((ju & iterVar) == 0);
    }
    hszCostab = ju + 1;
  }
  bitrevIndex_data[u0 - 1] = hszCostab;
  if ((x->size[0] & 1) == 0) {
    tst = true;
    u0 = x->size[0];
  } else if (x->size[0] >= unsigned_nRows) {
    tst = true;
    u0 = unsigned_nRows;
  } else {
    tst = false;
    u0 = x->size[0] - 1;
  }
  if (u0 > unsigned_nRows) {
    u0 = unsigned_nRows;
  }
  temp2_re = (double)u0 / 2.0;
  iheight = (int)temp2_re;
  for (i = 0; i < iheight; i++) {
    hszCostab = xoffInit + (i << 1);
    y_data[bitrevIndex_data[i] - 1].re = x_data[hszCostab];
    y_data[bitrevIndex_data[i] - 1].im = x_data[hszCostab + 1];
  }
  if (!tst) {
    iheight = bitrevIndex_data[(int)temp2_re] - 1;
    if ((int)temp2_re - 1 < 0) {
      u0 = xoffInit;
    } else {
      u0 = xoffInit + ((int)temp2_re << 1);
    }
    y_data[iheight].re = x_data[u0];
    y_data[iheight].im = 0.0;
  }
  emxFree_int32_T(&bitrevIndex);
  if (nRows > 1) {
    for (i = 0; i <= iDelta2; i += 2) {
      temp2_re = y_data[i + 1].re;
      temp2_im = y_data[i + 1].im;
      temp_re = temp2_re;
      temp_im = temp2_im;
      re = y_data[i].re;
      im = y_data[i].im;
      temp2_re = re - temp2_re;
      temp2_im = im - temp2_im;
      y_data[i + 1].re = temp2_re;
      y_data[i + 1].im = temp2_im;
      re += temp_re;
      im += temp_im;
      y_data[i].re = re;
      y_data[i].im = im;
    }
  }
  nRows = 2;
  iDelta2 = 4;
  iheight = ((k - 1) << 2) + 1;
  while (k > 0) {
    for (i = 0; i < iheight; i += iDelta2) {
      iterVar = i + nRows;
      temp_re = y_data[iterVar].re;
      temp_im = y_data[iterVar].im;
      y_data[iterVar].re = y_data[i].re - temp_re;
      y_data[iterVar].im = y_data[i].im - temp_im;
      y_data[i].re += temp_re;
      y_data[i].im += temp_im;
    }
    iterVar = 1;
    for (hszCostab = k; hszCostab < nRowsD2; hszCostab += k) {
      temp2_re = hcostab_data[hszCostab];
      temp2_im = hsintab_data[hszCostab];
      i = iterVar;
      ju = iterVar + iheight;
      while (i < ju) {
        u0 = i + nRows;
        temp_re_tmp = y_data[u0].im;
        temp_im = y_data[u0].re;
        temp_re = temp2_re * temp_im - temp2_im * temp_re_tmp;
        temp_im = temp2_re * temp_re_tmp + temp2_im * temp_im;
        y_data[u0].re = y_data[i].re - temp_re;
        y_data[u0].im = y_data[i].im - temp_im;
        y_data[i].re += temp_re;
        y_data[i].im += temp_im;
        i += iDelta2;
      }
      iterVar++;
    }
    k /= 2;
    nRows = iDelta2;
    iDelta2 += iDelta2;
    iheight -= nRows;
  }
  emxFree_real_T(&hsintab);
  emxFree_real_T(&hcostab);
  iterVar = (int)z_tmp / 2;
  temp2_im = y_data[0].re;
  temp_im_tmp = y_data[0].im;
  y_re_tmp = temp2_im * reconVar1_data[0].re;
  temp_im = temp2_im * reconVar1_data[0].im;
  b_y_re_tmp = temp2_im * reconVar2_data[0].re;
  re = temp2_im * reconVar2_data[0].im;
  y_data[0].re = 0.5 * ((y_re_tmp - temp_im_tmp * reconVar1_data[0].im) +
                        (b_y_re_tmp - -temp_im_tmp * reconVar2_data[0].im));
  y_data[0].im = 0.5 * ((temp_im + temp_im_tmp * reconVar1_data[0].re) +
                        (re + -temp_im_tmp * reconVar2_data[0].re));
  y_data[(int)z_tmp].re =
      0.5 * ((b_y_re_tmp - temp_im_tmp * reconVar2_data[0].im) +
             (y_re_tmp - -temp_im_tmp * reconVar1_data[0].im));
  y_data[(int)z_tmp].im =
      0.5 * ((re + temp_im_tmp * reconVar2_data[0].re) +
             (temp_im + -temp_im_tmp * reconVar1_data[0].re));
  for (i = 2; i <= iterVar; i++) {
    temp_re_tmp = y_data[i - 1].re;
    temp_im_tmp = y_data[i - 1].im;
    iheight = wrapIndex_data[i - 1];
    temp2_im = y_data[iheight - 1].re;
    temp_re = y_data[iheight - 1].im;
    y_re_tmp = reconVar1_data[i - 1].im;
    b_y_re_tmp = reconVar1_data[i - 1].re;
    c_y_re_tmp = reconVar2_data[i - 1].im;
    d_y_re_tmp = reconVar2_data[i - 1].re;
    y_data[i - 1].re =
        0.5 * ((temp_re_tmp * b_y_re_tmp - temp_im_tmp * y_re_tmp) +
               (temp2_im * d_y_re_tmp - -temp_re * c_y_re_tmp));
    y_data[i - 1].im =
        0.5 * ((temp_re_tmp * y_re_tmp + temp_im_tmp * b_y_re_tmp) +
               (temp2_im * c_y_re_tmp + -temp_re * d_y_re_tmp));
    hszCostab = ((int)z_tmp + i) - 1;
    y_data[hszCostab].re =
        0.5 * ((temp_re_tmp * d_y_re_tmp - temp_im_tmp * c_y_re_tmp) +
               (temp2_im * b_y_re_tmp - -temp_re * y_re_tmp));
    y_data[hszCostab].im =
        0.5 * ((temp_re_tmp * c_y_re_tmp + temp_im_tmp * d_y_re_tmp) +
               (temp2_im * y_re_tmp + -temp_re * b_y_re_tmp));
    re = reconVar1_data[iheight - 1].im;
    im = reconVar1_data[iheight - 1].re;
    temp_im = reconVar2_data[iheight - 1].im;
    temp2_re = reconVar2_data[iheight - 1].re;
    y_data[iheight - 1].re =
        0.5 * ((temp2_im * im - temp_re * re) +
               (temp_re_tmp * temp2_re - -temp_im_tmp * temp_im));
    y_data[iheight - 1].im =
        0.5 * ((temp2_im * re + temp_re * im) +
               (temp_re_tmp * temp_im + -temp_im_tmp * temp2_re));
    iheight = (iheight + (int)z_tmp) - 1;
    y_data[iheight].re = 0.5 * ((temp2_im * temp2_re - temp_re * temp_im) +
                                (temp_re_tmp * im - -temp_im_tmp * re));
    y_data[iheight].im = 0.5 * ((temp2_im * temp_im + temp_re * temp2_re) +
                                (temp_re_tmp * re + -temp_im_tmp * im));
  }
  emxFree_int32_T(&wrapIndex);
  if (iterVar != 0) {
    temp_re_tmp = y_data[iterVar].re;
    temp_im_tmp = y_data[iterVar].im;
    y_re_tmp = reconVar1_data[iterVar].im;
    b_y_re_tmp = reconVar1_data[iterVar].re;
    c_y_re_tmp = temp_re_tmp * b_y_re_tmp;
    temp_im = temp_re_tmp * y_re_tmp;
    d_y_re_tmp = reconVar2_data[iterVar].im;
    im = reconVar2_data[iterVar].re;
    temp2_re = temp_re_tmp * im;
    re = temp_re_tmp * d_y_re_tmp;
    y_data[iterVar].re = 0.5 * ((c_y_re_tmp - temp_im_tmp * y_re_tmp) +
                                (temp2_re - -temp_im_tmp * d_y_re_tmp));
    y_data[iterVar].im =
        0.5 * ((temp_im + temp_im_tmp * b_y_re_tmp) + (re + -temp_im_tmp * im));
    iheight = (int)z_tmp + iterVar;
    y_data[iheight].re = 0.5 * ((temp2_re - temp_im_tmp * d_y_re_tmp) +
                                (c_y_re_tmp - -temp_im_tmp * y_re_tmp));
    y_data[iheight].im =
        0.5 * ((re + temp_im_tmp * im) + (temp_im + -temp_im_tmp * b_y_re_tmp));
  }
  emxFree_creal_T(&reconVar2);
  emxFree_creal_T(&reconVar1);
}

static void d_FFTImplementationCallback_doH(
    const emxArray_real_T *x, int xoffInit, emxArray_creal_T *y, int nrowsx,
    int nRows, int nfft, const emxArray_creal_T *wwc,
    const emxArray_real_T *costab, const emxArray_real_T *sintab,
    const emxArray_real_T *costabinv, const emxArray_real_T *sintabinv)
{
  emxArray_creal_T *b_fv;
  emxArray_creal_T *fv;
  emxArray_creal_T *reconVar1;
  emxArray_creal_T *reconVar2;
  emxArray_creal_T *ytmp;
  emxArray_int32_T *wrapIndex;
  emxArray_real_T *b_costab;
  emxArray_real_T *b_sintab;
  emxArray_real_T *costab1q;
  emxArray_real_T *hcostabinv;
  emxArray_real_T *hsintab;
  emxArray_real_T *hsintabinv;
  const creal_T *wwc_data;
  creal_T *b_fv_data;
  creal_T *fv_data;
  creal_T *reconVar1_data;
  creal_T *reconVar2_data;
  creal_T *y_data;
  creal_T *ytmp_data;
  const double *costab_data;
  const double *costabinv_data;
  const double *sintab_data;
  const double *sintabinv_data;
  const double *x_data;
  double a_im;
  double a_re;
  double b_im;
  double b_re;
  double e;
  double *b_costab_data;
  double *b_sintab_data;
  double *costab1q_data;
  double *hcostabinv_data;
  double *hsintab_data;
  double *hsintabinv_data;
  int hnRows;
  int i;
  int k;
  int n;
  int nd2;
  int u0;
  int *wrapIndex_data;
  bool nxeven;
  sintabinv_data = sintabinv->data;
  costabinv_data = costabinv->data;
  sintab_data = sintab->data;
  costab_data = costab->data;
  wwc_data = wwc->data;
  y_data = y->data;
  x_data = x->data;
  hnRows = nRows / 2;
  emxInit_creal_T(&ytmp, 1);
  i = ytmp->size[0];
  ytmp->size[0] = hnRows;
  emxEnsureCapacity_creal_T(ytmp, i);
  ytmp_data = ytmp->data;
  if (hnRows > nrowsx) {
    i = ytmp->size[0];
    ytmp->size[0] = hnRows;
    emxEnsureCapacity_creal_T(ytmp, i);
    ytmp_data = ytmp->data;
    for (i = 0; i < hnRows; i++) {
      ytmp_data[i].re = 0.0;
      ytmp_data[i].im = 0.0;
    }
  }
  if ((x->size[0] & 1) == 0) {
    nxeven = true;
    u0 = x->size[0];
  } else if (x->size[0] >= nRows) {
    nxeven = true;
    u0 = nRows;
  } else {
    nxeven = false;
    u0 = x->size[0] - 1;
  }
  if (u0 > nRows) {
    u0 = nRows;
  }
  nd2 = nRows << 1;
  e = 6.2831853071795862 / (double)nd2;
  n = nd2 / 2 / 2;
  emxInit_real_T(&costab1q, 2);
  i = costab1q->size[0] * costab1q->size[1];
  costab1q->size[0] = 1;
  costab1q->size[1] = n + 1;
  emxEnsureCapacity_real_T(costab1q, i);
  costab1q_data = costab1q->data;
  costab1q_data[0] = 1.0;
  nd2 = (int)((unsigned int)n >> 1) - 1;
  for (k = 0; k <= nd2; k++) {
    costab1q_data[k + 1] = cos(e * ((double)k + 1.0));
  }
  i = nd2 + 2;
  nd2 = n - 1;
  for (k = i; k <= nd2; k++) {
    costab1q_data[k] = sin(e * (double)(n - k));
  }
  costab1q_data[n] = 0.0;
  n = costab1q->size[1] - 1;
  nd2 = (costab1q->size[1] - 1) << 1;
  emxInit_real_T(&b_costab, 2);
  i = b_costab->size[0] * b_costab->size[1];
  b_costab->size[0] = 1;
  b_costab->size[1] = nd2 + 1;
  emxEnsureCapacity_real_T(b_costab, i);
  b_costab_data = b_costab->data;
  emxInit_real_T(&b_sintab, 2);
  i = b_sintab->size[0] * b_sintab->size[1];
  b_sintab->size[0] = 1;
  b_sintab->size[1] = nd2 + 1;
  emxEnsureCapacity_real_T(b_sintab, i);
  b_sintab_data = b_sintab->data;
  b_costab_data[0] = 1.0;
  b_sintab_data[0] = 0.0;
  for (k = 0; k < n; k++) {
    b_costab_data[k + 1] = costab1q_data[k + 1];
    b_sintab_data[k + 1] = -costab1q_data[(n - k) - 1];
  }
  i = costab1q->size[1];
  for (k = i; k <= nd2; k++) {
    b_costab_data[k] = -costab1q_data[nd2 - k];
    b_sintab_data[k] = -costab1q_data[k - n];
  }
  nd2 = (int)((unsigned int)costab->size[1] >> 1);
  i = costab1q->size[0] * costab1q->size[1];
  costab1q->size[0] = 1;
  costab1q->size[1] = nd2;
  emxEnsureCapacity_real_T(costab1q, i);
  costab1q_data = costab1q->data;
  emxInit_real_T(&hsintab, 2);
  i = hsintab->size[0] * hsintab->size[1];
  hsintab->size[0] = 1;
  hsintab->size[1] = nd2;
  emxEnsureCapacity_real_T(hsintab, i);
  hsintab_data = hsintab->data;
  emxInit_real_T(&hcostabinv, 2);
  i = hcostabinv->size[0] * hcostabinv->size[1];
  hcostabinv->size[0] = 1;
  hcostabinv->size[1] = nd2;
  emxEnsureCapacity_real_T(hcostabinv, i);
  hcostabinv_data = hcostabinv->data;
  emxInit_real_T(&hsintabinv, 2);
  i = hsintabinv->size[0] * hsintabinv->size[1];
  hsintabinv->size[0] = 1;
  hsintabinv->size[1] = nd2;
  emxEnsureCapacity_real_T(hsintabinv, i);
  hsintabinv_data = hsintabinv->data;
  for (k = 0; k < nd2; k++) {
    n = ((k + 1) << 1) - 2;
    costab1q_data[k] = costab_data[n];
    hsintab_data[k] = sintab_data[n];
    hcostabinv_data[k] = costabinv_data[n];
    hsintabinv_data[k] = sintabinv_data[n];
  }
  emxInit_creal_T(&reconVar1, 1);
  i = reconVar1->size[0];
  reconVar1->size[0] = hnRows;
  emxEnsureCapacity_creal_T(reconVar1, i);
  reconVar1_data = reconVar1->data;
  emxInit_creal_T(&reconVar2, 1);
  i = reconVar2->size[0];
  reconVar2->size[0] = hnRows;
  emxEnsureCapacity_creal_T(reconVar2, i);
  reconVar2_data = reconVar2->data;
  emxInit_int32_T(&wrapIndex, 2);
  i = wrapIndex->size[0] * wrapIndex->size[1];
  wrapIndex->size[0] = 1;
  wrapIndex->size[1] = hnRows;
  emxEnsureCapacity_int32_T(wrapIndex, i);
  wrapIndex_data = wrapIndex->data;
  for (k = 0; k < hnRows; k++) {
    i = k << 1;
    e = b_sintab_data[i];
    a_re = b_costab_data[i];
    reconVar1_data[k].re = e + 1.0;
    reconVar1_data[k].im = -a_re;
    reconVar2_data[k].re = 1.0 - e;
    reconVar2_data[k].im = a_re;
    if (k + 1 != 1) {
      wrapIndex_data[k] = (hnRows - k) + 1;
    } else {
      wrapIndex_data[0] = 1;
    }
  }
  emxFree_real_T(&b_sintab);
  emxFree_real_T(&b_costab);
  e = (double)u0 / 2.0;
  i = (int)e;
  for (n = 0; n < i; n++) {
    nd2 = (hnRows + n) - 1;
    a_re = wwc_data[nd2].re;
    a_im = wwc_data[nd2].im;
    nd2 = xoffInit + (n << 1);
    b_re = x_data[nd2];
    b_im = x_data[nd2 + 1];
    ytmp_data[n].re = a_re * b_re + a_im * b_im;
    ytmp_data[n].im = a_re * b_im - a_im * b_re;
  }
  if (!nxeven) {
    nd2 = (hnRows + (int)e) - 1;
    a_re = wwc_data[nd2].re;
    a_im = wwc_data[nd2].im;
    if ((int)e - 1 < 0) {
      i = xoffInit;
    } else {
      i = xoffInit + ((int)e << 1);
    }
    b_re = x_data[i];
    ytmp_data[(int)((double)u0 / 2.0)].re = a_re * b_re + a_im * 0.0;
    ytmp_data[(int)((double)u0 / 2.0)].im = a_re * 0.0 - a_im * b_re;
    if ((int)e + 2 <= hnRows) {
      i = (int)e + 2;
      for (k = i; k <= hnRows; k++) {
        ytmp_data[k - 1].re = 0.0;
        ytmp_data[k - 1].im = 0.0;
      }
    }
  } else if ((int)e + 1 <= hnRows) {
    i = (int)e + 1;
    for (k = i; k <= hnRows; k++) {
      ytmp_data[k - 1].re = 0.0;
      ytmp_data[k - 1].im = 0.0;
    }
  }
  nd2 = (int)((double)nfft / 2.0);
  emxInit_creal_T(&fv, 1);
  d_FFTImplementationCallback_r2b(ytmp, nd2, costab1q, hsintab, fv);
  fv_data = fv->data;
  emxInit_creal_T(&b_fv, 1);
  d_FFTImplementationCallback_r2b(wwc, nd2, costab1q, hsintab, b_fv);
  emxFree_real_T(&costab1q);
  emxFree_real_T(&hsintab);
  i = b_fv->size[0];
  b_fv->size[0] = fv->size[0];
  emxEnsureCapacity_creal_T(b_fv, i);
  b_fv_data = b_fv->data;
  n = fv->size[0];
  for (i = 0; i < n; i++) {
    e = fv_data[i].re;
    a_re = b_fv_data[i].im;
    a_im = fv_data[i].im;
    b_re = b_fv_data[i].re;
    b_fv_data[i].re = e * b_re - a_im * a_re;
    b_fv_data[i].im = e * a_re + a_im * b_re;
  }
  d_FFTImplementationCallback_r2b(b_fv, nd2, hcostabinv, hsintabinv, fv);
  fv_data = fv->data;
  emxFree_creal_T(&b_fv);
  emxFree_real_T(&hsintabinv);
  emxFree_real_T(&hcostabinv);
  if (fv->size[0] > 1) {
    e = 1.0 / (double)fv->size[0];
    n = fv->size[0];
    for (i = 0; i < n; i++) {
      fv_data[i].re *= e;
      fv_data[i].im *= e;
    }
  }
  i = wwc->size[0];
  for (k = hnRows; k <= i; k++) {
    e = wwc_data[k - 1].re;
    a_re = fv_data[k - 1].im;
    a_im = wwc_data[k - 1].im;
    b_re = fv_data[k - 1].re;
    nd2 = k - hnRows;
    ytmp_data[nd2].re = e * b_re + a_im * a_re;
    ytmp_data[nd2].im = e * a_re - a_im * b_re;
  }
  emxFree_creal_T(&fv);
  for (k = 0; k < hnRows; k++) {
    double b_ytmp_re_tmp;
    double ytmp_im_tmp;
    double ytmp_re_tmp;
    i = wrapIndex_data[k];
    e = ytmp_data[k].re;
    a_re = reconVar1_data[k].im;
    a_im = ytmp_data[k].im;
    b_re = reconVar1_data[k].re;
    b_im = ytmp_data[i - 1].re;
    ytmp_im_tmp = -ytmp_data[i - 1].im;
    ytmp_re_tmp = reconVar2_data[k].im;
    b_ytmp_re_tmp = reconVar2_data[k].re;
    y_data[k].re = 0.5 * ((e * b_re - a_im * a_re) +
                          (b_im * b_ytmp_re_tmp - ytmp_im_tmp * ytmp_re_tmp));
    y_data[k].im = 0.5 * ((e * a_re + a_im * b_re) +
                          (b_im * ytmp_re_tmp + ytmp_im_tmp * b_ytmp_re_tmp));
    i = hnRows + k;
    y_data[i].re = 0.5 * ((e * b_ytmp_re_tmp - a_im * ytmp_re_tmp) +
                          (b_im * b_re - ytmp_im_tmp * a_re));
    y_data[i].im = 0.5 * ((e * ytmp_re_tmp + a_im * b_ytmp_re_tmp) +
                          (b_im * a_re + ytmp_im_tmp * b_re));
  }
  emxFree_creal_T(&reconVar2);
  emxFree_creal_T(&reconVar1);
  emxFree_int32_T(&wrapIndex);
  emxFree_creal_T(&ytmp);
}

static void d_FFTImplementationCallback_r2b(const emxArray_creal_T *x,
                                            int unsigned_nRows,
                                            const emxArray_real_T *costab,
                                            const emxArray_real_T *sintab,
                                            emxArray_creal_T *y)
{
  const creal_T *x_data;
  creal_T *y_data;
  const double *costab_data;
  const double *sintab_data;
  double temp_im;
  double temp_re;
  double temp_re_tmp;
  double twid_re;
  int i;
  int iDelta;
  int iDelta2;
  int iheight;
  int ihi;
  int iy;
  int j;
  int ju;
  int k;
  int nRowsD2;
  sintab_data = sintab->data;
  costab_data = costab->data;
  x_data = x->data;
  iy = y->size[0];
  y->size[0] = unsigned_nRows;
  emxEnsureCapacity_creal_T(y, iy);
  y_data = y->data;
  if (unsigned_nRows > x->size[0]) {
    iy = y->size[0];
    y->size[0] = unsigned_nRows;
    emxEnsureCapacity_creal_T(y, iy);
    y_data = y->data;
    for (iy = 0; iy < unsigned_nRows; iy++) {
      y_data[iy].re = 0.0;
      y_data[iy].im = 0.0;
    }
  }
  j = x->size[0];
  if (j > unsigned_nRows) {
    j = unsigned_nRows;
  }
  ihi = unsigned_nRows - 2;
  nRowsD2 = unsigned_nRows / 2;
  k = nRowsD2 / 2;
  iy = 0;
  ju = 0;
  for (i = 0; i <= j - 2; i++) {
    bool tst;
    y_data[iy] = x_data[i];
    iy = unsigned_nRows;
    tst = true;
    while (tst) {
      iy >>= 1;
      ju ^= iy;
      tst = ((ju & iy) == 0);
    }
    iy = ju;
  }
  if (j - 2 < 0) {
    j = 0;
  } else {
    j--;
  }
  y_data[iy] = x_data[j];
  if (unsigned_nRows > 1) {
    for (i = 0; i <= ihi; i += 2) {
      temp_re_tmp = y_data[i + 1].re;
      temp_im = y_data[i + 1].im;
      temp_re = y_data[i].re;
      twid_re = y_data[i].im;
      y_data[i + 1].re = temp_re - temp_re_tmp;
      y_data[i + 1].im = twid_re - temp_im;
      y_data[i].re = temp_re + temp_re_tmp;
      y_data[i].im = twid_re + temp_im;
    }
  }
  iDelta = 2;
  iDelta2 = 4;
  iheight = ((k - 1) << 2) + 1;
  while (k > 0) {
    for (i = 0; i < iheight; i += iDelta2) {
      iy = i + iDelta;
      temp_re = y_data[iy].re;
      temp_im = y_data[iy].im;
      y_data[iy].re = y_data[i].re - temp_re;
      y_data[iy].im = y_data[i].im - temp_im;
      y_data[i].re += temp_re;
      y_data[i].im += temp_im;
    }
    iy = 1;
    for (j = k; j < nRowsD2; j += k) {
      double twid_im;
      twid_re = costab_data[j];
      twid_im = sintab_data[j];
      i = iy;
      ihi = iy + iheight;
      while (i < ihi) {
        ju = i + iDelta;
        temp_re_tmp = y_data[ju].im;
        temp_im = y_data[ju].re;
        temp_re = twid_re * temp_im - twid_im * temp_re_tmp;
        temp_im = twid_re * temp_re_tmp + twid_im * temp_im;
        y_data[ju].re = y_data[i].re - temp_re;
        y_data[ju].im = y_data[i].im - temp_im;
        y_data[i].re += temp_re;
        y_data[i].im += temp_im;
        i += iDelta2;
      }
      iy++;
    }
    k /= 2;
    iDelta = iDelta2;
    iDelta2 += iDelta2;
    iheight -= iDelta;
  }
}

static int e_FFTImplementationCallback_doH(
    const emxArray_real_T *x, int xoffInit, creal_T y_data[], int nfft,
    const creal_T wwc_data[], int wwc_size, const double costab_data[],
    const int costab_size[2], const double sintab_data[],
    const double costabinv_data[], const double sintabinv_data[])
{
  emxArray_creal_T b_wwc_data;
  emxArray_creal_T b_ytmp_data;
  emxArray_creal_T d_y_data;
  emxArray_creal_T *r;
  emxArray_creal_T *y;
  emxArray_int32_T *wrapIndex;
  emxArray_real_T b_hcostab_data;
  emxArray_real_T b_hcostabinv_data;
  emxArray_real_T b_hsintab_data;
  emxArray_real_T b_hsintabinv_data;
  emxArray_real_T c_hcostab_data;
  emxArray_real_T c_hsintab_data;
  emxArray_real_T *costab;
  emxArray_real_T *costab1q;
  emxArray_real_T *sintab;
  creal_T c_y_data[720];
  creal_T reconVar1_data[180];
  creal_T reconVar2_data[180];
  creal_T ytmp_data[180];
  creal_T *b_y_data;
  creal_T *r1;
  double hcostab_data[360];
  double hcostabinv_data[360];
  double hsintab_data[360];
  double hsintabinv_data[360];
  const double *x_data;
  double b_ytmp_re_tmp;
  double c_ytmp_re_tmp;
  double costab_tmp;
  double sintab_tmp;
  double ytmp_re_tmp;
  double *b_costab_data;
  double *b_sintab_data;
  double *costab1q_data;
  int hcostab_size[2];
  int hcostabinv_size[2];
  int hsintab_size[2];
  int hsintabinv_size[2];
  int b_y_size;
  int hcostab_tmp;
  int hszCostab;
  int i;
  int y_size;
  int ytmp_size;
  int *wrapIndex_data;
  x_data = x->data;
  ytmp_size = 180;
  emxInit_real_T(&costab1q, 2);
  hcostab_tmp = costab1q->size[0] * costab1q->size[1];
  costab1q->size[0] = 1;
  costab1q->size[1] = 181;
  emxEnsureCapacity_real_T(costab1q, hcostab_tmp);
  costab1q_data = costab1q->data;
  costab1q_data[0] = 1.0;
  for (hszCostab = 0; hszCostab < 90; hszCostab++) {
    costab1q_data[hszCostab + 1] =
        cos(0.0087266462599716477 * ((double)hszCostab + 1.0));
  }
  for (hszCostab = 0; hszCostab < 89; hszCostab++) {
    costab1q_data[hszCostab + 91] =
        sin(0.0087266462599716477 * (180.0 - ((double)hszCostab + 91.0)));
  }
  costab1q_data[180] = 0.0;
  emxInit_real_T(&costab, 2);
  hcostab_tmp = costab->size[0] * costab->size[1];
  costab->size[0] = 1;
  costab->size[1] = 361;
  emxEnsureCapacity_real_T(costab, hcostab_tmp);
  b_costab_data = costab->data;
  emxInit_real_T(&sintab, 2);
  hcostab_tmp = sintab->size[0] * sintab->size[1];
  sintab->size[0] = 1;
  sintab->size[1] = 361;
  emxEnsureCapacity_real_T(sintab, hcostab_tmp);
  b_sintab_data = sintab->data;
  b_costab_data[0] = 1.0;
  b_sintab_data[0] = 0.0;
  for (hszCostab = 0; hszCostab < 180; hszCostab++) {
    costab_tmp = costab1q_data[hszCostab + 1];
    b_costab_data[hszCostab + 1] = costab_tmp;
    sintab_tmp = -costab1q_data[179 - hszCostab];
    b_sintab_data[hszCostab + 1] = sintab_tmp;
    b_costab_data[hszCostab + 181] = sintab_tmp;
    b_sintab_data[hszCostab + 181] = -costab_tmp;
  }
  emxFree_real_T(&costab1q);
  hszCostab = (int)((unsigned int)costab_size[1] >> 1);
  hcostab_size[0] = 1;
  hcostab_size[1] = hszCostab;
  hsintab_size[0] = 1;
  hsintab_size[1] = hszCostab;
  hcostabinv_size[0] = 1;
  hcostabinv_size[1] = hszCostab;
  hsintabinv_size[0] = 1;
  hsintabinv_size[1] = hszCostab;
  for (i = 0; i < hszCostab; i++) {
    hcostab_tmp = ((i + 1) << 1) - 2;
    hcostab_data[i] = costab_data[hcostab_tmp];
    hsintab_data[i] = sintab_data[hcostab_tmp];
    hcostabinv_data[i] = costabinv_data[hcostab_tmp];
    hsintabinv_data[i] = sintabinv_data[hcostab_tmp];
  }
  emxInit_int32_T(&wrapIndex, 2);
  hcostab_tmp = wrapIndex->size[0] * wrapIndex->size[1];
  wrapIndex->size[0] = 1;
  wrapIndex->size[1] = 180;
  emxEnsureCapacity_int32_T(wrapIndex, hcostab_tmp);
  wrapIndex_data = wrapIndex->data;
  for (i = 0; i < 180; i++) {
    hcostab_tmp = i << 1;
    ytmp_re_tmp = b_sintab_data[hcostab_tmp];
    b_ytmp_re_tmp = b_costab_data[hcostab_tmp];
    reconVar1_data[i].re = ytmp_re_tmp + 1.0;
    reconVar1_data[i].im = -b_ytmp_re_tmp;
    reconVar2_data[i].re = 1.0 - ytmp_re_tmp;
    reconVar2_data[i].im = b_ytmp_re_tmp;
    if (i + 1 != 1) {
      wrapIndex_data[i] = 181 - i;
    } else {
      wrapIndex_data[0] = 1;
    }
    hszCostab = xoffInit + hcostab_tmp;
    costab_tmp = x_data[hszCostab];
    sintab_tmp = x_data[hszCostab + 1];
    ytmp_re_tmp = wwc_data[i + 179].re;
    b_ytmp_re_tmp = wwc_data[i + 179].im;
    ytmp_data[i].re = ytmp_re_tmp * costab_tmp + b_ytmp_re_tmp * sintab_tmp;
    ytmp_data[i].im = ytmp_re_tmp * sintab_tmp - b_ytmp_re_tmp * costab_tmp;
  }
  emxFree_real_T(&sintab);
  emxFree_real_T(&costab);
  costab_tmp = (double)nfft / 2.0;
  b_ytmp_data.data = &ytmp_data[0];
  b_ytmp_data.size = &ytmp_size;
  b_ytmp_data.allocatedSize = 180;
  b_ytmp_data.numDimensions = 1;
  b_ytmp_data.canFreeData = false;
  b_hcostab_data.data = &hcostab_data[0];
  b_hcostab_data.size = &hcostab_size[0];
  b_hcostab_data.allocatedSize = 360;
  b_hcostab_data.numDimensions = 2;
  b_hcostab_data.canFreeData = false;
  b_hsintab_data.data = &hsintab_data[0];
  b_hsintab_data.size = &hsintab_size[0];
  b_hsintab_data.allocatedSize = 360;
  b_hsintab_data.numDimensions = 2;
  b_hsintab_data.canFreeData = false;
  emxInit_creal_T(&y, 1);
  d_FFTImplementationCallback_r2b(&b_ytmp_data, (int)costab_tmp,
                                  &b_hcostab_data, &b_hsintab_data, y);
  b_y_data = y->data;
  b_wwc_data.data = (creal_T *)&wwc_data[0];
  b_wwc_data.size = &wwc_size;
  b_wwc_data.allocatedSize = -1;
  b_wwc_data.numDimensions = 1;
  b_wwc_data.canFreeData = false;
  c_hcostab_data.data = &hcostab_data[0];
  c_hcostab_data.size = &hcostab_size[0];
  c_hcostab_data.allocatedSize = 360;
  c_hcostab_data.numDimensions = 2;
  c_hcostab_data.canFreeData = false;
  c_hsintab_data.data = &hsintab_data[0];
  c_hsintab_data.size = &hsintab_size[0];
  c_hsintab_data.allocatedSize = 360;
  c_hsintab_data.numDimensions = 2;
  c_hsintab_data.canFreeData = false;
  emxInit_creal_T(&r, 1);
  d_FFTImplementationCallback_r2b(&b_wwc_data, (int)costab_tmp, &c_hcostab_data,
                                  &c_hsintab_data, r);
  r1 = r->data;
  b_y_size = y->size[0];
  hszCostab = y->size[0];
  for (hcostab_tmp = 0; hcostab_tmp < hszCostab; hcostab_tmp++) {
    ytmp_re_tmp = b_y_data[hcostab_tmp].re;
    b_ytmp_re_tmp = r1[hcostab_tmp].im;
    sintab_tmp = b_y_data[hcostab_tmp].im;
    c_ytmp_re_tmp = r1[hcostab_tmp].re;
    c_y_data[hcostab_tmp].re =
        ytmp_re_tmp * c_ytmp_re_tmp - sintab_tmp * b_ytmp_re_tmp;
    c_y_data[hcostab_tmp].im =
        ytmp_re_tmp * b_ytmp_re_tmp + sintab_tmp * c_ytmp_re_tmp;
  }
  emxFree_creal_T(&r);
  d_y_data.data = &c_y_data[0];
  d_y_data.size = &b_y_size;
  d_y_data.allocatedSize = 720;
  d_y_data.numDimensions = 1;
  d_y_data.canFreeData = false;
  b_hcostabinv_data.data = &hcostabinv_data[0];
  b_hcostabinv_data.size = &hcostabinv_size[0];
  b_hcostabinv_data.allocatedSize = 360;
  b_hcostabinv_data.numDimensions = 2;
  b_hcostabinv_data.canFreeData = false;
  b_hsintabinv_data.data = &hsintabinv_data[0];
  b_hsintabinv_data.size = &hsintabinv_size[0];
  b_hsintabinv_data.allocatedSize = 360;
  b_hsintabinv_data.numDimensions = 2;
  b_hsintabinv_data.canFreeData = false;
  d_FFTImplementationCallback_r2b(&d_y_data, (int)costab_tmp,
                                  &b_hcostabinv_data, &b_hsintabinv_data, y);
  b_y_data = y->data;
  if (y->size[0] > 1) {
    costab_tmp = 1.0 / (double)y->size[0];
    hszCostab = y->size[0];
    for (hcostab_tmp = 0; hcostab_tmp < hszCostab; hcostab_tmp++) {
      b_y_data[hcostab_tmp].re *= costab_tmp;
      b_y_data[hcostab_tmp].im *= costab_tmp;
    }
  }
  hcostab_tmp = wwc_size;
  for (hszCostab = 180; hszCostab <= hcostab_tmp; hszCostab++) {
    ytmp_re_tmp = wwc_data[hszCostab - 1].re;
    b_ytmp_re_tmp = b_y_data[hszCostab - 1].im;
    sintab_tmp = wwc_data[hszCostab - 1].im;
    c_ytmp_re_tmp = b_y_data[hszCostab - 1].re;
    ytmp_data[hszCostab - 180].re =
        ytmp_re_tmp * c_ytmp_re_tmp + sintab_tmp * b_ytmp_re_tmp;
    ytmp_data[hszCostab - 180].im =
        ytmp_re_tmp * b_ytmp_re_tmp - sintab_tmp * c_ytmp_re_tmp;
  }
  hcostab_tmp = y->size[0];
  y->size[0] = 360;
  emxEnsureCapacity_creal_T(y, hcostab_tmp);
  b_y_data = y->data;
  for (hcostab_tmp = 0; hcostab_tmp < 360; hcostab_tmp++) {
    b_y_data[hcostab_tmp] = y_data[hcostab_tmp];
  }
  for (i = 0; i < 180; i++) {
    double d_ytmp_re_tmp;
    double e_ytmp_re_tmp;
    double ytmp_im_tmp;
    hcostab_tmp = wrapIndex_data[i];
    costab_tmp = ytmp_data[i].re;
    sintab_tmp = reconVar1_data[i].im;
    c_ytmp_re_tmp = ytmp_data[i].im;
    ytmp_re_tmp = reconVar1_data[i].re;
    b_ytmp_re_tmp = ytmp_data[hcostab_tmp - 1].re;
    ytmp_im_tmp = -ytmp_data[hcostab_tmp - 1].im;
    d_ytmp_re_tmp = reconVar2_data[i].im;
    e_ytmp_re_tmp = reconVar2_data[i].re;
    b_y_data[i].re =
        0.5 * ((costab_tmp * ytmp_re_tmp - c_ytmp_re_tmp * sintab_tmp) +
               (b_ytmp_re_tmp * e_ytmp_re_tmp - ytmp_im_tmp * d_ytmp_re_tmp));
    b_y_data[i].im =
        0.5 * ((costab_tmp * sintab_tmp + c_ytmp_re_tmp * ytmp_re_tmp) +
               (b_ytmp_re_tmp * d_ytmp_re_tmp + ytmp_im_tmp * e_ytmp_re_tmp));
    b_y_data[i + 180].re =
        0.5 * ((costab_tmp * e_ytmp_re_tmp - c_ytmp_re_tmp * d_ytmp_re_tmp) +
               (b_ytmp_re_tmp * ytmp_re_tmp - ytmp_im_tmp * sintab_tmp));
    b_y_data[i + 180].im =
        0.5 * ((costab_tmp * d_ytmp_re_tmp + c_ytmp_re_tmp * e_ytmp_re_tmp) +
               (b_ytmp_re_tmp * sintab_tmp + ytmp_im_tmp * ytmp_re_tmp));
  }
  emxFree_int32_T(&wrapIndex);
  y_size = 360;
  for (hcostab_tmp = 0; hcostab_tmp < 360; hcostab_tmp++) {
    y_data[hcostab_tmp] = b_y_data[hcostab_tmp];
  }
  emxFree_creal_T(&y);
  return y_size;
}

static void f_FFTImplementationCallback_r2b(const emxArray_creal_T *x,
                                            int xoffInit, int unsigned_nRows,
                                            const emxArray_real_T *costab,
                                            const emxArray_real_T *sintab,
                                            emxArray_creal_T *y)
{
  const creal_T *x_data;
  creal_T *y_data;
  const double *costab_data;
  const double *sintab_data;
  double temp_im;
  double temp_re;
  double temp_re_tmp;
  double twid_re;
  int i;
  int iDelta;
  int iDelta2;
  int iheight;
  int ihi;
  int iy;
  int j;
  int ju;
  int k;
  int nRowsD2;
  sintab_data = sintab->data;
  costab_data = costab->data;
  x_data = x->data;
  iy = y->size[0];
  y->size[0] = unsigned_nRows;
  emxEnsureCapacity_creal_T(y, iy);
  y_data = y->data;
  if (unsigned_nRows > x->size[0]) {
    iy = y->size[0];
    y->size[0] = unsigned_nRows;
    emxEnsureCapacity_creal_T(y, iy);
    y_data = y->data;
    for (iy = 0; iy < unsigned_nRows; iy++) {
      y_data[iy].re = 0.0;
      y_data[iy].im = 0.0;
    }
  }
  j = x->size[0];
  if (j > unsigned_nRows) {
    j = unsigned_nRows;
  }
  ihi = unsigned_nRows - 2;
  nRowsD2 = unsigned_nRows / 2;
  k = nRowsD2 / 2;
  iy = 0;
  ju = 0;
  for (i = 0; i <= j - 2; i++) {
    bool tst;
    y_data[iy] = x_data[xoffInit + i];
    iy = unsigned_nRows;
    tst = true;
    while (tst) {
      iy >>= 1;
      ju ^= iy;
      tst = ((ju & iy) == 0);
    }
    iy = ju;
  }
  if (j - 2 < 0) {
    j = xoffInit;
  } else {
    j = (xoffInit + j) - 1;
  }
  y_data[iy] = x_data[j];
  if (unsigned_nRows > 1) {
    for (i = 0; i <= ihi; i += 2) {
      temp_re_tmp = y_data[i + 1].re;
      temp_im = y_data[i + 1].im;
      temp_re = y_data[i].re;
      twid_re = y_data[i].im;
      y_data[i + 1].re = temp_re - temp_re_tmp;
      y_data[i + 1].im = twid_re - temp_im;
      y_data[i].re = temp_re + temp_re_tmp;
      y_data[i].im = twid_re + temp_im;
    }
  }
  iDelta = 2;
  iDelta2 = 4;
  iheight = ((k - 1) << 2) + 1;
  while (k > 0) {
    for (i = 0; i < iheight; i += iDelta2) {
      iy = i + iDelta;
      temp_re = y_data[iy].re;
      temp_im = y_data[iy].im;
      y_data[iy].re = y_data[i].re - temp_re;
      y_data[iy].im = y_data[i].im - temp_im;
      y_data[i].re += temp_re;
      y_data[i].im += temp_im;
    }
    iy = 1;
    for (j = k; j < nRowsD2; j += k) {
      double twid_im;
      twid_re = costab_data[j];
      twid_im = sintab_data[j];
      i = iy;
      ihi = iy + iheight;
      while (i < ihi) {
        ju = i + iDelta;
        temp_re_tmp = y_data[ju].im;
        temp_im = y_data[ju].re;
        temp_re = twid_re * temp_im - twid_im * temp_re_tmp;
        temp_im = twid_re * temp_re_tmp + twid_im * temp_im;
        y_data[ju].re = y_data[i].re - temp_re;
        y_data[ju].im = y_data[i].im - temp_im;
        y_data[i].re += temp_re;
        y_data[i].im += temp_im;
        i += iDelta2;
      }
      iy++;
    }
    k /= 2;
    iDelta = iDelta2;
    iDelta2 += iDelta2;
    iheight -= iDelta;
  }
}

void c_FFTImplementationCallback_dob(const emxArray_real_T *x, int n2blue,
                                     int nfft, const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     const emxArray_real_T *sintabinv,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *b_fv;
  emxArray_creal_T *fv;
  emxArray_creal_T *r1;
  emxArray_creal_T *wwc;
  creal_T *b_fv_data;
  creal_T *fv_data;
  creal_T *r;
  creal_T *wwc_data;
  creal_T *y_data;
  const double *x_data;
  double b_re_tmp;
  double c_re_tmp;
  double d_re_tmp;
  double nt_im;
  double re_tmp;
  int b_k;
  int b_y;
  int chan;
  int i;
  int i1;
  int k;
  int minNrowsNx;
  int nInt2;
  int nInt2m1;
  int nRows;
  int rt;
  int u0;
  int xoff;
  x_data = x->data;
  emxInit_creal_T(&wwc, 1);
  if ((nfft != 1) && ((nfft & 1) == 0)) {
    nRows = nfft / 2;
    nInt2m1 = (nRows + nRows) - 1;
    i = wwc->size[0];
    wwc->size[0] = nInt2m1;
    emxEnsureCapacity_creal_T(wwc, i);
    wwc_data = wwc->data;
    rt = 0;
    wwc_data[nRows - 1].re = 1.0;
    wwc_data[nRows - 1].im = 0.0;
    nInt2 = nRows << 1;
    for (k = 0; k <= nRows - 2; k++) {
      b_y = ((k + 1) << 1) - 1;
      if (nInt2 - rt <= b_y) {
        rt += b_y - nInt2;
      } else {
        rt += b_y;
      }
      nt_im = -3.1415926535897931 * (double)rt / (double)nRows;
      i = (nRows - k) - 2;
      wwc_data[i].re = cos(nt_im);
      wwc_data[i].im = -sin(nt_im);
    }
    i = nInt2m1 - 1;
    for (k = i; k >= nRows; k--) {
      wwc_data[k] = wwc_data[(nInt2m1 - k) - 1];
    }
  } else {
    nInt2m1 = (nfft + nfft) - 1;
    i = wwc->size[0];
    wwc->size[0] = nInt2m1;
    emxEnsureCapacity_creal_T(wwc, i);
    wwc_data = wwc->data;
    rt = 0;
    wwc_data[nfft - 1].re = 1.0;
    wwc_data[nfft - 1].im = 0.0;
    nInt2 = nfft << 1;
    for (k = 0; k <= nfft - 2; k++) {
      b_y = ((k + 1) << 1) - 1;
      if (nInt2 - rt <= b_y) {
        rt += b_y - nInt2;
      } else {
        rt += b_y;
      }
      nt_im = -3.1415926535897931 * (double)rt / (double)nfft;
      i = (nfft - k) - 2;
      wwc_data[i].re = cos(nt_im);
      wwc_data[i].im = -sin(nt_im);
    }
    i = nInt2m1 - 1;
    for (k = i; k >= nfft; k--) {
      wwc_data[k] = wwc_data[(nInt2m1 - k) - 1];
    }
  }
  nInt2m1 = x->size[0];
  i = y->size[0] * y->size[1] * y->size[2];
  y->size[0] = nfft;
  y->size[1] = x->size[1];
  y->size[2] = x->size[2];
  emxEnsureCapacity_creal_T(y, i);
  y_data = y->data;
  if (nfft > x->size[0]) {
    i = y->size[0] * y->size[1] * y->size[2];
    y->size[0] = nfft;
    y->size[1] = x->size[1];
    y->size[2] = x->size[2];
    emxEnsureCapacity_creal_T(y, i);
    y_data = y->data;
    b_y = nfft * x->size[1] * x->size[2];
    for (i = 0; i < b_y; i++) {
      y_data[i].re = 0.0;
      y_data[i].im = 0.0;
    }
  }
  b_y = x->size[1] * x->size[2] - 1;
#pragma omp parallel num_threads(omp_get_max_threads()) private(               \
    r, fv_data, b_fv_data, fv, b_fv, r1, xoff, i1, minNrowsNx, u0, b_k,        \
    re_tmp, b_re_tmp, c_re_tmp, d_re_tmp)
  {
    emxInit_creal_T(&fv, 1);
    emxInit_creal_T(&b_fv, 1);
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan <= b_y; chan++) {
      xoff = chan * nInt2m1;
      i1 = r1->size[0];
      r1->size[0] = nfft;
      emxEnsureCapacity_creal_T(r1, i1);
      r = r1->data;
      if (nfft > x->size[0]) {
        i1 = r1->size[0];
        r1->size[0] = nfft;
        emxEnsureCapacity_creal_T(r1, i1);
        r = r1->data;
        for (i1 = 0; i1 < nfft; i1++) {
          r[i1].re = 0.0;
          r[i1].im = 0.0;
        }
      }
      if ((n2blue != 1) && ((nfft & 1) == 0)) {
        d_FFTImplementationCallback_doH(x, xoff, r1, x->size[0], nfft, n2blue,
                                        wwc, costab, sintab, costab, sintabinv);
        r = r1->data;
      } else {
        minNrowsNx = x->size[0];
        if (nfft <= minNrowsNx) {
          minNrowsNx = nfft;
        }
        for (b_k = 0; b_k < minNrowsNx; b_k++) {
          u0 = (nfft + b_k) - 1;
          re_tmp = x_data[xoff + b_k];
          r[b_k].re = wwc_data[u0].re * re_tmp;
          r[b_k].im = wwc_data[u0].im * -re_tmp;
        }
        i1 = minNrowsNx + 1;
        for (b_k = i1; b_k <= nfft; b_k++) {
          r[b_k - 1].re = 0.0;
          r[b_k - 1].im = 0.0;
        }
        d_FFTImplementationCallback_r2b(r1, n2blue, costab, sintab, b_fv);
        fv_data = b_fv->data;
        d_FFTImplementationCallback_r2b(wwc, n2blue, costab, sintab, fv);
        i1 = fv->size[0];
        fv->size[0] = b_fv->size[0];
        emxEnsureCapacity_creal_T(fv, i1);
        b_fv_data = fv->data;
        u0 = b_fv->size[0];
        for (i1 = 0; i1 < u0; i1++) {
          re_tmp = fv_data[i1].re;
          b_re_tmp = b_fv_data[i1].im;
          c_re_tmp = fv_data[i1].im;
          d_re_tmp = b_fv_data[i1].re;
          b_fv_data[i1].re = re_tmp * d_re_tmp - c_re_tmp * b_re_tmp;
          b_fv_data[i1].im = re_tmp * b_re_tmp + c_re_tmp * d_re_tmp;
        }
        d_FFTImplementationCallback_r2b(fv, n2blue, costab, sintabinv, b_fv);
        fv_data = b_fv->data;
        if (b_fv->size[0] > 1) {
          re_tmp = 1.0 / (double)b_fv->size[0];
          u0 = b_fv->size[0];
          for (i1 = 0; i1 < u0; i1++) {
            fv_data[i1].re *= re_tmp;
            fv_data[i1].im *= re_tmp;
          }
        }
        i1 = wwc->size[0];
        for (b_k = nfft; b_k <= i1; b_k++) {
          re_tmp = wwc_data[b_k - 1].re;
          b_re_tmp = fv_data[b_k - 1].im;
          c_re_tmp = wwc_data[b_k - 1].im;
          d_re_tmp = fv_data[b_k - 1].re;
          u0 = b_k - nfft;
          r[u0].re = re_tmp * d_re_tmp + c_re_tmp * b_re_tmp;
          r[u0].im = re_tmp * b_re_tmp - c_re_tmp * d_re_tmp;
        }
      }
      minNrowsNx = y->size[0];
      u0 = y->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        y_data[i1 + minNrowsNx * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
    emxFree_creal_T(&b_fv);
    emxFree_creal_T(&fv);
  }
  emxFree_creal_T(&wwc);
}

void c_FFTImplementationCallback_gen(int nRows, bool useRadix2,
                                     emxArray_real_T *costab,
                                     emxArray_real_T *sintab,
                                     emxArray_real_T *sintabinv)
{
  emxArray_real_T *costab1q;
  double e;
  double *costab1q_data;
  double *costab_data;
  double *sintab_data;
  double *sintabinv_data;
  int i;
  int k;
  int n;
  int nd2;
  e = 6.2831853071795862 / (double)nRows;
  n = nRows / 2 / 2;
  emxInit_real_T(&costab1q, 2);
  i = costab1q->size[0] * costab1q->size[1];
  costab1q->size[0] = 1;
  costab1q->size[1] = n + 1;
  emxEnsureCapacity_real_T(costab1q, i);
  costab1q_data = costab1q->data;
  costab1q_data[0] = 1.0;
  nd2 = (int)((unsigned int)n >> 1) - 1;
  for (k = 0; k <= nd2; k++) {
    costab1q_data[k + 1] = cos(e * ((double)k + 1.0));
  }
  i = nd2 + 2;
  nd2 = n - 1;
  for (k = i; k <= nd2; k++) {
    costab1q_data[k] = sin(e * (double)(n - k));
  }
  costab1q_data[n] = 0.0;
  if (!useRadix2) {
    n = costab1q->size[1] - 1;
    nd2 = (costab1q->size[1] - 1) << 1;
    i = costab->size[0] * costab->size[1];
    costab->size[0] = 1;
    costab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(costab, i);
    costab_data = costab->data;
    i = sintab->size[0] * sintab->size[1];
    sintab->size[0] = 1;
    sintab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(sintab, i);
    sintab_data = sintab->data;
    costab_data[0] = 1.0;
    sintab_data[0] = 0.0;
    i = sintabinv->size[0] * sintabinv->size[1];
    sintabinv->size[0] = 1;
    sintabinv->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(sintabinv, i);
    sintabinv_data = sintabinv->data;
    for (k = 0; k < n; k++) {
      sintabinv_data[k + 1] = costab1q_data[(n - k) - 1];
    }
    i = costab1q->size[1];
    for (k = i; k <= nd2; k++) {
      sintabinv_data[k] = costab1q_data[k - n];
    }
    for (k = 0; k < n; k++) {
      costab_data[k + 1] = costab1q_data[k + 1];
      sintab_data[k + 1] = -costab1q_data[(n - k) - 1];
    }
    i = costab1q->size[1];
    for (k = i; k <= nd2; k++) {
      costab_data[k] = -costab1q_data[nd2 - k];
      sintab_data[k] = -costab1q_data[k - n];
    }
  } else {
    n = costab1q->size[1] - 1;
    nd2 = (costab1q->size[1] - 1) << 1;
    i = costab->size[0] * costab->size[1];
    costab->size[0] = 1;
    costab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(costab, i);
    costab_data = costab->data;
    i = sintab->size[0] * sintab->size[1];
    sintab->size[0] = 1;
    sintab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(sintab, i);
    sintab_data = sintab->data;
    costab_data[0] = 1.0;
    sintab_data[0] = 0.0;
    for (k = 0; k < n; k++) {
      costab_data[k + 1] = costab1q_data[k + 1];
      sintab_data[k + 1] = -costab1q_data[(n - k) - 1];
    }
    i = costab1q->size[1];
    for (k = i; k <= nd2; k++) {
      costab_data[k] = -costab1q_data[nd2 - k];
      sintab_data[k] = -costab1q_data[k - n];
    }
    sintabinv->size[0] = 1;
    sintabinv->size[1] = 0;
  }
  emxFree_real_T(&costab1q);
}

int c_FFTImplementationCallback_get(int nfft, bool useRadix2, int *nRows)
{
  int n2blue;
  n2blue = 1;
  if (useRadix2) {
    *nRows = nfft;
  } else {
    if (nfft > 0) {
      int n;
      int pmax;
      n = (nfft + nfft) - 1;
      pmax = 31;
      if (n <= 1) {
        pmax = 0;
      } else {
        int pmin;
        bool exitg1;
        pmin = 0;
        exitg1 = false;
        while ((!exitg1) && (pmax - pmin > 1)) {
          int k;
          int pow2p;
          k = (pmin + pmax) >> 1;
          pow2p = 1 << k;
          if (pow2p == n) {
            pmax = k;
            exitg1 = true;
          } else if (pow2p > n) {
            pmax = k;
          } else {
            pmin = k;
          }
        }
      }
      n2blue = 1 << pmax;
    }
    *nRows = n2blue;
  }
  return n2blue;
}

void c_FFTImplementationCallback_r2b(const emxArray_real_T *x, int n1_unsigned,
                                     const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *r1;
  creal_T *r;
  creal_T *y_data;
  const double *x_data;
  int b_loop_ub;
  int chan;
  int i;
  int i1;
  int loop_ub;
  int nrows;
  int xoff;
  x_data = x->data;
  nrows = x->size[0];
  i = y->size[0] * y->size[1] * y->size[2];
  y->size[0] = n1_unsigned;
  y->size[1] = x->size[1];
  y->size[2] = x->size[2];
  emxEnsureCapacity_creal_T(y, i);
  y_data = y->data;
  if (n1_unsigned > x->size[0]) {
    i = y->size[0] * y->size[1] * y->size[2];
    y->size[0] = n1_unsigned;
    y->size[1] = x->size[1];
    y->size[2] = x->size[2];
    emxEnsureCapacity_creal_T(y, i);
    y_data = y->data;
    loop_ub = n1_unsigned * x->size[1] * x->size[2];
    for (i = 0; i < loop_ub; i++) {
      y_data[i].re = 0.0;
      y_data[i].im = 0.0;
    }
  }
  loop_ub = x->size[1] * x->size[2] - 1;
#pragma omp parallel num_threads(omp_get_max_threads()) private(r, r1, xoff,   \
                                                                i1, b_loop_ub)
  {
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan <= loop_ub; chan++) {
      xoff = chan * nrows;
      i1 = r1->size[0];
      r1->size[0] = n1_unsigned;
      emxEnsureCapacity_creal_T(r1, i1);
      r = r1->data;
      if (n1_unsigned > x->size[0]) {
        i1 = r1->size[0];
        r1->size[0] = n1_unsigned;
        emxEnsureCapacity_creal_T(r1, i1);
        r = r1->data;
        for (i1 = 0; i1 < n1_unsigned; i1++) {
          r[i1].re = 0.0;
          r[i1].im = 0.0;
        }
      }
      if (n1_unsigned != 1) {
        c_FFTImplementationCallback_doH(x, xoff, r1, n1_unsigned, costab,
                                        sintab);
        r = r1->data;
      } else {
        r[0].re = x_data[xoff];
        r[0].im = 0.0;
      }
      xoff = y->size[0];
      b_loop_ub = y->size[0];
      for (i1 = 0; i1 < b_loop_ub; i1++) {
        y_data[i1 + xoff * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
  }
}

void d_FFTImplementationCallback_dob(const emxArray_creal_T *x, int n2blue,
                                     int nfft, const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     const emxArray_real_T *sintabinv,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *b_fv;
  emxArray_creal_T *fv;
  emxArray_creal_T *r1;
  emxArray_creal_T *wwc;
  const creal_T *x_data;
  creal_T *b_fv_data;
  creal_T *fv_data;
  creal_T *r;
  creal_T *wwc_data;
  creal_T *y_data;
  double a_im;
  double a_re;
  double b_re_tmp;
  double nt_im;
  double re_tmp;
  int b_k;
  int b_y;
  int chan;
  int i;
  int i1;
  int k;
  int minNrowsNx;
  int nInt2;
  int nInt2m1;
  int rt;
  int u0;
  int xoff;
  x_data = x->data;
  nInt2m1 = (nfft + nfft) - 1;
  emxInit_creal_T(&wwc, 1);
  i = wwc->size[0];
  wwc->size[0] = nInt2m1;
  emxEnsureCapacity_creal_T(wwc, i);
  wwc_data = wwc->data;
  rt = 0;
  wwc_data[nfft - 1].re = 1.0;
  wwc_data[nfft - 1].im = 0.0;
  nInt2 = nfft << 1;
  for (k = 0; k <= nfft - 2; k++) {
    b_y = ((k + 1) << 1) - 1;
    if (nInt2 - rt <= b_y) {
      rt += b_y - nInt2;
    } else {
      rt += b_y;
    }
    nt_im = -3.1415926535897931 * (double)rt / (double)nfft;
    i = (nfft - k) - 2;
    wwc_data[i].re = cos(nt_im);
    wwc_data[i].im = -sin(nt_im);
  }
  i = nInt2m1 - 1;
  for (k = i; k >= nfft; k--) {
    wwc_data[k] = wwc_data[(nInt2m1 - k) - 1];
  }
  nInt2m1 = x->size[0];
  i = y->size[0] * y->size[1] * y->size[2];
  y->size[0] = nfft;
  y->size[1] = x->size[1];
  y->size[2] = x->size[2];
  emxEnsureCapacity_creal_T(y, i);
  y_data = y->data;
  if (nfft > x->size[0]) {
    i = y->size[0] * y->size[1] * y->size[2];
    y->size[0] = nfft;
    y->size[1] = x->size[1];
    y->size[2] = x->size[2];
    emxEnsureCapacity_creal_T(y, i);
    y_data = y->data;
    b_y = nfft * x->size[1] * x->size[2];
    for (i = 0; i < b_y; i++) {
      y_data[i].re = 0.0;
      y_data[i].im = 0.0;
    }
  }
  b_y = x->size[1] * x->size[2] - 1;
#pragma omp parallel num_threads(omp_get_max_threads()) private(               \
    r, fv_data, b_fv_data, fv, b_fv, r1, xoff, i1, minNrowsNx, b_k, u0, a_re,  \
    a_im, re_tmp, b_re_tmp)
  {
    emxInit_creal_T(&fv, 1);
    emxInit_creal_T(&b_fv, 1);
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan <= b_y; chan++) {
      xoff = chan * nInt2m1;
      i1 = r1->size[0];
      r1->size[0] = nfft;
      emxEnsureCapacity_creal_T(r1, i1);
      r = r1->data;
      if (nfft > x->size[0]) {
        i1 = r1->size[0];
        r1->size[0] = nfft;
        emxEnsureCapacity_creal_T(r1, i1);
        r = r1->data;
        for (i1 = 0; i1 < nfft; i1++) {
          r[i1].re = 0.0;
          r[i1].im = 0.0;
        }
      }
      minNrowsNx = x->size[0];
      if (nfft <= minNrowsNx) {
        minNrowsNx = nfft;
      }
      for (b_k = 0; b_k < minNrowsNx; b_k++) {
        u0 = (nfft + b_k) - 1;
        a_re = wwc_data[u0].re;
        a_im = wwc_data[u0].im;
        i1 = xoff + b_k;
        re_tmp = x_data[i1].im;
        b_re_tmp = x_data[i1].re;
        r[b_k].re = a_re * b_re_tmp + a_im * re_tmp;
        r[b_k].im = a_re * re_tmp - a_im * b_re_tmp;
      }
      i1 = minNrowsNx + 1;
      for (b_k = i1; b_k <= nfft; b_k++) {
        r[b_k - 1].re = 0.0;
        r[b_k - 1].im = 0.0;
      }
      d_FFTImplementationCallback_r2b(r1, n2blue, costab, sintab, b_fv);
      fv_data = b_fv->data;
      d_FFTImplementationCallback_r2b(wwc, n2blue, costab, sintab, fv);
      i1 = fv->size[0];
      fv->size[0] = b_fv->size[0];
      emxEnsureCapacity_creal_T(fv, i1);
      b_fv_data = fv->data;
      u0 = b_fv->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        a_re = fv_data[i1].re;
        a_im = b_fv_data[i1].im;
        re_tmp = fv_data[i1].im;
        b_re_tmp = b_fv_data[i1].re;
        b_fv_data[i1].re = a_re * b_re_tmp - re_tmp * a_im;
        b_fv_data[i1].im = a_re * a_im + re_tmp * b_re_tmp;
      }
      d_FFTImplementationCallback_r2b(fv, n2blue, costab, sintabinv, b_fv);
      fv_data = b_fv->data;
      if (b_fv->size[0] > 1) {
        a_re = 1.0 / (double)b_fv->size[0];
        u0 = b_fv->size[0];
        for (i1 = 0; i1 < u0; i1++) {
          fv_data[i1].re *= a_re;
          fv_data[i1].im *= a_re;
        }
      }
      i1 = wwc->size[0];
      for (b_k = nfft; b_k <= i1; b_k++) {
        re_tmp = wwc_data[b_k - 1].re;
        b_re_tmp = fv_data[b_k - 1].im;
        a_re = wwc_data[b_k - 1].im;
        a_im = fv_data[b_k - 1].re;
        u0 = b_k - nfft;
        r[u0].re = re_tmp * a_im + a_re * b_re_tmp;
        r[u0].im = re_tmp * b_re_tmp - a_re * a_im;
      }
      xoff = y->size[0];
      u0 = y->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        y_data[i1 + xoff * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
    emxFree_creal_T(&b_fv);
    emxFree_creal_T(&fv);
  }
  emxFree_creal_T(&wwc);
}

void d_FFTImplementationCallback_gen(int nRows, bool useRadix2,
                                     emxArray_real_T *costab,
                                     emxArray_real_T *sintab,
                                     emxArray_real_T *sintabinv)
{
  emxArray_real_T *costab1q;
  double e;
  double *costab1q_data;
  double *costab_data;
  double *sintab_data;
  double *sintabinv_data;
  int i;
  int k;
  int n;
  int nd2;
  e = 6.2831853071795862 / (double)nRows;
  n = nRows / 2 / 2;
  emxInit_real_T(&costab1q, 2);
  i = costab1q->size[0] * costab1q->size[1];
  costab1q->size[0] = 1;
  costab1q->size[1] = n + 1;
  emxEnsureCapacity_real_T(costab1q, i);
  costab1q_data = costab1q->data;
  costab1q_data[0] = 1.0;
  nd2 = (int)((unsigned int)n >> 1) - 1;
  for (k = 0; k <= nd2; k++) {
    costab1q_data[k + 1] = cos(e * ((double)k + 1.0));
  }
  i = nd2 + 2;
  nd2 = n - 1;
  for (k = i; k <= nd2; k++) {
    costab1q_data[k] = sin(e * (double)(n - k));
  }
  costab1q_data[n] = 0.0;
  if (!useRadix2) {
    n = costab1q->size[1] - 1;
    nd2 = (costab1q->size[1] - 1) << 1;
    i = costab->size[0] * costab->size[1];
    costab->size[0] = 1;
    costab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(costab, i);
    costab_data = costab->data;
    i = sintab->size[0] * sintab->size[1];
    sintab->size[0] = 1;
    sintab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(sintab, i);
    sintab_data = sintab->data;
    costab_data[0] = 1.0;
    sintab_data[0] = 0.0;
    i = sintabinv->size[0] * sintabinv->size[1];
    sintabinv->size[0] = 1;
    sintabinv->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(sintabinv, i);
    sintabinv_data = sintabinv->data;
    for (k = 0; k < n; k++) {
      sintabinv_data[k + 1] = costab1q_data[(n - k) - 1];
    }
    i = costab1q->size[1];
    for (k = i; k <= nd2; k++) {
      sintabinv_data[k] = costab1q_data[k - n];
    }
    for (k = 0; k < n; k++) {
      costab_data[k + 1] = costab1q_data[k + 1];
      sintab_data[k + 1] = -costab1q_data[(n - k) - 1];
    }
    i = costab1q->size[1];
    for (k = i; k <= nd2; k++) {
      costab_data[k] = -costab1q_data[nd2 - k];
      sintab_data[k] = -costab1q_data[k - n];
    }
  } else {
    n = costab1q->size[1] - 1;
    nd2 = (costab1q->size[1] - 1) << 1;
    i = costab->size[0] * costab->size[1];
    costab->size[0] = 1;
    costab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(costab, i);
    costab_data = costab->data;
    i = sintab->size[0] * sintab->size[1];
    sintab->size[0] = 1;
    sintab->size[1] = nd2 + 1;
    emxEnsureCapacity_real_T(sintab, i);
    sintab_data = sintab->data;
    costab_data[0] = 1.0;
    sintab_data[0] = 0.0;
    for (k = 0; k < n; k++) {
      costab_data[k + 1] = costab1q_data[k + 1];
      sintab_data[k + 1] = costab1q_data[(n - k) - 1];
    }
    i = costab1q->size[1];
    for (k = i; k <= nd2; k++) {
      costab_data[k] = -costab1q_data[nd2 - k];
      sintab_data[k] = costab1q_data[k - n];
    }
    sintabinv->size[0] = 1;
    sintabinv->size[1] = 0;
  }
  emxFree_real_T(&costab1q);
}

void e_FFTImplementationCallback_dob(const emxArray_creal_T *x, int n2blue,
                                     int nfft, const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     const emxArray_real_T *sintabinv,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *b_fv;
  emxArray_creal_T *fv;
  emxArray_creal_T *r1;
  emxArray_creal_T *wwc;
  emxArray_cuint8_T *c_y;
  const creal_T *x_data;
  creal_T *b_fv_data;
  creal_T *b_y_data;
  creal_T *fv_data;
  creal_T *r;
  creal_T *wwc_data;
  cuint8_T *y_data;
  double a_im;
  double a_re;
  double b_re_tmp;
  double nt_im;
  double re_tmp;
  int b_k;
  int b_y;
  int chan;
  int i;
  int i1;
  int k;
  int minNrowsNx;
  int nInt2;
  int nInt2m1;
  int rt;
  int u0;
  int xoff;
  x_data = x->data;
  nInt2m1 = (nfft + nfft) - 1;
  emxInit_creal_T(&wwc, 1);
  i = wwc->size[0];
  wwc->size[0] = nInt2m1;
  emxEnsureCapacity_creal_T(wwc, i);
  wwc_data = wwc->data;
  rt = 0;
  wwc_data[nfft - 1].re = 1.0;
  wwc_data[nfft - 1].im = 0.0;
  nInt2 = nfft << 1;
  for (k = 0; k <= nfft - 2; k++) {
    b_y = ((k + 1) << 1) - 1;
    if (nInt2 - rt <= b_y) {
      rt += b_y - nInt2;
    } else {
      rt += b_y;
    }
    nt_im = -3.1415926535897931 * (double)rt / (double)nfft;
    i = (nfft - k) - 2;
    wwc_data[i].re = cos(nt_im);
    wwc_data[i].im = -sin(nt_im);
  }
  i = nInt2m1 - 1;
  for (k = i; k >= nfft; k--) {
    wwc_data[k] = wwc_data[(nInt2m1 - k) - 1];
  }
  nInt2m1 = x->size[0];
  emxInit_cuint8_T(&c_y);
  i = c_y->size[0] * c_y->size[1];
  c_y->size[0] = nfft;
  c_y->size[1] = 360;
  emxEnsureCapacity_cuint8_T(c_y, i);
  y_data = c_y->data;
  if (nfft > x->size[0]) {
    i = c_y->size[0] * c_y->size[1];
    c_y->size[0] = nfft;
    c_y->size[1] = 360;
    emxEnsureCapacity_cuint8_T(c_y, i);
    y_data = c_y->data;
    b_y = nfft * 360;
    for (i = 0; i < b_y; i++) {
      y_data[i].re = 0U;
      y_data[i].im = 0U;
    }
  }
  i = y->size[0] * y->size[1];
  y->size[0] = c_y->size[0];
  y->size[1] = 360;
  emxEnsureCapacity_creal_T(y, i);
  b_y_data = y->data;
  b_y = c_y->size[0] * 360;
  for (i = 0; i < b_y; i++) {
    b_y_data[i].re = 0.0;
    b_y_data[i].im = y_data[i].im;
  }
  emxFree_cuint8_T(&c_y);
#pragma omp parallel num_threads(omp_get_max_threads()) private(               \
    r, fv_data, b_fv_data, fv, b_fv, r1, xoff, i1, minNrowsNx, b_k, u0, a_re,  \
    a_im, re_tmp, b_re_tmp)
  {
    emxInit_creal_T(&fv, 1);
    emxInit_creal_T(&b_fv, 1);
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan < 360; chan++) {
      xoff = chan * nInt2m1;
      i1 = r1->size[0];
      r1->size[0] = nfft;
      emxEnsureCapacity_creal_T(r1, i1);
      r = r1->data;
      if (nfft > x->size[0]) {
        i1 = r1->size[0];
        r1->size[0] = nfft;
        emxEnsureCapacity_creal_T(r1, i1);
        r = r1->data;
        for (i1 = 0; i1 < nfft; i1++) {
          r[i1].re = 0.0;
          r[i1].im = 0.0;
        }
      }
      minNrowsNx = x->size[0];
      if (nfft <= minNrowsNx) {
        minNrowsNx = nfft;
      }
      for (b_k = 0; b_k < minNrowsNx; b_k++) {
        u0 = (nfft + b_k) - 1;
        a_re = wwc_data[u0].re;
        a_im = wwc_data[u0].im;
        i1 = xoff + b_k;
        re_tmp = x_data[i1].im;
        b_re_tmp = x_data[i1].re;
        r[b_k].re = a_re * b_re_tmp + a_im * re_tmp;
        r[b_k].im = a_re * re_tmp - a_im * b_re_tmp;
      }
      i1 = minNrowsNx + 1;
      for (b_k = i1; b_k <= nfft; b_k++) {
        r[b_k - 1].re = 0.0;
        r[b_k - 1].im = 0.0;
      }
      d_FFTImplementationCallback_r2b(r1, n2blue, costab, sintab, b_fv);
      fv_data = b_fv->data;
      d_FFTImplementationCallback_r2b(wwc, n2blue, costab, sintab, fv);
      i1 = fv->size[0];
      fv->size[0] = b_fv->size[0];
      emxEnsureCapacity_creal_T(fv, i1);
      b_fv_data = fv->data;
      u0 = b_fv->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        a_re = fv_data[i1].re;
        a_im = b_fv_data[i1].im;
        re_tmp = fv_data[i1].im;
        b_re_tmp = b_fv_data[i1].re;
        b_fv_data[i1].re = a_re * b_re_tmp - re_tmp * a_im;
        b_fv_data[i1].im = a_re * a_im + re_tmp * b_re_tmp;
      }
      d_FFTImplementationCallback_r2b(fv, n2blue, costab, sintabinv, b_fv);
      fv_data = b_fv->data;
      if (b_fv->size[0] > 1) {
        a_re = 1.0 / (double)b_fv->size[0];
        u0 = b_fv->size[0];
        for (i1 = 0; i1 < u0; i1++) {
          fv_data[i1].re *= a_re;
          fv_data[i1].im *= a_re;
        }
      }
      i1 = wwc->size[0];
      for (b_k = nfft; b_k <= i1; b_k++) {
        re_tmp = wwc_data[b_k - 1].re;
        b_re_tmp = fv_data[b_k - 1].im;
        a_re = wwc_data[b_k - 1].im;
        a_im = fv_data[b_k - 1].re;
        u0 = b_k - nfft;
        r[u0].re = re_tmp * a_im + a_re * b_re_tmp;
        r[u0].im = re_tmp * b_re_tmp - a_re * a_im;
      }
      u0 = y->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        b_y_data[i1 + y->size[0] * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
    emxFree_creal_T(&b_fv);
    emxFree_creal_T(&fv);
  }
  emxFree_creal_T(&wwc);
}

void e_FFTImplementationCallback_r2b(const emxArray_creal_T *x, int n1_unsigned,
                                     const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *r1;
  creal_T *r;
  creal_T *y_data;
  int b_loop_ub;
  int chan;
  int i;
  int i1;
  int loop_ub;
  int nrows;
  int xoff;
  nrows = x->size[0];
  i = y->size[0] * y->size[1] * y->size[2];
  y->size[0] = n1_unsigned;
  y->size[1] = x->size[1];
  y->size[2] = x->size[2];
  emxEnsureCapacity_creal_T(y, i);
  y_data = y->data;
  if (n1_unsigned > x->size[0]) {
    i = y->size[0] * y->size[1] * y->size[2];
    y->size[0] = n1_unsigned;
    y->size[1] = x->size[1];
    y->size[2] = x->size[2];
    emxEnsureCapacity_creal_T(y, i);
    y_data = y->data;
    loop_ub = n1_unsigned * x->size[1] * x->size[2];
    for (i = 0; i < loop_ub; i++) {
      y_data[i].re = 0.0;
      y_data[i].im = 0.0;
    }
  }
  loop_ub = x->size[1] * x->size[2] - 1;
#pragma omp parallel num_threads(omp_get_max_threads()) private(r, r1, xoff,   \
                                                                b_loop_ub, i1)
  {
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan <= loop_ub; chan++) {
      xoff = chan * nrows;
      f_FFTImplementationCallback_r2b(x, xoff, n1_unsigned, costab, sintab, r1);
      r = r1->data;
      xoff = y->size[0];
      b_loop_ub = y->size[0];
      for (i1 = 0; i1 < b_loop_ub; i1++) {
        y_data[i1 + xoff * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
  }
}

void f_FFTImplementationCallback_dob(const emxArray_creal_T *x, int n2blue,
                                     int nfft, const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     const emxArray_real_T *sintabinv,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *b_fv;
  emxArray_creal_T *fv;
  emxArray_creal_T *r1;
  emxArray_creal_T *wwc;
  const creal_T *x_data;
  creal_T *b_fv_data;
  creal_T *fv_data;
  creal_T *r;
  creal_T *wwc_data;
  creal_T *y_data;
  double ar;
  double b_re_tmp;
  double denom_im;
  double denom_re;
  double nt_im;
  double re_tmp;
  int b_k;
  int b_y;
  int chan;
  int i;
  int i1;
  int k;
  int minNrowsNx;
  int nInt2;
  int nInt2m1;
  int rt;
  int u0;
  int xoff;
  x_data = x->data;
  nInt2m1 = (nfft + nfft) - 1;
  emxInit_creal_T(&wwc, 1);
  i = wwc->size[0];
  wwc->size[0] = nInt2m1;
  emxEnsureCapacity_creal_T(wwc, i);
  wwc_data = wwc->data;
  rt = 0;
  wwc_data[nfft - 1].re = 1.0;
  wwc_data[nfft - 1].im = 0.0;
  nInt2 = nfft << 1;
  for (k = 0; k <= nfft - 2; k++) {
    b_y = ((k + 1) << 1) - 1;
    if (nInt2 - rt <= b_y) {
      rt += b_y - nInt2;
    } else {
      rt += b_y;
    }
    nt_im = 3.1415926535897931 * (double)rt / (double)nfft;
    i = (nfft - k) - 2;
    wwc_data[i].re = cos(nt_im);
    wwc_data[i].im = -sin(nt_im);
  }
  i = nInt2m1 - 1;
  for (k = i; k >= nfft; k--) {
    wwc_data[k] = wwc_data[(nInt2m1 - k) - 1];
  }
  nInt2m1 = x->size[0];
  i = y->size[0] * y->size[1];
  y->size[0] = nfft;
  y->size[1] = x->size[1];
  emxEnsureCapacity_creal_T(y, i);
  y_data = y->data;
  if (nfft > x->size[0]) {
    i = y->size[0] * y->size[1];
    y->size[0] = nfft;
    y->size[1] = x->size[1];
    emxEnsureCapacity_creal_T(y, i);
    y_data = y->data;
    b_y = nfft * x->size[1];
    for (i = 0; i < b_y; i++) {
      y_data[i].re = 0.0;
      y_data[i].im = 0.0;
    }
  }
  b_y = x->size[1] - 1;
#pragma omp parallel num_threads(omp_get_max_threads()) private(               \
    r, fv_data, b_fv_data, fv, b_fv, r1, xoff, i1, minNrowsNx, b_k, u0,        \
    denom_re, denom_im, re_tmp, b_re_tmp, ar)
  {
    emxInit_creal_T(&fv, 1);
    emxInit_creal_T(&b_fv, 1);
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan <= b_y; chan++) {
      xoff = chan * nInt2m1;
      i1 = r1->size[0];
      r1->size[0] = nfft;
      emxEnsureCapacity_creal_T(r1, i1);
      r = r1->data;
      if (nfft > x->size[0]) {
        i1 = r1->size[0];
        r1->size[0] = nfft;
        emxEnsureCapacity_creal_T(r1, i1);
        r = r1->data;
        for (i1 = 0; i1 < nfft; i1++) {
          r[i1].re = 0.0;
          r[i1].im = 0.0;
        }
      }
      minNrowsNx = x->size[0];
      if (nfft <= minNrowsNx) {
        minNrowsNx = nfft;
      }
      for (b_k = 0; b_k < minNrowsNx; b_k++) {
        u0 = (nfft + b_k) - 1;
        denom_re = wwc_data[u0].re;
        denom_im = wwc_data[u0].im;
        i1 = xoff + b_k;
        re_tmp = x_data[i1].im;
        b_re_tmp = x_data[i1].re;
        r[b_k].re = denom_re * b_re_tmp + denom_im * re_tmp;
        r[b_k].im = denom_re * re_tmp - denom_im * b_re_tmp;
      }
      i1 = minNrowsNx + 1;
      for (b_k = i1; b_k <= nfft; b_k++) {
        r[b_k - 1].re = 0.0;
        r[b_k - 1].im = 0.0;
      }
      d_FFTImplementationCallback_r2b(r1, n2blue, costab, sintab, b_fv);
      fv_data = b_fv->data;
      d_FFTImplementationCallback_r2b(wwc, n2blue, costab, sintab, fv);
      i1 = fv->size[0];
      fv->size[0] = b_fv->size[0];
      emxEnsureCapacity_creal_T(fv, i1);
      b_fv_data = fv->data;
      u0 = b_fv->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        denom_re = fv_data[i1].re;
        denom_im = b_fv_data[i1].im;
        re_tmp = fv_data[i1].im;
        b_re_tmp = b_fv_data[i1].re;
        b_fv_data[i1].re = denom_re * b_re_tmp - re_tmp * denom_im;
        b_fv_data[i1].im = denom_re * denom_im + re_tmp * b_re_tmp;
      }
      d_FFTImplementationCallback_r2b(fv, n2blue, costab, sintabinv, b_fv);
      fv_data = b_fv->data;
      if (b_fv->size[0] > 1) {
        denom_re = 1.0 / (double)b_fv->size[0];
        u0 = b_fv->size[0];
        for (i1 = 0; i1 < u0; i1++) {
          fv_data[i1].re *= denom_re;
          fv_data[i1].im *= denom_re;
        }
      }
      i1 = wwc->size[0];
      for (b_k = nfft; b_k <= i1; b_k++) {
        denom_re = wwc_data[b_k - 1].re;
        denom_im = fv_data[b_k - 1].im;
        re_tmp = wwc_data[b_k - 1].im;
        b_re_tmp = fv_data[b_k - 1].re;
        ar = denom_re * b_re_tmp + re_tmp * denom_im;
        denom_re = denom_re * denom_im - re_tmp * b_re_tmp;
        if (denom_re == 0.0) {
          u0 = b_k - nfft;
          r[u0].re = ar / (double)nfft;
          r[u0].im = 0.0;
        } else if (ar == 0.0) {
          u0 = b_k - nfft;
          r[u0].re = 0.0;
          r[u0].im = denom_re / (double)nfft;
        } else {
          u0 = b_k - nfft;
          r[u0].re = ar / (double)nfft;
          r[u0].im = denom_re / (double)nfft;
        }
      }
      u0 = y->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        y_data[i1 + y->size[0] * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
    emxFree_creal_T(&b_fv);
    emxFree_creal_T(&fv);
  }
  emxFree_creal_T(&wwc);
}

void g_FFTImplementationCallback_dob(const emxArray_creal_T *x, int n2blue,
                                     int nfft, const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     const emxArray_real_T *sintabinv,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *b_fv;
  emxArray_creal_T *fv;
  emxArray_creal_T *r1;
  emxArray_creal_T *wwc;
  const creal_T *x_data;
  creal_T *b_fv_data;
  creal_T *fv_data;
  creal_T *r;
  creal_T *wwc_data;
  creal_T *y_data;
  double ar;
  double b_re_tmp;
  double denom_im;
  double denom_re;
  double nt_im;
  double re_tmp;
  int b_k;
  int b_y;
  int chan;
  int i;
  int i1;
  int k;
  int minNrowsNx;
  int nInt2;
  int nInt2m1;
  int rt;
  int u0;
  int xoff;
  x_data = x->data;
  nInt2m1 = (nfft + nfft) - 1;
  emxInit_creal_T(&wwc, 1);
  i = wwc->size[0];
  wwc->size[0] = nInt2m1;
  emxEnsureCapacity_creal_T(wwc, i);
  wwc_data = wwc->data;
  rt = 0;
  wwc_data[nfft - 1].re = 1.0;
  wwc_data[nfft - 1].im = 0.0;
  nInt2 = nfft << 1;
  for (k = 0; k <= nfft - 2; k++) {
    b_y = ((k + 1) << 1) - 1;
    if (nInt2 - rt <= b_y) {
      rt += b_y - nInt2;
    } else {
      rt += b_y;
    }
    nt_im = 3.1415926535897931 * (double)rt / (double)nfft;
    i = (nfft - k) - 2;
    wwc_data[i].re = cos(nt_im);
    wwc_data[i].im = -sin(nt_im);
  }
  i = nInt2m1 - 1;
  for (k = i; k >= nfft; k--) {
    wwc_data[k] = wwc_data[(nInt2m1 - k) - 1];
  }
  nInt2m1 = x->size[0];
  i = y->size[0] * y->size[1] * y->size[2];
  y->size[0] = nfft;
  y->size[1] = x->size[1];
  y->size[2] = x->size[2];
  emxEnsureCapacity_creal_T(y, i);
  y_data = y->data;
  if (nfft > x->size[0]) {
    i = y->size[0] * y->size[1] * y->size[2];
    y->size[0] = nfft;
    y->size[1] = x->size[1];
    y->size[2] = x->size[2];
    emxEnsureCapacity_creal_T(y, i);
    y_data = y->data;
    b_y = nfft * x->size[1] * x->size[2];
    for (i = 0; i < b_y; i++) {
      y_data[i].re = 0.0;
      y_data[i].im = 0.0;
    }
  }
  b_y = x->size[1] * x->size[2] - 1;
#pragma omp parallel num_threads(omp_get_max_threads()) private(               \
    r, fv_data, b_fv_data, fv, b_fv, r1, xoff, i1, minNrowsNx, b_k, u0,        \
    denom_re, denom_im, re_tmp, b_re_tmp, ar)
  {
    emxInit_creal_T(&fv, 1);
    emxInit_creal_T(&b_fv, 1);
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan <= b_y; chan++) {
      xoff = chan * nInt2m1;
      i1 = r1->size[0];
      r1->size[0] = nfft;
      emxEnsureCapacity_creal_T(r1, i1);
      r = r1->data;
      if (nfft > x->size[0]) {
        i1 = r1->size[0];
        r1->size[0] = nfft;
        emxEnsureCapacity_creal_T(r1, i1);
        r = r1->data;
        for (i1 = 0; i1 < nfft; i1++) {
          r[i1].re = 0.0;
          r[i1].im = 0.0;
        }
      }
      minNrowsNx = x->size[0];
      if (nfft <= minNrowsNx) {
        minNrowsNx = nfft;
      }
      for (b_k = 0; b_k < minNrowsNx; b_k++) {
        u0 = (nfft + b_k) - 1;
        denom_re = wwc_data[u0].re;
        denom_im = wwc_data[u0].im;
        i1 = xoff + b_k;
        re_tmp = x_data[i1].im;
        b_re_tmp = x_data[i1].re;
        r[b_k].re = denom_re * b_re_tmp + denom_im * re_tmp;
        r[b_k].im = denom_re * re_tmp - denom_im * b_re_tmp;
      }
      i1 = minNrowsNx + 1;
      for (b_k = i1; b_k <= nfft; b_k++) {
        r[b_k - 1].re = 0.0;
        r[b_k - 1].im = 0.0;
      }
      d_FFTImplementationCallback_r2b(r1, n2blue, costab, sintab, b_fv);
      fv_data = b_fv->data;
      d_FFTImplementationCallback_r2b(wwc, n2blue, costab, sintab, fv);
      i1 = fv->size[0];
      fv->size[0] = b_fv->size[0];
      emxEnsureCapacity_creal_T(fv, i1);
      b_fv_data = fv->data;
      u0 = b_fv->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        denom_re = fv_data[i1].re;
        denom_im = b_fv_data[i1].im;
        re_tmp = fv_data[i1].im;
        b_re_tmp = b_fv_data[i1].re;
        b_fv_data[i1].re = denom_re * b_re_tmp - re_tmp * denom_im;
        b_fv_data[i1].im = denom_re * denom_im + re_tmp * b_re_tmp;
      }
      d_FFTImplementationCallback_r2b(fv, n2blue, costab, sintabinv, b_fv);
      fv_data = b_fv->data;
      if (b_fv->size[0] > 1) {
        denom_re = 1.0 / (double)b_fv->size[0];
        u0 = b_fv->size[0];
        for (i1 = 0; i1 < u0; i1++) {
          fv_data[i1].re *= denom_re;
          fv_data[i1].im *= denom_re;
        }
      }
      i1 = wwc->size[0];
      for (b_k = nfft; b_k <= i1; b_k++) {
        denom_re = wwc_data[b_k - 1].re;
        denom_im = fv_data[b_k - 1].im;
        re_tmp = wwc_data[b_k - 1].im;
        b_re_tmp = fv_data[b_k - 1].re;
        ar = denom_re * b_re_tmp + re_tmp * denom_im;
        denom_re = denom_re * denom_im - re_tmp * b_re_tmp;
        if (denom_re == 0.0) {
          u0 = b_k - nfft;
          r[u0].re = ar / (double)nfft;
          r[u0].im = 0.0;
        } else if (ar == 0.0) {
          u0 = b_k - nfft;
          r[u0].re = 0.0;
          r[u0].im = denom_re / (double)nfft;
        } else {
          u0 = b_k - nfft;
          r[u0].re = ar / (double)nfft;
          r[u0].im = denom_re / (double)nfft;
        }
      }
      xoff = y->size[0];
      u0 = y->size[0];
      for (i1 = 0; i1 < u0; i1++) {
        y_data[i1 + xoff * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
    emxFree_creal_T(&b_fv);
    emxFree_creal_T(&fv);
  }
  emxFree_creal_T(&wwc);
}

void g_FFTImplementationCallback_r2b(const emxArray_creal_T *x, int n1_unsigned,
                                     const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *r1;
  emxArray_cuint8_T *b_y;
  creal_T *b_y_data;
  creal_T *r;
  cuint8_T *y_data;
  int chan;
  int i;
  int i1;
  int loop_ub;
  int nrows;
  int xoff;
  nrows = x->size[0];
  emxInit_cuint8_T(&b_y);
  i = b_y->size[0] * b_y->size[1];
  b_y->size[0] = n1_unsigned;
  b_y->size[1] = 360;
  emxEnsureCapacity_cuint8_T(b_y, i);
  y_data = b_y->data;
  if (n1_unsigned > x->size[0]) {
    i = b_y->size[0] * b_y->size[1];
    b_y->size[0] = n1_unsigned;
    b_y->size[1] = 360;
    emxEnsureCapacity_cuint8_T(b_y, i);
    y_data = b_y->data;
    loop_ub = n1_unsigned * 360;
    for (i = 0; i < loop_ub; i++) {
      y_data[i].re = 0U;
      y_data[i].im = 0U;
    }
  }
  i = y->size[0] * y->size[1];
  y->size[0] = b_y->size[0];
  y->size[1] = 360;
  emxEnsureCapacity_creal_T(y, i);
  b_y_data = y->data;
  loop_ub = b_y->size[0] * 360;
  for (i = 0; i < loop_ub; i++) {
    b_y_data[i].re = 0.0;
    b_y_data[i].im = y_data[i].im;
  }
  emxFree_cuint8_T(&b_y);
#pragma omp parallel num_threads(omp_get_max_threads()) private(r, r1, xoff, i1)
  {
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan < 360; chan++) {
      xoff = chan * nrows;
      f_FFTImplementationCallback_r2b(x, xoff, n1_unsigned, costab, sintab, r1);
      r = r1->data;
      xoff = y->size[0];
      for (i1 = 0; i1 < xoff; i1++) {
        b_y_data[i1 + y->size[0] * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
  }
}

void h_FFTImplementationCallback_dob(const emxArray_real_T *x, int n2blue,
                                     const double costab_data[],
                                     const int costab_size[2],
                                     const double sintab_data[],
                                     const double sintabinv_data[],
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *wwc;
  creal_T wwc_data[719];
  creal_T tmp_data[360];
  creal_T *y_data;
  const double *x_data;
  double d;
  int b_k;
  int chan;
  int k;
  int rt;
  int xoff;
  x_data = x->data;
  emxInit_creal_T(&wwc, 1);
  rt = wwc->size[0];
  wwc->size[0] = 359;
  emxEnsureCapacity_creal_T(wwc, rt);
  y_data = wwc->data;
  rt = 0;
  y_data[179].re = 1.0;
  y_data[179].im = 0.0;
  for (k = 0; k < 179; k++) {
    double nt_im;
    int b_y;
    b_y = ((k + 1) << 1) - 1;
    if (360 - rt <= b_y) {
      rt = (b_y + rt) - 360;
    } else {
      rt += b_y;
    }
    nt_im = -3.1415926535897931 * (double)rt / 180.0;
    y_data[178 - k].re = cos(nt_im);
    y_data[178 - k].im = -sin(nt_im);
  }
  for (k = 178; k >= 0; k--) {
    y_data[k + 180] = y_data[178 - k];
  }
  for (rt = 0; rt < 359; rt++) {
    wwc_data[rt] = y_data[rt];
  }
  emxFree_creal_T(&wwc);
  rt = y->size[0] * y->size[1];
  y->size[0] = 360;
  y->size[1] = x->size[1];
  emxEnsureCapacity_creal_T(y, rt);
  y_data = y->data;
  rt = x->size[1] - 1;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
    xoff, tmp_data, b_k, d)

  for (chan = 0; chan <= rt; chan++) {
    xoff = chan * 360;
    if (n2blue != 1) {
      e_FFTImplementationCallback_doH(x, xoff, tmp_data, n2blue, wwc_data, 359,
                                      costab_data, costab_size, sintab_data,
                                      costab_data, sintabinv_data);
    } else {
      for (b_k = 0; b_k < 360; b_k++) {
        d = x_data[xoff + b_k];
        tmp_data[b_k].re = wwc_data[b_k + 359].re * d;
        tmp_data[b_k].im = wwc_data[b_k + 359].im * -d;
      }
    }
    for (xoff = 0; xoff < 360; xoff++) {
      y_data[xoff + 360 * chan] = tmp_data[xoff];
    }
  }
}

void h_FFTImplementationCallback_r2b(const emxArray_creal_T *x, int n1_unsigned,
                                     const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *r1;
  emxArray_cuint8_T *b_y;
  creal_T *b_y_data;
  creal_T *r;
  cuint8_T *y_data;
  double b;
  int chan;
  int i;
  int i1;
  int loop_ub;
  int nrows;
  int xoff;
  nrows = x->size[0];
  emxInit_cuint8_T(&b_y);
  i = b_y->size[0] * b_y->size[1];
  b_y->size[0] = n1_unsigned;
  b_y->size[1] = 360;
  emxEnsureCapacity_cuint8_T(b_y, i);
  y_data = b_y->data;
  if (n1_unsigned > x->size[0]) {
    i = b_y->size[0] * b_y->size[1];
    b_y->size[0] = n1_unsigned;
    b_y->size[1] = 360;
    emxEnsureCapacity_cuint8_T(b_y, i);
    y_data = b_y->data;
    loop_ub = n1_unsigned * 360;
    for (i = 0; i < loop_ub; i++) {
      y_data[i].re = 0U;
      y_data[i].im = 0U;
    }
  }
  i = y->size[0] * y->size[1];
  y->size[0] = b_y->size[0];
  y->size[1] = 360;
  emxEnsureCapacity_creal_T(y, i);
  b_y_data = y->data;
  loop_ub = b_y->size[0] * 360;
  for (i = 0; i < loop_ub; i++) {
    b_y_data[i].re = 0.0;
    b_y_data[i].im = y_data[i].im;
  }
  emxFree_cuint8_T(&b_y);
#pragma omp parallel num_threads(omp_get_max_threads()) private(r, r1, xoff, i1)
  {
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan < 360; chan++) {
      xoff = chan * nrows;
      f_FFTImplementationCallback_r2b(x, xoff, n1_unsigned, costab, sintab, r1);
      r = r1->data;
      xoff = y->size[0];
      for (i1 = 0; i1 < xoff; i1++) {
        b_y_data[i1 + y->size[0] * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
  }
  if (y->size[0] > 1) {
    b = 1.0 / (double)y->size[0];
    i = y->size[0] * y->size[1];
    y->size[1] = 360;
    emxEnsureCapacity_creal_T(y, i);
    b_y_data = y->data;
    for (i = 0; i < loop_ub; i++) {
      b_y_data[i].re *= b;
      b_y_data[i].im *= b;
    }
  }
}

void i_FFTImplementationCallback_r2b(const emxArray_creal_T *x, int n1_unsigned,
                                     const emxArray_real_T *costab,
                                     const emxArray_real_T *sintab,
                                     emxArray_creal_T *y)
{
  emxArray_creal_T *r1;
  creal_T *r;
  creal_T *y_data;
  double b;
  int b_loop_ub;
  int chan;
  int i;
  int i1;
  int loop_ub;
  int nrows;
  int xoff;
  nrows = x->size[0];
  i = y->size[0] * y->size[1] * y->size[2];
  y->size[0] = n1_unsigned;
  y->size[1] = x->size[1];
  y->size[2] = x->size[2];
  emxEnsureCapacity_creal_T(y, i);
  y_data = y->data;
  if (n1_unsigned > x->size[0]) {
    i = y->size[0] * y->size[1] * y->size[2];
    y->size[0] = n1_unsigned;
    y->size[1] = x->size[1];
    y->size[2] = x->size[2];
    emxEnsureCapacity_creal_T(y, i);
    y_data = y->data;
    loop_ub = n1_unsigned * x->size[1] * x->size[2];
    for (i = 0; i < loop_ub; i++) {
      y_data[i].re = 0.0;
      y_data[i].im = 0.0;
    }
  }
  loop_ub = x->size[1] * x->size[2] - 1;
#pragma omp parallel num_threads(omp_get_max_threads()) private(r, r1, xoff,   \
                                                                b_loop_ub, i1)
  {
    emxInit_creal_T(&r1, 1);
#pragma omp for nowait
    for (chan = 0; chan <= loop_ub; chan++) {
      xoff = chan * nrows;
      f_FFTImplementationCallback_r2b(x, xoff, n1_unsigned, costab, sintab, r1);
      r = r1->data;
      xoff = y->size[0];
      b_loop_ub = y->size[0];
      for (i1 = 0; i1 < b_loop_ub; i1++) {
        y_data[i1 + xoff * chan] = r[i1];
      }
    }
    emxFree_creal_T(&r1);
  }
  if (y->size[0] > 1) {
    b = 1.0 / (double)y->size[0];
    loop_ub = y->size[0] * y->size[1] * y->size[2];
    for (i = 0; i < loop_ub; i++) {
      y_data[i].re *= b;
      y_data[i].im *= b;
    }
  }
}

/* End of code generation (FFTImplementationCallback.c) */
