#include "ben_common.hpp"

ben::Array<ben::String> Settings__default_skip_classes() {
  BEN_TRACE_FN("Settings__default_skip_classes", "src/core/config.ben", 621);
  BEN_TRACE_LINE(622);
  return ben::make_arr_or_tup(ben::String("krunner"), ben::String("ksmserver"), ben::String("ksmserver-logout-greeter"), ben::String("ksplashqml"), ben::String("kwin"), ben::String("kwin_wayland"), ben::String("org.kde.plasmashell"), ben::String("org.kde.spectacle"), ben::String("org.kde.yakuake"), ben::String("plasmashell"));
}

Settings Settings__default_settings() {
  BEN_TRACE_FN("Settings__default_settings", "src/core/config.ben", 635);
  BEN_TRACE_LINE(636);
  auto s = Settings{false, false, static_cast<int64_t>(460LL), static_cast<int64_t>(8LL), true, {}, static_cast<int64_t>(1LL), SnapMode::Modifier, [&]() { auto _v0 = ModifierKey::Shift; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), {}, true, {}, {}, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, false, false, true, true, RgbColor__default_accent(), 0.35, true, false, false, false, true, false, true, true, false, true, Settings__default_skip_classes(), false, Layout__built_in_layouts()};
  BEN_TRACE_LINE(674);
  Settings__normalize(s);
  BEN_TRACE_LINE(675);
  return s;
}

