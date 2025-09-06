#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int flag = 0;
  if (rows < 1 || columns < 1) {
    flag = 1;
  } else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = (double **)calloc(rows, sizeof(double *));
    if (result->matrix == NULL) {
      flag = 1;
    } else {
      for (int i = 0; i < rows; i++) {
        result->matrix[i] = (double *)calloc(columns, sizeof(double));
        if (result->matrix[i] == NULL) {
          flag = 1;
          for (int j = 0; j < i; j++) {
            free(result->matrix[j]);
          }
          free(result->matrix);
          break;
        }
      }
    }
  }
  return flag;
}

void s21_remove_matrix(matrix_t *A) {
  if (A->matrix != NULL) {
    for (int i = 0; i < A->rows; i++) {
      free(A->matrix[i]);
    }
    free(A->matrix);
  }
  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int res = SUCCESS;
  if (A->matrix == NULL || B->matrix == NULL || A->rows != B->rows ||
      A->columns != B->columns) {
    res = FAILURE;
  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1e-7) {
          res = FAILURE;
          break;
        }
      }
    }
  }
  return res;
}

int s21_arithmetic(matrix_t *A, matrix_t *B, matrix_t *result, int operation) {
  int res = 0;
  if (A->matrix == NULL || B->matrix == NULL) {
    res = 1;
  } else if (A->rows != B->rows || A->columns != B->columns) {
    res = 2;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (operation) {
          result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
        } else {
          result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
        }
      }
    }
  }
  return res;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = s21_arithmetic(A, B, result, 1);
  return res;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = s21_arithmetic(A, B, result, 0);
  return res;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int res = 0;
  if (A->matrix == NULL) {
    res = 1;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }
  return res;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = 0;
  if (A->matrix == NULL || B->matrix == NULL) {
    res = 1;
  } else if (A->columns != B->rows) {
    res = 2;
  } else {
    s21_create_matrix(A->rows, B->columns, result);
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < B->columns; j++) {
        double sum = 0;
        for (int k = 0; k < B->rows; k++) {
          sum += A->matrix[i][k] * B->matrix[k][j];
        }
        result->matrix[i][j] = sum;
      }
    }
  }
  return res;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int res = 0;
  if (A->matrix == NULL) {
    res = 1;
  } else {
    s21_create_matrix(A->columns, A->rows, result);
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[j][i] = A->matrix[i][j];
      }
    }
  }
  return res;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int res = 0;
  if (A->matrix == NULL) {
    res = 1;
  } else if (A->rows != A->columns) {
    res = 2;
  } else if (A->rows == 1) {
    s21_create_matrix(1, 1, result);
    result->matrix[0][0] = 1;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    matrix_t temp;
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        if (s21_create_matrix(A->rows - 1, A->columns - 1, &temp) != 0) {
          res = 1;
          s21_remove_matrix(result);
          return res;
        }
        s21_minor(A, i, j, &temp);
        double minor;
        s21_determinant(&temp, &minor);
        result->matrix[i][j] = pow(-1, i + j) * minor;
        s21_remove_matrix(&temp);
      }
    }
  }
  return res;
}

void s21_minor(matrix_t *A, int i, int j, matrix_t *result) {
  int temp_i = 0, temp_j = 0;
  for (int m = 0; m < result->rows; m++) {
    if (m == i) {
      temp_i++;
    }
    for (int n = 0; n < result->columns; n++) {
      if (n == j) {
        temp_j++;
      }
      result->matrix[m][n] = A->matrix[temp_i][temp_j];
      temp_j++;
    }
    temp_j = 0;
    temp_i++;
  }
}

int s21_determinant(matrix_t *A, double *result) {
  int res = 0;
  if (A->matrix == NULL) {
    res = 1;
  } else if (A->rows != A->columns) {
    res = 2;
  } else if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    *result = 0;
    matrix_t minor;
    s21_create_matrix(A->rows - 1, A->columns - 1, &minor);
    for (int j = 0; j < A->columns; j++) {
      s21_minor(A, 0, j, &minor);
      double minor_determinant;
      s21_determinant(&minor, &minor_determinant);
      *result += pow(-1, j) * A->matrix[0][j] * minor_determinant;
    }
    s21_remove_matrix(&minor);
  }
  return res;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int res = 0;
  if (A->matrix == NULL) {
    res = 1;
  } else if (A->rows != A->columns) {
    res = 2;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    double det;
    s21_determinant(A, &det);
    if (fabs(det) < 1e-7) {
      res = 2;
      s21_remove_matrix(result);
    } else {
      matrix_t temp;
      if (s21_create_matrix(A->rows, A->columns, &temp) == 0) {
        s21_calc_complements(A, &temp);
        s21_transpose(&temp, result);
        for (int i = 0; i < result->rows; i++) {
          for (int j = 0; j < result->columns; j++) {
            result->matrix[i][j] /= det;
          }
        }
      } else {
        res = 1;
        s21_remove_matrix(result);
      }
      s21_remove_matrix(&temp);
    }
  }
  return res;
}