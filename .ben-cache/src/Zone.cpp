#include "ben_common.hpp"

Zone Zone__make(int64_t id, const ben::String& name, double x, double y, double width, double height) {
  BEN_TRACE_FN("Zone__make", "src/core/config.ben", 338);
  BEN_TRACE_LINE(339);
  return Zone{id, name, x, y, width, height, {}};
}

PixelRect Zone__to_pixels(const Zone& self, const PixelRect& screen, int64_t gap, int64_t outer_padding) {
  BEN_TRACE_FN("Zone__to_pixels", "src/core/config.ben", 348);
  BEN_TRACE_LINE(349);
  auto g = static_cast<double>(JsonHelper__max_i64(gap, static_cast<int64_t>(0LL)));
  BEN_TRACE_LINE(350);
  auto op = static_cast<double>(JsonHelper__max_i64(outer_padding, static_cast<int64_t>(0LL)));
  BEN_TRACE_LINE(351);
  auto usable_x = (static_cast<double>(screen.x) + op);
  BEN_TRACE_LINE(352);
  auto usable_y = (static_cast<double>(screen.y) + op);
  BEN_TRACE_LINE(353);
  auto usable_w = JsonHelper__max_f64((static_cast<double>(screen.width) - (op * 2.0)), 1.0);
  BEN_TRACE_LINE(354);
  auto usable_h = JsonHelper__max_f64((static_cast<double>(screen.height) - (op * 2.0)), 1.0);
  BEN_TRACE_LINE(356);
  auto rx = (usable_x + (usable_w * self.x));
  BEN_TRACE_LINE(357);
  auto ry = (usable_y + (usable_h * self.y));
  BEN_TRACE_LINE(358);
  auto rw = (usable_w * self.width);
  BEN_TRACE_LINE(359);
  auto rh = (usable_h * self.height);
  BEN_TRACE_LINE(361);
  if ((g > 0.0)) {
    rx += (g / 2.0);
    ry += (g / 2.0);
    rw -= g;
    rh -= g;
  }
  BEN_TRACE_LINE(367);
  return PixelRect{JsonHelper__round_i64(rx), JsonHelper__round_i64(ry), JsonHelper__round_i64(JsonHelper__max_f64(rw, 1.0)), JsonHelper__round_i64(JsonHelper__max_f64(rh, 1.0))};
}

ben::String Zone__to_json(const Zone& self) {
  BEN_TRACE_FN("Zone__to_json", "src/core/config.ben", 373);
  BEN_TRACE_LINE(374);
  ben::Array<ben::String> app_items;
  BEN_TRACE_LINE(375);
  { auto __ben_iter = self.applications;
  for (const auto& a : __ben_iter) {
    app_items.push_back(json__quote(a));
  } }
  BEN_TRACE_LINE(377);
  return json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), self.id), json__kv(ben::String("name"), self.name), JsonHelper__kv_raw(ben::String("x"), JsonHelper__fmt_f64(self.x)), JsonHelper__kv_raw(ben::String("y"), JsonHelper__fmt_f64(self.y)), JsonHelper__kv_raw(ben::String("width"), JsonHelper__fmt_f64(self.width)), JsonHelper__kv_raw(ben::String("height"), JsonHelper__fmt_f64(self.height)), JsonHelper__kv_raw(ben::String("applications"), json__arr(app_items))));
}

Zone Zone__parse_zone(const ben::String& raw, int64_t idx) {
  BEN_TRACE_FN("Zone__parse_zone", "src/core/config.ben", 387);
  BEN_TRACE_LINE(388);
  auto id = string__parse_i64(ben::or_else(JsonHelper__extract_field(raw, ben::String("id")), ben::to_str(idx)), idx);
  BEN_TRACE_LINE(389);
  auto name = (ben::String("Zone ") + ben::to_str((idx + static_cast<int64_t>(1LL))));
  BEN_TRACE_LINE(390);
  auto nm_opt = JsonHelper__extract_field(raw, ben::String("name"));
  BEN_TRACE_LINE(391);
  if (nm_opt.is_some()) {
    name = JsonHelper__unquote(ben::or_else(nm_opt, ben::String("")));
  }
  BEN_TRACE_LINE(393);
  auto x = JsonHelper__parse_f64(ben::or_else(JsonHelper__extract_field(raw, ben::String("x")), ben::String("0.0")), 0.0);
  BEN_TRACE_LINE(394);
  auto y = JsonHelper__parse_f64(ben::or_else(JsonHelper__extract_field(raw, ben::String("y")), ben::String("0.0")), 0.0);
  BEN_TRACE_LINE(395);
  auto w = JsonHelper__parse_f64(ben::or_else(JsonHelper__extract_field(raw, ben::String("width")), ben::String("0.5")), 0.5);
  BEN_TRACE_LINE(396);
  auto h = JsonHelper__parse_f64(ben::or_else(JsonHelper__extract_field(raw, ben::String("height")), ben::String("1.0")), 1.0);
  BEN_TRACE_LINE(397);
  ben::Array<ben::String> apps;
  BEN_TRACE_LINE(398);
  auto arr_opt = JsonHelper__extract_field(raw, ben::String("applications"));
  BEN_TRACE_LINE(399);
  if (arr_opt.is_some()) {
    { auto __ben_iter = JsonHelper__split_array(ben::or_else(arr_opt, ben::String("[]")));
    for (const auto& item : __ben_iter) {
      apps.push_back(JsonHelper__unquote(item));
    } }
  }
  BEN_TRACE_LINE(402);
  return Zone{ben::move(id), ben::move(name), ben::move(x), ben::move(y), ben::move(w), ben::move(h), ben::move(apps)};
}

