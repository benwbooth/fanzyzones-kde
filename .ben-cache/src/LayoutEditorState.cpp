#include "ben_common.hpp"

LayoutEditorState LayoutEditorState__new_default() {
  BEN_TRACE_FN("LayoutEditorState__new_default", "src/ui/main_window.ben", 150);
  BEN_TRACE_LINE(151);
  return LayoutEditorState{ben::String(""), ben::String("My Custom Layout"), ben::make_arr_or_tup(UiZone{static_cast<int64_t>(0LL), ben::String("Zone 1"), 0.0, 0.0, 0.5, 1.0}, UiZone{static_cast<int64_t>(1LL), ben::String("Zone 2"), 0.5, 0.0, 0.5, 1.0}), static_cast<int64_t>(0LL), true, false};
}

LayoutEditorState LayoutEditorState__open_layout(const UiLayout& layout) {
  BEN_TRACE_FN("LayoutEditorState__open_layout", "src/ui/main_window.ben", 162);
  BEN_TRACE_LINE(163);
  auto nm = (ben::to_str(layout.name) + ben::String(" Copy"));
  BEN_TRACE_LINE(164);
  auto lid = ben::String("");
  BEN_TRACE_LINE(165);
  if ((!layout.is_built_in)) {
    nm = layout.name;
    lid = layout.id;
  }
  BEN_TRACE_LINE(168);
  ben::Array<UiZone> zs;
  BEN_TRACE_LINE(169);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(170);
  { auto __ben_iter = layout.zones;
  for (const auto& z : __ben_iter) {
    zs.push_back(UiZone{i, (ben::String("Zone ") + ben::to_str((i + static_cast<int64_t>(1LL)))), z.x, z.y, z.width, z.height});
    i += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(173);
  if (zs.empty()) {
    zs.push_back(UiZone{static_cast<int64_t>(0LL), ben::String("Zone 1"), 0.0, 0.0, 0.5, 1.0});
    zs.push_back(UiZone{static_cast<int64_t>(1LL), ben::String("Zone 2"), 0.5, 0.0, 0.5, 1.0});
  }
  BEN_TRACE_LINE(176);
  return LayoutEditorState{ben::move(lid), ben::move(nm), ben::move(zs), static_cast<int64_t>(0LL), true, false};
}

double LayoutEditorState__snap_val(double v, bool enabled) {
  BEN_TRACE_FN("LayoutEditorState__snap_val", "src/ui/main_window.ben", 184);
  BEN_TRACE_LINE(185);
  if ((!enabled)) {
    return v;
  }
  BEN_TRACE_LINE(187);
  auto steps = UiMath__round_i64((v * 24.0));
  BEN_TRACE_LINE(188);
  return (static_cast<double>(steps) / 24.0);
}

UiZone LayoutEditorState__clamp_zone(const UiZone& z, bool snap) {
  BEN_TRACE_FN("LayoutEditorState__clamp_zone", "src/ui/main_window.ben", 190);
  BEN_TRACE_LINE(191);
  auto min_sz = 0.06;
  BEN_TRACE_LINE(192);
  auto rx0 = LayoutEditorState__snap_val(z.x, snap);
  BEN_TRACE_LINE(193);
  auto ry0 = LayoutEditorState__snap_val(z.y, snap);
  BEN_TRACE_LINE(194);
  auto rw0 = LayoutEditorState__snap_val(z.width, snap);
  BEN_TRACE_LINE(195);
  auto rh0 = LayoutEditorState__snap_val(z.height, snap);
  BEN_TRACE_LINE(196);
  auto w0 = UiMath__min_f64(1.0, UiMath__max_f64(min_sz, rw0));
  BEN_TRACE_LINE(197);
  auto h0 = UiMath__min_f64(1.0, UiMath__max_f64(min_sz, rh0));
  BEN_TRACE_LINE(198);
  auto x = UiMath__min_f64(UiMath__max_f64(0.0, rx0), (1.0 - w0));
  BEN_TRACE_LINE(199);
  auto y = UiMath__min_f64(UiMath__max_f64(0.0, ry0), (1.0 - h0));
  BEN_TRACE_LINE(200);
  auto w = UiMath__min_f64(w0, (1.0 - x));
  BEN_TRACE_LINE(201);
  auto h = UiMath__min_f64(h0, (1.0 - y));
  BEN_TRACE_LINE(202);
  return UiZone{z.id, z.name, ben::move(x), ben::move(y), ben::move(w), ben::move(h)};
}

void LayoutEditorState__add_zone(LayoutEditorState& self) {
  BEN_TRACE_FN("LayoutEditorState__add_zone", "src/ui/main_window.ben", 210);
  BEN_TRACE_LINE(211);
  auto nid = __ben_field_or_len(self.zones);
  BEN_TRACE_LINE(212);
  self.zones.push_back(UiZone{nid, (ben::String("Zone ") + ben::to_str((nid + static_cast<int64_t>(1LL)))), 0.3, 0.3, 0.4, 0.4});
  BEN_TRACE_LINE(213);
  self.selected_idx = (__ben_field_or_len(self.zones) - static_cast<int64_t>(1LL));
}

void LayoutEditorState__delete_selected(LayoutEditorState& self) {
  BEN_TRACE_FN("LayoutEditorState__delete_selected", "src/ui/main_window.ben", 215);
  BEN_TRACE_LINE(216);
  if (((self.selected_idx < static_cast<int64_t>(0LL)) || (self.selected_idx >= __ben_field_or_len(self.zones)))) {
    return;
  }
  BEN_TRACE_LINE(218);
  if ((__ben_field_or_len(self.zones) <= static_cast<int64_t>(1LL))) {
    return;
  }
  BEN_TRACE_LINE(220);
  ben::Array<UiZone> next;
  BEN_TRACE_LINE(221);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(222);
  while ((i < __ben_field_or_len(self.zones))) {
    if ((i != self.selected_idx)) {
      auto z = self.zones[i];
      z.id = __ben_field_or_len(next);
      z.name = (ben::String("Zone ") + ben::to_str((__ben_field_or_len(next) + static_cast<int64_t>(1LL))));
      next.push_back(z);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(229);
  self.zones = ben::move(next);
  BEN_TRACE_LINE(230);
  if ((self.selected_idx >= __ben_field_or_len(self.zones))) {
    self.selected_idx = (__ben_field_or_len(self.zones) - static_cast<int64_t>(1LL));
  }
}

void LayoutEditorState__split_zone(LayoutEditorState& self, bool horizontal) {
  BEN_TRACE_FN("LayoutEditorState__split_zone", "src/ui/main_window.ben", 233);
  BEN_TRACE_LINE(234);
  auto i = self.selected_idx;
  BEN_TRACE_LINE(235);
  if (((i < static_cast<int64_t>(0LL)) || (i >= __ben_field_or_len(self.zones)))) {
    return;
  }
  BEN_TRACE_LINE(237);
  auto z = self.zones[i];
  BEN_TRACE_LINE(238);
  auto a = z;
  BEN_TRACE_LINE(239);
  auto b = z;
  BEN_TRACE_LINE(240);
  if (horizontal) {
    auto hh = (z.height / 2.0);
    if ((hh < 0.06)) {
      return;
    }
    a = UiZone{i, (ben::String("Zone ") + ben::to_str((i + static_cast<int64_t>(1LL)))), z.x, z.y, z.width, hh};
    b = UiZone{(i + static_cast<int64_t>(1LL)), (ben::String("Zone ") + ben::to_str((i + static_cast<int64_t>(2LL)))), z.x, (z.y + hh), z.width, hh};
  } else {
    auto hw = (z.width / 2.0);
    if ((hw < 0.06)) {
      return;
    }
    a = UiZone{i, (ben::String("Zone ") + ben::to_str((i + static_cast<int64_t>(1LL)))), z.x, z.y, hw, z.height};
    b = UiZone{(i + static_cast<int64_t>(1LL)), (ben::String("Zone ") + ben::to_str((i + static_cast<int64_t>(2LL)))), (z.x + hw), z.y, hw, z.height};
  }
  BEN_TRACE_LINE(252);
  ben::Array<UiZone> next;
  BEN_TRACE_LINE(253);
  int64_t k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(254);
  while ((k < __ben_field_or_len(self.zones))) {
    if ((k == i)) {
      next.push_back(a);
      next.push_back(b);
    } else {
      auto oz = self.zones[k];
      oz.id = __ben_field_or_len(next);
      oz.name = (ben::String("Zone ") + ben::to_str((__ben_field_or_len(next) + static_cast<int64_t>(1LL))));
      next.push_back(oz);
    }
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(264);
  self.zones = ben::move(next);
}

void LayoutEditorState__nudge_selected(LayoutEditorState& self, double dx, double dy, double dw, double dh) {
  BEN_TRACE_FN("LayoutEditorState__nudge_selected", "src/ui/main_window.ben", 266);
  BEN_TRACE_LINE(267);
  auto i = self.selected_idx;
  BEN_TRACE_LINE(268);
  if (((i < static_cast<int64_t>(0LL)) || (i >= __ben_field_or_len(self.zones)))) {
    return;
  }
  BEN_TRACE_LINE(270);
  auto z = self.zones[i];
  BEN_TRACE_LINE(271);
  auto moved = UiZone{z.id, z.name, (z.x + dx), (z.y + dy), (z.width + dw), (z.height + dh)};
  BEN_TRACE_LINE(272);
  self.zones.set(i, LayoutEditorState__clamp_zone(moved, self.snap_to_grid));
}

