#include "ben_common.hpp"

RgbColor RgbColor__default_accent() {
  BEN_TRACE_FN("RgbColor__default_accent", "src/core/config.ben", 553);
  BEN_TRACE_LINE(554);
  return RgbColor{0.18, 0.48, 0.96};
}

ben::Array<int64_t> RgbColor__to_rgb255(const RgbColor& self) {
  BEN_TRACE_FN("RgbColor__to_rgb255", "src/core/config.ben", 559);
  BEN_TRACE_LINE(560);
  auto r = JsonHelper__clamp_i64(JsonHelper__round_i64((self.red * 255.0)), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(561);
  auto g = JsonHelper__clamp_i64(JsonHelper__round_i64((self.green * 255.0)), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(562);
  auto b = JsonHelper__clamp_i64(JsonHelper__round_i64((self.blue * 255.0)), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(563);
  return ben::make_arr_or_tup(ben::move(r), ben::move(g), ben::move(b));
}

ben::String RgbColor__to_json(const RgbColor& self) {
  BEN_TRACE_FN("RgbColor__to_json", "src/core/config.ben", 565);
  BEN_TRACE_LINE(566);
  return json__obj(ben::make_arr_or_tup(JsonHelper__kv_raw(ben::String("red"), JsonHelper__fmt_f64(self.red)), JsonHelper__kv_raw(ben::String("green"), JsonHelper__fmt_f64(self.green)), JsonHelper__kv_raw(ben::String("blue"), JsonHelper__fmt_f64(self.blue))));
}

RgbColor RgbColor__parse_color(const ben::String& raw) {
  BEN_TRACE_FN("RgbColor__parse_color", "src/core/config.ben", 572);
  BEN_TRACE_LINE(573);
  auto r = JsonHelper__parse_f64(ben::or_else(JsonHelper__extract_field(raw, ben::String("red")), ben::String("0.18")), 0.18);
  BEN_TRACE_LINE(574);
  auto g = JsonHelper__parse_f64(ben::or_else(JsonHelper__extract_field(raw, ben::String("green")), ben::String("0.48")), 0.48);
  BEN_TRACE_LINE(575);
  auto b = JsonHelper__parse_f64(ben::or_else(JsonHelper__extract_field(raw, ben::String("blue")), ben::String("0.96")), 0.96);
  BEN_TRACE_LINE(576);
  return RgbColor{JsonHelper__clamp_f64(r, 0.0, 1.0), JsonHelper__clamp_f64(g, 0.0, 1.0), JsonHelper__clamp_f64(b, 0.0, 1.0)};
}