void Settings__normalize(Settings& self) {
  BEN_TRACE_FN("Settings__normalize", "src/core/config.ben", 677);
  BEN_TRACE_LINE(678);
  self.nested_animation_ms = JsonHelper__clamp_i64(self.nested_animation_ms, static_cast<int64_t>(0LL), static_cast<int64_t>(2000LL));
  BEN_TRACE_LINE(679);
  self.nested_gap = JsonHelper__clamp_i64(self.nested_gap, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
  BEN_TRACE_LINE(680);
  self.nested_excluded_apps = JsonHelper__sort_dedup(self.nested_excluded_apps, true);
  BEN_TRACE_LINE(681);
  if (self.layouts.empty()) {
    self.layouts = Layout__built_in_layouts();
    self.active_layout = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(684);
  self.active_layout = Layout__clamp_index(self.active_layout, self.layouts);
  BEN_TRACE_LINE(687);
  ben::Array<ben::String> valid_mru;
  BEN_TRACE_LINE(688);
  { auto __ben_iter = self.layout_mru;
  for (const auto& mid : __ben_iter) {
    auto exists = false;
    { auto __ben_iter = self.layouts;
    for (const auto& l : __ben_iter) {
      if ((l.id == mid)) {
        exists = true;
        break;
      }
    } }
    if ((!exists)) {
      continue;
    }
    auto seen = false;
    { auto __ben_iter = valid_mru;
    for (const auto& v : __ben_iter) {
      if ((v == mid)) {
        seen = true;
        break;
      }
    } }
    if ((!seen)) {
      valid_mru.push_back(mid);
    }
  } }
  BEN_TRACE_LINE(704);
  if (((self.active_layout >= static_cast<int64_t>(0LL)) && (self.active_layout < __ben_field_or_len(self.layouts)))) {
    auto active_id = self.layouts[self.active_layout].id;
    ben::Array<ben::String> new_mru = [&]() { auto _v0 = active_id; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    { auto __ben_iter = valid_mru;
    for (const auto& v : __ben_iter) {
      if ((v != active_id)) {
        new_mru.push_back(v);
      }
    } }
    self.layout_mru = ben::move(new_mru);
  } else {
    self.layout_mru = ben::move(valid_mru);
  }
  BEN_TRACE_LINE(715);
  ben::Array<KeyValue> valid_disp;
  BEN_TRACE_LINE(716);
  { auto __ben_iter = self.display_layouts;
  for (const auto& kv : __ben_iter) {
    auto ok_id = false;
    { auto __ben_iter = self.layouts;
    for (const auto& l : __ben_iter) {
      if ((l.id == kv.val)) {
        ok_id = true;
        break;
      }
    } }
    if (ok_id) {
      auto replaced = false;
      int64_t di = static_cast<int64_t>(0LL);
      while ((di < __ben_field_or_len(valid_disp))) {
        if ((valid_disp[di].key == kv.key)) {
          valid_disp.set(di, kv);
          replaced = true;
          break;
        }
        di += static_cast<int64_t>(1LL);
      }
      if ((!replaced)) {
        valid_disp.push_back(kv);
      }
    }
  } }
  BEN_TRACE_LINE(733);
  self.display_layouts = ben::move(valid_disp);
  BEN_TRACE_LINE(735);
  self.gap = JsonHelper__max_i64(self.gap, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(736);
  self.outer_padding = JsonHelper__max_i64(self.outer_padding, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(737);
  self.skipped_window_classes = JsonHelper__sort_dedup(self.skipped_window_classes, true);
  BEN_TRACE_LINE(738);
  self.snap_trigger_distance = JsonHelper__max_i64(self.snap_trigger_distance, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(740);
  ben::Array<ben::String> mod_strs;
  BEN_TRACE_LINE(741);
  { auto __ben_iter = self.modifiers;
  for (const auto& m : __ben_iter) {
    mod_strs.push_back(ModifierKey__mod_str(m));
  } }
  BEN_TRACE_LINE(743);
  mod_strs = JsonHelper__sort_dedup(mod_strs, true);
  BEN_TRACE_LINE(744);
  ben::Array<ModifierKey> dedup_mods;
  BEN_TRACE_LINE(745);
  { auto __ben_iter = mod_strs;
  for (const auto& ms : __ben_iter) {
    dedup_mods.push_back(ModifierKey__from_str(ms));
  } }
  BEN_TRACE_LINE(747);
  self.modifiers = ben::move(dedup_mods);
  BEN_TRACE_LINE(748);
  self.overlay_opacity = JsonHelper__clamp_f64(self.overlay_opacity, 0.05, 0.95);
}

ben::String Settings__active_layout_name(const Settings& self) {
  BEN_TRACE_FN("Settings__active_layout_name", "src/core/config.ben", 750);
  BEN_TRACE_LINE(751);
  if (((self.active_layout >= static_cast<int64_t>(0LL)) && (self.active_layout < __ben_field_or_len(self.layouts)))) {
    return self.layouts[self.active_layout].name;
  }
  BEN_TRACE_LINE(753);
  return ben::String("Unknown");
}

ben::Result<int64_t, ben::String> Settings__resolve_layout(const Settings& self, const ben::String& input) {
  BEN_TRACE_FN("Settings__resolve_layout", "src/core/config.ben", 755);
  BEN_TRACE_LINE(756);
  auto t = input.trim();
  BEN_TRACE_LINE(757);
  auto parsed_idx = string__parse_i64(t, (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(758);
  if (((parsed_idx >= static_cast<int64_t>(0LL)) && (parsed_idx < __ben_field_or_len(self.layouts)))) {
    return parsed_idx;
  }
  BEN_TRACE_LINE(760);
  auto needle = string__to_ascii_lower(t);
  BEN_TRACE_LINE(761);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(762);
  while ((i < __ben_field_or_len(self.layouts))) {
    auto l = self.layouts[i];
    if (((string__to_ascii_lower(l.id) == needle) || (string__to_ascii_lower(l.name) == needle))) {
      return i;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(767);
  BEN_TRACE_LINE(767);
  return __ben_try_err((ben::String("unknown layout '") + ben::to_str(input) + ben::String("'")));
}

void Settings__set_display_layout(Settings& self, const ben::String& display, const ben::String& layout_id) {
  BEN_TRACE_FN("Settings__set_display_layout", "src/core/config.ben", 769);
  BEN_TRACE_LINE(770);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(771);
  while ((i < __ben_field_or_len(self.display_layouts))) {
    if ((self.display_layouts[i].key == display)) {
      self.display_layouts.set(i, KeyValue{display, layout_id});
      return;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(776);
  self.display_layouts.push_back(KeyValue{display, layout_id});
}

int64_t Settings__layout_index_for_display(const Settings& self, const ben::String& display) {
  BEN_TRACE_FN("Settings__layout_index_for_display", "src/core/config.ben", 778);
  BEN_TRACE_LINE(779);
  if ((!display.empty())) {
    { auto __ben_iter = self.display_layouts;
    for (const auto& kv : __ben_iter) {
      if ((kv.key == display)) {
        int64_t i = static_cast<int64_t>(0LL);
        while ((i < __ben_field_or_len(self.layouts))) {
          if ((self.layouts[i].id == kv.val)) {
            return i;
          }
          i += static_cast<int64_t>(1LL);
        }
      }
    } }
  }
  BEN_TRACE_LINE(787);
  return self.active_layout;
}

ben::Array<int64_t> Settings__ordered_layout_indexes(const Settings& self) {
  BEN_TRACE_FN("Settings__ordered_layout_indexes", "src/core/config.ben", 789);
  BEN_TRACE_LINE(790);
  ben::Array<int64_t> idx_by_id;
  BEN_TRACE_LINE(791);
  ben::Array<bool> used;
  BEN_TRACE_LINE(792);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(793);
  while ((i < __ben_field_or_len(self.layouts))) {
    used.push_back(false);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(796);
  { auto __ben_iter = self.layout_mru;
  for (const auto& mid : __ben_iter) {
    int64_t k = static_cast<int64_t>(0LL);
    while ((k < __ben_field_or_len(self.layouts))) {
      if (((!used[k]) && (self.layouts[k].id == mid))) {
        idx_by_id.push_back(k);
        used.set(k, true);
        break;
      }
      k += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(804);
  int64_t k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(805);
  while ((k < __ben_field_or_len(self.layouts))) {
    if ((!used[k])) {
      idx_by_id.push_back(k);
    }
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(809);
  if (self.layout_menu_bottom_up) {
    ben::Array<int64_t> rev;
    auto r = (__ben_field_or_len(idx_by_id) - static_cast<int64_t>(1LL));
    while ((r >= static_cast<int64_t>(0LL))) {
      rev.push_back(idx_by_id[r]);
      r -= static_cast<int64_t>(1LL);
    }
    return rev;
  }
  BEN_TRACE_LINE(816);
  return idx_by_id;
}

void Settings__upsert_layout(Settings& self, const Layout& layout) {
  BEN_TRACE_FN("Settings__upsert_layout", "src/core/config.ben", 818);
  BEN_TRACE_LINE(819);
  auto lid = layout.id;
  BEN_TRACE_LINE(820);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(821);
  while ((idx < __ben_field_or_len(self.layouts))) {
    if ((self.layouts[idx].id == lid)) {
      self.layouts.set(idx, layout);
      self.active_layout = idx;
      Settings__normalize(self);
      return;
    }
    idx += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(828);
  self.layouts.push_back(layout);
  BEN_TRACE_LINE(829);
  self.active_layout = (__ben_field_or_len(self.layouts) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(830);
  Settings__normalize(self);
}

ben::Result<ben::Unit, ben::String> Settings__delete_custom_layout(Settings& self, int64_t layout_idx) {
  BEN_TRACE_FN("Settings__delete_custom_layout", "src/core/config.ben", 832);
  BEN_TRACE_LINE(833);
  if (((layout_idx < static_cast<int64_t>(0LL)) || (layout_idx >= __ben_field_or_len(self.layouts)))) {
    return __ben_try_err((ben::String("layout ") + ben::to_str((layout_idx + static_cast<int64_t>(1LL))) + ben::String(" does not exist")));
  }
  BEN_TRACE_LINE(835);
  if (self.layouts[layout_idx].is_built_in) {
    return __ben_try_err(ben::String("built-in layouts cannot be deleted"));
  }
  BEN_TRACE_LINE(837);
  ben::Array<Layout> next_layouts;
  BEN_TRACE_LINE(838);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(839);
  while ((i < __ben_field_or_len(self.layouts))) {
    if ((i != layout_idx)) {
      next_layouts.push_back(self.layouts[i]);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(843);
  self.layouts = ben::move(next_layouts);
  BEN_TRACE_LINE(844);
  if (self.layouts.empty()) {
    self.layouts = Layout__built_in_layouts();
  }
  BEN_TRACE_LINE(846);
  if ((self.active_layout == layout_idx)) {
    self.active_layout = static_cast<int64_t>(0LL);
  } else {
    if ((self.active_layout > layout_idx)) {
      self.active_layout -= static_cast<int64_t>(1LL);
    } else {
      if ((self.active_layout >= __ben_field_or_len(self.layouts))) {
        self.active_layout = (__ben_field_or_len(self.layouts) - static_cast<int64_t>(1LL));
      }
    }
  }
  BEN_TRACE_LINE(852);
  Settings__normalize(self);
  BEN_TRACE_LINE(853);
  return ben::Unit{};
}

void Settings__set_shortcut_override(Settings& self, const ben::String& id, const ben::String& seq) {
  BEN_TRACE_FN("Settings__set_shortcut_override", "src/core/config.ben", 855);
  BEN_TRACE_LINE(856);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(857);
  while ((i < __ben_field_or_len(self.shortcut_overrides))) {
    if ((self.shortcut_overrides[i].key == id)) {
      self.shortcut_overrides.set(i, KeyValue{id, seq});
      return;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(862);
  self.shortcut_overrides.push_back(KeyValue{id, seq});
}

ben::Option<ben::String> Settings__get_shortcut_override(const Settings& self, const ben::String& id) {
  BEN_TRACE_FN("Settings__get_shortcut_override", "src/core/config.ben", 864);
  BEN_TRACE_LINE(865);
  { auto __ben_iter = self.shortcut_overrides;
  for (const auto& kv : __ben_iter) {
    if ((kv.key == id)) {
      return ben::some(kv.val);
    }
  } }
  BEN_TRACE_LINE(868);
  return ben::None;
}

ben::String Settings__compact_json(const Settings& self) {
  BEN_TRACE_FN("Settings__compact_json", "src/core/config.ben", 870);
  BEN_TRACE_LINE(871);
  ben::Array<ben::String> ex_arr;
  BEN_TRACE_LINE(872);
  { auto __ben_iter = self.nested_excluded_apps;
  for (const auto& a : __ben_iter) {
    ex_arr.push_back(json__quote(a));
  } }
  BEN_TRACE_LINE(874);
  ben::Array<ben::String> mod_arr;
  BEN_TRACE_LINE(875);
  { auto __ben_iter = self.modifiers;
  for (const auto& m : __ben_iter) {
    mod_arr.push_back(json__quote(ModifierKey__mod_str(m)));
  } }
  BEN_TRACE_LINE(877);
  ben::Array<ben::String> mru_arr;
  BEN_TRACE_LINE(878);
  { auto __ben_iter = self.layout_mru;
  for (const auto& id : __ben_iter) {
    mru_arr.push_back(json__quote(id));
  } }
  BEN_TRACE_LINE(880);
  ben::Array<ben::String> so_fields;
  BEN_TRACE_LINE(881);
  { auto __ben_iter = self.shortcut_overrides;
  for (const auto& kv : __ben_iter) {
    so_fields.push_back(json__kv(kv.key, kv.val));
  } }
  BEN_TRACE_LINE(883);
  ben::Array<ben::String> dl_fields;
  BEN_TRACE_LINE(884);
  { auto __ben_iter = self.display_layouts;
  for (const auto& kv : __ben_iter) {
    dl_fields.push_back(json__kv(kv.key, kv.val));
  } }
  BEN_TRACE_LINE(886);
  ben::Array<ben::String> skip_arr;
  BEN_TRACE_LINE(887);
  { auto __ben_iter = self.skipped_window_classes;
  for (const auto& sc : __ben_iter) {
    skip_arr.push_back(json__quote(sc));
  } }
  BEN_TRACE_LINE(889);
  ben::Array<ben::String> lay_arr;
  BEN_TRACE_LINE(890);
  { auto __ben_iter = self.layouts;
  for (const auto& l : __ben_iter) {
    lay_arr.push_back(__ben_json_val(l));
  } }
  BEN_TRACE_LINE(893);
  return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("nested_enabled"), self.nested_enabled), json__kv_bool(ben::String("nested_setup_complete"), self.nested_setup_complete), json__kv_int(ben::String("nested_animation_ms"), self.nested_animation_ms), json__kv_int(ben::String("nested_gap"), self.nested_gap), json__kv_bool(ben::String("nested_icon_only"), self.nested_icon_only), JsonHelper__kv_raw(ben::String("nested_excluded_apps"), json__arr(ex_arr)), json__kv_int(ben::String("version"), self.version), json__kv(ben::String("snap_mode"), SnapMode__mode_str(self.snap_mode)), JsonHelper__kv_raw(ben::String("modifiers"), json__arr(mod_arr)), json__kv_int(ben::String("snap_trigger_distance"), self.snap_trigger_distance), json__kv_int(ben::String("active_layout"), self.active_layout), JsonHelper__kv_raw(ben::String("layout_mru"), json__arr(mru_arr)), json__kv_bool(ben::String("layout_menu_bottom_up"), self.layout_menu_bottom_up), JsonHelper__kv_raw(ben::String("shortcut_overrides"), json__obj(so_fields)), JsonHelper__kv_raw(ben::String("display_layouts"), json__obj(dl_fields)), json__kv_int(ben::String("gap"), self.gap), json__kv_int(ben::String("outer_padding"), self.outer_padding), json__kv_bool(ben::String("enable_zone_overlay"), self.enable_zone_overlay), json__kv_bool(ben::String("enable_zone_selector"), self.enable_zone_selector), json__kv_bool(ben::String("enable_edge_snapping"), self.enable_edge_snapping), json__kv_bool(ben::String("remember_window_geometries"), self.remember_window_geometries), json__kv_bool(ben::String("keyboard_shortcuts_enabled"), self.keyboard_shortcuts_enabled), JsonHelper__kv_raw(ben::String("highlight_color"), __ben_json_val(self.highlight_color)), JsonHelper__kv_raw(ben::String("overlay_opacity"), JsonHelper__fmt_f64(self.overlay_opacity)), json__kv_bool(ben::String("show_zone_numbers"), self.show_zone_numbers), json__kv_bool(ben::String("track_layout_per_screen"), self.track_layout_per_screen), json__kv_bool(ben::String("track_layout_per_desktop"), self.track_layout_per_desktop), json__kv_bool(ben::String("auto_snap_new_windows"), self.auto_snap_new_windows), json__kv_bool(ben::String("dynamic_workspaces"), self.dynamic_workspaces), json__kv_bool(ben::String("keep_empty_middle_desktops"), self.keep_empty_middle_desktops), json__kv_bool(ben::String("macsimize_fullscreen"), self.macsimize_fullscreen), json__kv_bool(ben::String("macsimize_maximized"), self.macsimize_maximized), json__kv_bool(ben::String("macsimize_move_to_last_desktop"), self.macsimize_move_to_last_desktop), json__kv_bool(ben::String("macsimize_exclusive_desktops"), self.macsimize_exclusive_desktops), JsonHelper__kv_raw(ben::String("skipped_window_classes"), json__arr(skip_arr)), json__kv_bool(ben::String("debug"), self.debug_mode), JsonHelper__kv_raw(ben::String("layouts"), json__arr(lay_arr))));
}

ben::String Settings__pretty_json(const Settings& self) {
  BEN_TRACE_FN("Settings__pretty_json", "src/core/config.ben", 933);
  BEN_TRACE_LINE(934);
  auto raw = Settings__compact_json(self);
  BEN_TRACE_LINE(935);
  auto out = ben::String("");
  BEN_TRACE_LINE(936);
  int64_t indent = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(937);
  auto in_str = false;
  BEN_TRACE_LINE(938);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(939);
  auto n = __ben_field_or_len(raw);
  BEN_TRACE_LINE(940);
  while ((i < n)) {
    auto b = ben::str_byte_at(raw, i);
    if (in_str) {
      out += ben::str_from_byte(b);
      if (((b == static_cast<int64_t>(92LL)) && ((i + static_cast<int64_t>(1LL)) < n))) {
        i += static_cast<int64_t>(1LL);
        out += ben::str_from_byte(ben::str_byte_at(raw, i));
      } else {
        if ((b == static_cast<int64_t>(34LL))) {
          in_str = false;
        }
      }
    } else {
      if ((b == static_cast<int64_t>(34LL))) {
        in_str = true;
        out += ben::String("\"");
      } else {
        if (((b == static_cast<int64_t>(123LL)) || (b == static_cast<int64_t>(91LL)))) {
          out += ben::str_from_byte(b);
          if (((i + static_cast<int64_t>(1LL)) < n)) {
            auto nb = ben::str_byte_at(raw, (i + static_cast<int64_t>(1LL)));
            if ((((b == static_cast<int64_t>(123LL)) && (nb == static_cast<int64_t>(125LL))) || ((b == static_cast<int64_t>(91LL)) && (nb == static_cast<int64_t>(93LL))))) {
              out += ben::str_from_byte(nb);
              i += static_cast<int64_t>(2LL);
              continue;
            }
          }
          indent += static_cast<int64_t>(2LL);
          out += ben::String("\n");
          out += string__repeat(ben::String(" "), indent);
        } else {
          if (((b == static_cast<int64_t>(125LL)) || (b == static_cast<int64_t>(93LL)))) {
            indent -= static_cast<int64_t>(2LL);
            if ((indent < static_cast<int64_t>(0LL))) {
              indent = static_cast<int64_t>(0LL);
            }
            out += ben::String("\n");
            out += string__repeat(ben::String(" "), indent);
            out += ben::str_from_byte(b);
          } else {
            if ((b == static_cast<int64_t>(44LL))) {
              out += ben::String(",\n");
              out += string__repeat(ben::String(" "), indent);
            } else {
              if ((b == static_cast<int64_t>(58LL))) {
                out += ben::String(": ");
              } else {
                out += ben::str_from_byte(b);
              }
            }
          }
        }
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(979);
  return out;
}

void Settings__apply_patch(Settings& self, const ben::String& patch_raw) {
  BEN_TRACE_FN("Settings__apply_patch", "src/core/config.ben", 981);
  BEN_TRACE_LINE(982);
  auto f1 = JsonHelper__extract_field(patch_raw, ben::String("nested_enabled"));
  BEN_TRACE_LINE(983);
  if (f1.is_some()) {
    self.nested_enabled = (ben::or_else(f1, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(985);
  auto f2 = JsonHelper__extract_field(patch_raw, ben::String("nested_setup_complete"));
  BEN_TRACE_LINE(986);
  if (f2.is_some()) {
    self.nested_setup_complete = (ben::or_else(f2, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(988);
  auto f3 = JsonHelper__extract_field(patch_raw, ben::String("nested_animation_ms"));
  BEN_TRACE_LINE(989);
  if (f3.is_some()) {
    self.nested_animation_ms = string__parse_i64(ben::or_else(f3, ben::String("")), self.nested_animation_ms);
  }
  BEN_TRACE_LINE(991);
  auto f4 = JsonHelper__extract_field(patch_raw, ben::String("nested_gap"));
  BEN_TRACE_LINE(992);
  if (f4.is_some()) {
    self.nested_gap = string__parse_i64(ben::or_else(f4, ben::String("")), self.nested_gap);
  }
  BEN_TRACE_LINE(994);
  auto f5 = JsonHelper__extract_field(patch_raw, ben::String("nested_icon_only"));
  BEN_TRACE_LINE(995);
  if (f5.is_some()) {
    self.nested_icon_only = (ben::or_else(f5, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(997);
  auto f6 = JsonHelper__extract_field(patch_raw, ben::String("nested_excluded_apps"));
  BEN_TRACE_LINE(998);
  if (f6.is_some()) {
    ben::Array<ben::String> ex;
    { auto __ben_iter = JsonHelper__split_array(ben::or_else(f6, ben::String("[]")));
    for (const auto& item : __ben_iter) {
      ex.push_back(JsonHelper__unquote(item));
    } }
    self.nested_excluded_apps = ben::move(ex);
  }
  BEN_TRACE_LINE(1003);
  auto f7 = JsonHelper__extract_field(patch_raw, ben::String("version"));
  BEN_TRACE_LINE(1004);
  if (f7.is_some()) {
    self.version = string__parse_i64(ben::or_else(f7, ben::String("")), self.version);
  }
  BEN_TRACE_LINE(1006);
  auto f8 = JsonHelper__extract_field(patch_raw, ben::String("snap_mode"));
  BEN_TRACE_LINE(1007);
  if (f8.is_some()) {
    self.snap_mode = SnapMode__from_str(JsonHelper__unquote(ben::or_else(f8, ben::String(""))));
  }
  BEN_TRACE_LINE(1009);
  auto f9 = JsonHelper__extract_field(patch_raw, ben::String("modifiers"));
  BEN_TRACE_LINE(1010);
  if (f9.is_some()) {
    ben::Array<ModifierKey> ms;
    { auto __ben_iter = JsonHelper__split_array(ben::or_else(f9, ben::String("[]")));
    for (const auto& item : __ben_iter) {
      ms.push_back(ModifierKey__from_str(JsonHelper__unquote(item)));
    } }
    self.modifiers = ben::move(ms);
  }
  BEN_TRACE_LINE(1015);
  auto f10 = JsonHelper__extract_field(patch_raw, ben::String("snap_trigger_distance"));
  BEN_TRACE_LINE(1016);
  if (f10.is_some()) {
    self.snap_trigger_distance = string__parse_i64(ben::or_else(f10, ben::String("")), self.snap_trigger_distance);
  }
  BEN_TRACE_LINE(1018);
  auto f11 = JsonHelper__extract_field(patch_raw, ben::String("active_layout"));
  BEN_TRACE_LINE(1019);
  if (f11.is_some()) {
    self.active_layout = string__parse_i64(ben::or_else(f11, ben::String("")), self.active_layout);
  }
  BEN_TRACE_LINE(1021);
  auto f12 = JsonHelper__extract_field(patch_raw, ben::String("layout_mru"));
  BEN_TRACE_LINE(1022);
  if (f12.is_some()) {
    ben::Array<ben::String> mru;
    { auto __ben_iter = JsonHelper__split_array(ben::or_else(f12, ben::String("[]")));
    for (const auto& item : __ben_iter) {
      mru.push_back(JsonHelper__unquote(item));
    } }
    self.layout_mru = ben::move(mru);
  }
  BEN_TRACE_LINE(1027);
  auto f13 = JsonHelper__extract_field(patch_raw, ben::String("layout_menu_bottom_up"));
  BEN_TRACE_LINE(1028);
  if (f13.is_some()) {
    self.layout_menu_bottom_up = (ben::or_else(f13, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1030);
  auto f14 = JsonHelper__extract_field(patch_raw, ben::String("shortcut_overrides"));
  BEN_TRACE_LINE(1031);
  if (f14.is_some()) {
    self.shortcut_overrides = JsonHelper__object_entries(ben::or_else(f14, ben::String("{}")));
  }
  BEN_TRACE_LINE(1033);
  auto f15 = JsonHelper__extract_field(patch_raw, ben::String("display_layouts"));
  BEN_TRACE_LINE(1034);
  if (f15.is_some()) {
    self.display_layouts = JsonHelper__object_entries(ben::or_else(f15, ben::String("{}")));
  }
  BEN_TRACE_LINE(1036);
  auto f16 = JsonHelper__extract_field(patch_raw, ben::String("gap"));
  BEN_TRACE_LINE(1037);
  if (f16.is_some()) {
    self.gap = string__parse_i64(ben::or_else(f16, ben::String("")), self.gap);
  }
  BEN_TRACE_LINE(1039);
  auto f17 = JsonHelper__extract_field(patch_raw, ben::String("outer_padding"));
  BEN_TRACE_LINE(1040);
  if (f17.is_some()) {
    self.outer_padding = string__parse_i64(ben::or_else(f17, ben::String("")), self.outer_padding);
  }
  BEN_TRACE_LINE(1042);
  auto f18 = JsonHelper__extract_field(patch_raw, ben::String("enable_zone_overlay"));
  BEN_TRACE_LINE(1043);
  if (f18.is_some()) {
    self.enable_zone_overlay = (ben::or_else(f18, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1045);
  auto f19 = JsonHelper__extract_field(patch_raw, ben::String("enable_zone_selector"));
  BEN_TRACE_LINE(1046);
  if (f19.is_some()) {
    self.enable_zone_selector = (ben::or_else(f19, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1048);
  auto f20 = JsonHelper__extract_field(patch_raw, ben::String("enable_edge_snapping"));
  BEN_TRACE_LINE(1049);
  if (f20.is_some()) {
    self.enable_edge_snapping = (ben::or_else(f20, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1051);
  auto f21 = JsonHelper__extract_field(patch_raw, ben::String("remember_window_geometries"));
  BEN_TRACE_LINE(1052);
  if (f21.is_some()) {
    self.remember_window_geometries = (ben::or_else(f21, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1054);
  auto f22 = JsonHelper__extract_field(patch_raw, ben::String("keyboard_shortcuts_enabled"));
  BEN_TRACE_LINE(1055);
  if (f22.is_some()) {
    self.keyboard_shortcuts_enabled = (ben::or_else(f22, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1057);
  auto f23 = JsonHelper__extract_field(patch_raw, ben::String("highlight_color"));
  BEN_TRACE_LINE(1058);
  if (f23.is_some()) {
    self.highlight_color = RgbColor__parse_color(ben::or_else(f23, ben::String("{}")));
  }
  BEN_TRACE_LINE(1060);
  auto f24 = JsonHelper__extract_field(patch_raw, ben::String("overlay_opacity"));
  BEN_TRACE_LINE(1061);
  if (f24.is_some()) {
    self.overlay_opacity = JsonHelper__parse_f64(ben::or_else(f24, ben::String("")), self.overlay_opacity);
  }
  BEN_TRACE_LINE(1063);
  auto f25 = JsonHelper__extract_field(patch_raw, ben::String("show_zone_numbers"));
  BEN_TRACE_LINE(1064);
  if (f25.is_some()) {
    self.show_zone_numbers = (ben::or_else(f25, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1066);
  auto f26 = JsonHelper__extract_field(patch_raw, ben::String("track_layout_per_screen"));
  BEN_TRACE_LINE(1067);
  if (f26.is_some()) {
    self.track_layout_per_screen = (ben::or_else(f26, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1069);
  auto f27 = JsonHelper__extract_field(patch_raw, ben::String("track_layout_per_desktop"));
  BEN_TRACE_LINE(1070);
  if (f27.is_some()) {
    self.track_layout_per_desktop = (ben::or_else(f27, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1072);
  auto f28 = JsonHelper__extract_field(patch_raw, ben::String("auto_snap_new_windows"));
  BEN_TRACE_LINE(1073);
  if (f28.is_some()) {
    self.auto_snap_new_windows = (ben::or_else(f28, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1075);
  auto f29 = JsonHelper__extract_field(patch_raw, ben::String("dynamic_workspaces"));
  BEN_TRACE_LINE(1076);
  if (f29.is_some()) {
    self.dynamic_workspaces = (ben::or_else(f29, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1078);
  auto f30 = JsonHelper__extract_field(patch_raw, ben::String("keep_empty_middle_desktops"));
  BEN_TRACE_LINE(1079);
  if (f30.is_some()) {
    self.keep_empty_middle_desktops = (ben::or_else(f30, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1081);
  auto f31 = JsonHelper__extract_field(patch_raw, ben::String("macsimize_fullscreen"));
  BEN_TRACE_LINE(1082);
  if (f31.is_some()) {
    self.macsimize_fullscreen = (ben::or_else(f31, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1084);
  auto f32 = JsonHelper__extract_field(patch_raw, ben::String("macsimize_maximized"));
  BEN_TRACE_LINE(1085);
  if (f32.is_some()) {
    self.macsimize_maximized = (ben::or_else(f32, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1087);
  auto f33 = JsonHelper__extract_field(patch_raw, ben::String("macsimize_move_to_last_desktop"));
  BEN_TRACE_LINE(1088);
  if (f33.is_some()) {
    self.macsimize_move_to_last_desktop = (ben::or_else(f33, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1090);
  auto f34 = JsonHelper__extract_field(patch_raw, ben::String("macsimize_exclusive_desktops"));
  BEN_TRACE_LINE(1091);
  if (f34.is_some()) {
    self.macsimize_exclusive_desktops = (ben::or_else(f34, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1093);
  auto f35 = JsonHelper__extract_field(patch_raw, ben::String("skipped_window_classes"));
  BEN_TRACE_LINE(1094);
  if (f35.is_some()) {
    ben::Array<ben::String> sk;
    { auto __ben_iter = JsonHelper__split_array(ben::or_else(f35, ben::String("[]")));
    for (const auto& item : __ben_iter) {
      sk.push_back(JsonHelper__unquote(item));
    } }
    self.skipped_window_classes = ben::move(sk);
  }
  BEN_TRACE_LINE(1099);
  auto f36 = JsonHelper__extract_field(patch_raw, ben::String("debug"));
  BEN_TRACE_LINE(1100);
  if (f36.is_some()) {
    self.debug_mode = (ben::or_else(f36, ben::String("")).trim() == ben::String("true"));
  }
  BEN_TRACE_LINE(1102);
  auto f37 = JsonHelper__extract_field(patch_raw, ben::String("layouts"));
  BEN_TRACE_LINE(1103);
  if (f37.is_some()) {
    ben::Array<Layout> lays;
    int64_t li = static_cast<int64_t>(0LL);
    { auto __ben_iter = JsonHelper__split_array(ben::or_else(f37, ben::String("[]")));
    for (const auto& item : __ben_iter) {
      lays.push_back(Layout__parse_layout(item, li));
      li += static_cast<int64_t>(1LL);
    } }
    self.layouts = ben::move(lays);
  }
  BEN_TRACE_LINE(1110);
  Settings__normalize(self);
}

ben::Result<Settings, ben::String> Settings__parse_settings(const ben::String& raw) {
  BEN_TRACE_FN("Settings__parse_settings", "src/core/config.ben", 1112);
  BEN_TRACE_LINE(1113);
  auto parsed = json__parse(raw);
  BEN_TRACE_LINE(1114);
  if ((!parsed.found)) {
    return __ben_try_err(ben::String("empty JSON settings"));
  }
  BEN_TRACE_LINE(1116);
  auto t = parsed.raw.trim();
  BEN_TRACE_LINE(1117);
  if ((!ben::str_starts_with(t, ben::String("{")))) {
    return __ben_try_err(ben::String("settings JSON must be an object"));
  }
  BEN_TRACE_LINE(1119);
  auto s = Settings__default_settings();
  BEN_TRACE_LINE(1120);
  Settings__apply_patch(s, t);
  BEN_TRACE_LINE(1121);
  return s;
}

ben::String Settings__xdg_config_home() {
  BEN_TRACE_FN("Settings__xdg_config_home", "src/core/config.ben", 1123);
  BEN_TRACE_LINE(1124);
  auto cfg_env = env__get_env_or(ben::String("XDG_CONFIG_HOME"), ben::String(""));
  BEN_TRACE_LINE(1125);
  if ((!cfg_env.empty())) {
    return cfg_env;
  }
  BEN_TRACE_LINE(1127);
  auto home = env__get_env_or(ben::String("HOME"), ben::String("/home/ben"));
  BEN_TRACE_LINE(1128);
  return (ben::to_str(home) + ben::String("/.config"));
}

ben::String Settings__xdg_data_home() {
  BEN_TRACE_FN("Settings__xdg_data_home", "src/core/config.ben", 1130);
  BEN_TRACE_LINE(1131);
  auto dat_env = env__get_env_or(ben::String("XDG_DATA_HOME"), ben::String(""));
  BEN_TRACE_LINE(1132);
  if ((!dat_env.empty())) {
    return dat_env;
  }
  BEN_TRACE_LINE(1134);
  auto home = env__get_env_or(ben::String("HOME"), ben::String("/home/ben"));
  BEN_TRACE_LINE(1135);
  return (ben::to_str(home) + ben::String("/.local/share"));
}

ben::String Settings__settings_path() {
  BEN_TRACE_FN("Settings__settings_path", "src/core/config.ben", 1137);
  BEN_TRACE_LINE(1138);
  return (ben::to_str(Settings__xdg_config_home()) + ben::String("/fanzyzones-kde/settings.json"));
}

ben::Result<Settings, ben::String> Settings__load_or_default() {
  BEN_TRACE_FN("Settings__load_or_default", "src/core/config.ben", 1140);
  BEN_TRACE_LINE(1141);
  auto sp = Settings__settings_path();
  BEN_TRACE_LINE(1142);
  if ((!fs__path_exists(sp))) {
    return Settings__default_settings();
  }
  BEN_TRACE_LINE(1144);
  auto raw = fs__read_text(sp).value_or(ben::String("__READ_ERR__"));
  BEN_TRACE_LINE(1145);
  if ((raw == ben::String("__READ_ERR__"))) {
    return __ben_try_err((ben::String("read ") + ben::to_str(sp)));
  }
  BEN_TRACE_LINE(1147);
  return Settings__parse_settings(raw);
}

ben::Result<ben::String, ben::String> Settings__save(const Settings& self) {
  BEN_TRACE_FN("Settings__save", "src/core/config.ben", 1149);
  BEN_TRACE_LINE(1150);
  auto sp = Settings__settings_path();
  BEN_TRACE_LINE(1151);
  (void)(fs__mkdir_p(fs__parent_dir(sp)));
  BEN_TRACE_LINE(1152);
  auto norm = self;
  BEN_TRACE_LINE(1153);
  Settings__normalize(norm);
  BEN_TRACE_LINE(1154);
  auto res = fs__write_text(sp, (Settings__pretty_json(norm) + ben::String("\n")));
  BEN_TRACE_LINE(1155);
  if ((!static_cast<bool>(res))) {
    return __ben_try_err((ben::String("write ") + ben::to_str(sp)));
  }
  BEN_TRACE_LINE(1157);
  return sp;
}

ben::Result<Settings, ben::String> Settings__import_from(const ben::String& path) {
  BEN_TRACE_FN("Settings__import_from", "src/core/config.ben", 1159);
  BEN_TRACE_LINE(1160);
  auto raw = fs__read_text(path).value_or(ben::String("__READ_ERR__"));
  BEN_TRACE_LINE(1161);
  if ((raw == ben::String("__READ_ERR__"))) {
    return __ben_try_err((ben::String("read ") + ben::to_str(path)));
  }
  BEN_TRACE_LINE(1163);
  return Settings__parse_settings(raw);
}

