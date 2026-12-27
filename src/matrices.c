#include "matrices.h"
#include "vecmath.h"
#include <math.h>
#include <string.h>

// camera values
const struct Vec3 eye = {3.0f, 5.0f, 0.0f};
const struct Vec3 target = {0.0f, 0.0f, 0.0f};
const struct Vec3 up = {0.0f, 1.0f, 0.0f};

// projection values
float fov = 60.0f * (PI / 180.0f);
float np = 0.1f;
float fp = 100.0f;
float ar = (float)WIDTH / (float)HEIGHT;

void constructIdentityMatrix(float *matrix) {
  memset(matrix, 0, 16 * sizeof(float));

  matrix[0] = 1.0f;
  matrix[5] = 1.0f;
  matrix[10] = 1.0f;
  matrix[15] = 1.0f;
}

void constructProjectionMatrix(float fov, float np, float fp, float ar,
                               float *projectionMatrix) {
  memset(projectionMatrix, 0, 16 * sizeof(float));

  float a = tanf(fov / 2.0f);

  projectionMatrix[0] = 1.0f / (ar * a);
  projectionMatrix[5] = 1.0f / a;
  projectionMatrix[10] = -((fp + np) / (fp - np));
  projectionMatrix[11] = -1.0f;
  projectionMatrix[14] = (-2.0f * fp * np) / (fp - np);
}

void constructEyeMatrix(struct Vec3 eye, struct Vec3 target, struct Vec3 up,
                        float *viewMatrix) {
  constructIdentityMatrix(viewMatrix);

  struct Vec3 f = vec3_normalize(vec3_sub(eye, target));
  struct Vec3 r = vec3_normalize(vec3_cross_scalar(up, f));
  struct Vec3 u = vec3_cross_scalar(f, r);

  viewMatrix[0] = r.x;
  viewMatrix[1] = u.x;
  viewMatrix[2] = f.x;

  viewMatrix[4] = r.y;
  viewMatrix[5] = u.y;
  viewMatrix[6] = f.y;

  viewMatrix[8] = r.z;
  viewMatrix[9] = u.z;
  viewMatrix[10] = f.z;

  viewMatrix[12] = -vec3_dot(r, eye);
  viewMatrix[13] = -vec3_dot(u, eye);
  viewMatrix[14] = -vec3_dot(f, eye);
}

void constructRoatationMatY(float *RoatationMatY, float theta) {

  constructIdentityMatrix(RoatationMatY);

  RoatationMatY[0] = cos(theta);
  RoatationMatY[2] = -sin(theta);
  RoatationMatY[8] = sin(theta);
  RoatationMatY[10] = cos(theta);
}
