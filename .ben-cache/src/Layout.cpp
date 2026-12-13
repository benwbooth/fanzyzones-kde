#include "ben_common.hpp"

Layout Layout__make(const ben::String& id, const ben::String& name, const ben::Array<Zone>& zones) {
  BEN_TRACE_FN("Layout__make", "src/core/config.ben", 412);
  BEN_TRACE_LINE(413);
  return Layout{id, name, true, static_cast<int64_t>(0LL), zones};
}

Layout Layout__custom(const ben::String& id, const ben::String& name, const ben::Array<Zone>& zones) {
  BEN_TRACE_FN("Layout__custom", "src/core/config.ben", 420);
  BEN_TRACE_LINE(421);
  return Layout{id, name, false, static_cast<int64_t>(0LL), zones};
}

ben::Array<Layout> Layout__built_in_layouts() {
  BEN_TRACE_FN("Layout__built_in_layouts", "src/core/config.ben", 428);
  BEN_TRACE_LINE(429);
  auto third = (1.0 / 3.0);
  BEN_TRACE_LINE(430);
  auto two_thirds = (2.0 / 3.0);
  BEN_TRACE_LINE(431);
  ben::Array<Zone> grid_zones;
  BEN_TRACE_LINE(432);
  int64_t row = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(433);
  while ((row < static_cast<int64_t>(3LL))) {
    int64_t col = static_cast<int64_t>(0LL);
    while ((col < static_cast<int64_t>(3LL))) {
      auto zid = ((row * static_cast<int64_t>(3LL)) + col);
      grid_zones.push_back(Zone__make(zid, (ben::String("Zone ") + ben::to_str((zid + static_cast<int64_t>(1LL)))), (static_cast<double>(col) / 3.0), (static_cast<double>(row) / 3.0), third, third));
      col += static_cast<int64_t>(1LL);
    }
    row += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(441);
  return ben::make_arr_or_tup(Layout__make(ben::String("builtin.two-panes"), ben::String("Two Panes"), ben::make_arr_or_tup(Zone__make(static_cast<int64_t>(0LL), ben::String("Left"), 0.0, 0.0, 0.5, 1.0), Zone__make(static_cast<int64_t>(1LL), ben::String("Right"), 0.5, 0.0, 0.5, 1.0))), Layout__make(ben::String("builtin.two-panes-wide"), ben::String("Two Panes (Wide + Side)"), ben::make_arr_or_tup(Zone__make(static_cast<int64_t>(0LL), ben::String("Main"), 0.0, 0.0, 0.7, 1.0), Zone__make(static_cast<int64_t>(1LL), ben::String("Side"), 0.7, 0.0, 0.3, 1.0))), Layout__make(ben::String("builtin.three-panes"), ben::String("Three Panes"), ben::make_arr_or_tup(Zone__make(static_cast<int64_t>(0LL), ben::String("Left"), 0.0, 0.0, third, 1.0), Zone__make(static_cast<int64_t>(1LL), ben::String("Center"), third, 0.0, third, 1.0), Zone__make(static_cast<int64_t>(2LL), ben::String("Right"), two_thirds, 0.0, third, 1.0))), Layout__make(ben::String("builtin.three-panes-ultrawide"), ben::String("Three Panes (Ultrawide)"), ben::make_arr_or_tup(Zone__make(static_cast<int64_t>(0LL), ben::String("Left"), 0.0, 0.0, 0.25, 1.0), Zone__make(static_cast<int64_t>(1LL), ben::String("Center"), 0.25, 0.0, 0.5, 1.0), Zone__make(static_cast<int64_t>(2LL), ben::String("Right"), 0.75, 0.0, 0.25, 1.0))), Layout__make(ben::String("builtin.quarters"), ben::String("Quarters"), ben::make_arr_or_tup(Zone__make(static_cast<int64_t>(0LL), ben::String("Top-Left"), 0.0, 0.0, 0.5, 0.5), Zone__make(static_cast<int64_t>(1LL), ben::String("Top-Right"), 0.5, 0.0, 0.5, 0.5), Zone__make(static_cast<int64_t>(2LL), ben::String("Bottom-Left"), 0.0, 0.5, 0.5, 0.5), Zone__make(static_cast<int64_t>(3LL), ben::String("Bottom-Right"), 0.5, 0.5, 0.5, 0.5))), Layout__make(ben::String("builtin.priority-left"), ben::String("Priority (Left Focus)"), ben::make_arr_or_tup(Zone__make(static_cast<int64_t>(0LL), ben::String("Focus"), 0.0, 0.0, 0.6, 1.0), Zone__make(static_cast<int64_t>(1LL), ben::String("Top-Right"), 0.6, 0.0, 0.4, 0.5), Zone__make(static_cast<int64_t>(2LL), ben::String("Bottom-Right"), 0.6, 0.5, 0.4, 0.5))), Layout__make(ben::String("builtin.grid-3x3"), ben::String("Grid 3x3"), grid_zones));
}

int64_t Layout__clamp_index(int64_t idx, const ben::Array<Layout>& layouts) {
  BEN_TRACE_FN("Layout__clamp_index", "src/core/config.ben", 474);
  BEN_TRACE_LINE(475);
  if (layouts.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(477);
  return JsonHelper__clamp_i64(idx, static_cast<int64_t>(0LL), (__ben_field_or_len(layouts) - static_cast<int64_t>(1LL)));
}

ben::String Layout__to_json(const Layout& self) {
  BEN_TRACE_FN("Layout__to_json", "src/core/config.ben", 479);
  BEN_TRACE_LINE(480);
  ben::Array<ben::String> zitems;
  BEN_TRACE_LINE(481);
  { auto __ben_iter = self.zones;
  for (const auto& z : __ben_iter) {
    zitems.push_back(__ben_json_val(z));
  } }
  BEN_TRACE_LINE(483);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), self.id), json__kv(ben::String("name"), self.name), json__kv_bool(ben::String("is_built_in"), self.is_built_in), json__kv_int(ben::String("padding"), self.padding), JsonHelper__kv_raw(ben::String("zones"), json__arr(zitems))));
}

