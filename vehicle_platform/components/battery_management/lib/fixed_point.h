#pragma once

// Small range-math helpers shared within the battery_management component.
namespace bm {

float clampf(float v, float lo, float hi);
float lerp(float a, float b, float t);
float ratioToPercent(float ratio);

}  // namespace bm
