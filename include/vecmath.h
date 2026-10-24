#include "matrices.h"
#include <xmmintrin.h>

static inline struct Vec3 vec3_normalize(struct Vec3 a) {
  float magSq = a.x * a.x + a.y * a.y + a.z * a.z;
  //_mm_set_ss loads the float in lowest xmm reg
  //_mm_rsqrt_ss retuns teh ansswe _mm_cvtss_f32 conevrts the lower 32 bits
  // into c float

  // 11 bits precision
  float invMag = _mm_cvtss_f32(_mm_rsqrt_ss(_mm_set_ss(magSq)));

  // we can use newton raphson method to brong the pricion to 22 bits

  return (struct Vec3){.x = a.x * invMag, .y = a.y * invMag, .z = a.z * invMag};
}

static inline struct Vec3 vec3_sub(struct Vec3 a, struct Vec3 b) {
  return (struct Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline struct Vec3 vec3_cross_scalar(struct Vec3 a, struct Vec3 b) {
  return (struct Vec3){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                       a.x * b.y - a.y * b.x};
}

static inline float vec3_dot(struct Vec3 a, struct Vec3 b) {
  return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}