Layout Layout__parse_layout(const ben::String& raw, int64_t idx) {
  BEN_TRACE_FN("Layout__parse_layout", "src/core/config.ben", 491);
  BEN_TRACE_LINE(492);
  auto id = (ben::String("custom.") + ben::to_str(idx));
  BEN_TRACE_LINE(493);
  auto id_opt = JsonHelper__extract_field(raw, ben::String("id"));
  BEN_TRACE_LINE(494);
  if (id_opt.is_some()) {
    id = JsonHelper__unquote(ben::or_else(id_opt, ben::String("")));
  }
  BEN_TRACE_LINE(496);
  auto name = (ben::String("Layout ") + ben::to_str((idx + static_cast<int64_t>(1LL))));
  BEN_TRACE_LINE(497);
  auto nm_opt = JsonHelper__extract_field(raw, ben::String("name"));
  BEN_TRACE_LINE(498);
  if (nm_opt.is_some()) {
    name = JsonHelper__unquote(ben::or_else(nm_opt, ben::String("")));
  }
  BEN_TRACE_LINE(500);
  auto is_bi = false;
  BEN_TRACE_LINE(501);
  auto bi_opt = JsonHelper__extract_field(raw, ben::String("is_built_in"));
  BEN_TRACE_LINE(502);
  if (bi_opt.is_some()) {
    is_bi = (ben::or_else(bi_opt, ben::String("false")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(504);
  auto pad = string__parse_i64(ben::or_else(JsonHelper__extract_field(raw, ben::String("padding")), ben::String("0")), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(505);
  ben::Array<Zone> zones;
  BEN_TRACE_LINE(506);
  auto z_opt = JsonHelper__extract_field(raw, ben::String("zones"));
  BEN_TRACE_LINE(507);
  if (z_opt.is_some()) {
    int64_t zi = static_cast<int64_t>(0LL);
    { auto __ben_iter = JsonHelper__split_array(ben::or_else(z_opt, ben::String("[]")));
    for (const auto& zobj : __ben_iter) {
      zones.push_back(Zone__parse_zone(zobj, zi));
      zi += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(512);
  return Layout{ben::move(id), ben::move(name), is_bi, ben::move(pad), ben::move(zones)};
}

