#include "ben_common.hpp"

int64_t UiMath__clamp_i64(int64_t v, int64_t lo, int64_t hi) {
  BEN_TRACE_FN("UiMath__clamp_i64", "src/ui/main_window.ben", 93);
  BEN_TRACE_LINE(94);
  if ((v < lo)) {
    return lo;
  }
  BEN_TRACE_LINE(96);
  if ((v > hi)) {
    return hi;
  }
  BEN_TRACE_LINE(98);
  return v;
}

int64_t UiMath__max_i64(int64_t a, int64_t b) {
  BEN_TRACE_FN("UiMath__max_i64", "src/ui/main_window.ben", 100);
  BEN_TRACE_LINE(101);
  if ((a > b)) {
    return a;
  }
  BEN_TRACE_LINE(103);
  return b;
}

int64_t UiMath__min_i64(int64_t a, int64_t b) {
  BEN_TRACE_FN("UiMath__min_i64", "src/ui/main_window.ben", 105);
  BEN_TRACE_LINE(106);
  if ((a < b)) {
    return a;
  }
  BEN_TRACE_LINE(108);
  return b;
}

double UiMath__clamp_f64(double v, double lo, double hi) {
  BEN_TRACE_FN("UiMath__clamp_f64", "src/ui/main_window.ben", 110);
  BEN_TRACE_LINE(111);
  if ((v < lo)) {
    return lo;
  }
  BEN_TRACE_LINE(113);
  if ((v > hi)) {
    return hi;
  }
  BEN_TRACE_LINE(115);
  return v;
}

double UiMath__max_f64(double a, double b) {
  BEN_TRACE_FN("UiMath__max_f64", "src/ui/main_window.ben", 117);
  BEN_TRACE_LINE(118);
  if ((a > b)) {
    return a;
  }
  BEN_TRACE_LINE(120);
  return b;
}

double UiMath__min_f64(double a, double b) {
  BEN_TRACE_FN("UiMath__min_f64", "src/ui/main_window.ben", 122);
  BEN_TRACE_LINE(123);
  if ((a < b)) {
    return a;
  }
  BEN_TRACE_LINE(125);
  return b;
}

int64_t UiMath__round_i64(double v) {
  BEN_TRACE_FN("UiMath__round_i64", "src/ui/main_window.ben", 127);
  BEN_TRACE_LINE(128);
  int64_t r = ben::rs_round(v);
  BEN_TRACE_LINE(129);
  return r;
}

int64_t UiMath__hit_zone(const ben::Array<UiZone>& zones, const UiRect& r, int64_t gap, int64_t outer_pad, int64_t mx, int64_t my) {
  BEN_TRACE_FN("UiMath__hit_zone", "src/ui/main_window.ben", 131);
  BEN_TRACE_LINE(132);
  auto pad = (static_cast<int64_t>(4LL) + UiMath__min_i64((outer_pad / static_cast<int64_t>(4LL)), static_cast<int64_t>(8LL)));
  BEN_TRACE_LINE(133);
  auto ix = (r.x + pad);
  BEN_TRACE_LINE(134);
  auto iy = (r.y + pad);
  BEN_TRACE_LINE(135);
  auto iw = UiMath__max_i64((r.width - (pad * static_cast<int64_t>(2LL))), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(136);
  auto ih = UiMath__max_i64((r.height - (pad * static_cast<int64_t>(2LL))), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(137);
  auto g = (static_cast<int64_t>(2LL) + UiMath__min_i64((gap / static_cast<int64_t>(4LL)), static_cast<int64_t>(6LL)));
  BEN_TRACE_LINE(138);
  int64_t zi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(139);
  { auto __ben_iter = zones;
  for (const auto& z : __ben_iter) {
    auto zx = ((ix + UiMath__round_i64((z.x * static_cast<double>(iw)))) + (g / static_cast<int64_t>(2LL)));
    auto zy = ((iy + UiMath__round_i64((z.y * static_cast<double>(ih)))) + (g / static_cast<int64_t>(2LL)));
    auto zw = UiMath__max_i64((UiMath__round_i64((z.width * static_cast<double>(iw))) - g), static_cast<int64_t>(4LL));
    auto zh = UiMath__max_i64((UiMath__round_i64((z.height * static_cast<double>(ih))) - g), static_cast<int64_t>(4LL));
    if (((((mx >= zx) && (mx <= (zx + zw))) && (my >= zy)) && (my <= (zy + zh)))) {
      return zi;
    }
    zi += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(147);
  return (-static_cast<int64_t>(1LL));
}

