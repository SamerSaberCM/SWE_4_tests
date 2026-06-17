#include "fixed_point.h"

namespace bm {

float clampf(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

float ratioToPercent(float ratio) {
    return ratio * 100.0f;
}

}  // namespace bm
