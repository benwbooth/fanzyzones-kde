#include "ben_common.hpp"

void print_usage() {
  BEN_TRACE_FN("print_usage", "src/main.ben", 13);
  BEN_TRACE_LINE(14);
  ben::print(ben::String("FanzyZones 0.3.1 — Pure-BenLang Zone Tiling & Nested Workspace Manager\n\nUsage: fanzyzones_ben [OPTIONS] [COMMAND]\n\nOptions:\n  -h, --help       Print help\n  -V, --version    Print version\n\nCommands:\n  config-path      Print the settings file path\n  print-config     Print the current settings JSON\n  reset-config     Replace settings with defaults\n  import-config    Import settings and layouts from a JSON file\n  state-json       Print applet state JSON\n  invoke-action    Invoke a visual-menu JSON action and print updated state JSON\n  set-layout       Select the active layout by index, id, or name\n  snap-zone        Snap the focused window to a one-based zone\n  shortcuts        Print FanzyZones global shortcuts as JSON\n  set-shortcut     Rebind a FanzyZones shortcut by id\n  write-config     Write current JSON settings into KWin script config (kwinrc)\n  reload-kwin      Ask KWin to reconfigure\n  install          Install or upgrade Plasma integration, D-Bus service, and KWin config\n  install-plasmoid Install Plasma applet / D-Bus service / fanzyzones:// handler\n  disable          Disable the KWin script and nested workspace\n  workspace        Control the nested workspace (status, enable, disable, save-view, load-view, ...)\n  handle-url       Handle an allowlisted fanzyzones:// command URL\n  diagnostics      Prepare a local problem-report draft JSON\n  check-updates    Check the latest stable release\n  serve-workspace  Run D-Bus workspace persistence helper"));
}

ben::String applet_state_json(const Settings& settings, const ben::String& status_txt) {
  BEN_TRACE_FN("applet_state_json", "src/main.ben", 46);
  BEN_TRACE_LINE(47);
  return json__obj(ben::make_arr_or_tup(JsonHelper__kv_raw(ben::String("settings"), Settings__compact_json(settings)), json__kv(ben::String("status"), status_txt), json__kv(ben::String("trayIconSource"), ben::String("")), json__kv(ben::String("service"), KwinBridge__dbus_service()), json__kv(ben::String("path"), KwinBridge__dbus_path()), json__kv(ben::String("interface"), KwinBridge__dbus_interface())));
}

ben::Result<ben::String, ben::String> invoke_action_payload(const ben::String& payload) {
  BEN_TRACE_FN("invoke_action_payload", "src/main.ben", 56);
  BEN_TRACE_LINE(57);
  auto p = payload.trim();
  BEN_TRACE_LINE(58);
  if ((!ben::str_starts_with(p, ben::String("{")))) {
    return __ben_try_err(ben::String("invoke-action payload must be a JSON object"));
  }
  BEN_TRACE_LINE(60);
  auto act = JsonHelper__unquote(ben::or_else(JsonHelper__extract_field(p, ben::String("action")), ben::String("")));
  BEN_TRACE_LINE(61);
  if (act.empty()) {
    return __ben_try_err(ben::String("missing action in payload"));
  }
  BEN_TRACE_LINE(64);
  if ((act == ben::String("workspace"))) {
    auto cmd_raw = ben::or_else(JsonHelper__extract_field(p, ben::String("command")), ben::String("{}"));
    (void)((WorkspaceStore__dispatch(cmd_raw)).unwrap());
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    return applet_state_json(s, ben::String("Nested workspace ready"));
  }
  BEN_TRACE_LINE(70);
  auto settings = Settings__load_or_default().value_or(Settings__default_settings());
  BEN_TRACE_LINE(72);
  if ((act == ben::String("setLayout"))) {
    auto lay_idx = string__parse_i64(ben::or_else(JsonHelper__extract_field(p, ben::String("layout")), ben::String("-1")), (-static_cast<int64_t>(1LL)));
    if (((lay_idx < static_cast<int64_t>(0LL)) || (lay_idx >= __ben_field_or_len(settings.layouts)))) {
      return __ben_try_err((ben::String("layout ") + ben::to_str((lay_idx + static_cast<int64_t>(1LL))) + ben::String(" does not exist")));
    }
    auto disp_opt = JsonHelper__extract_field(p, ben::String("display"));
    if (disp_opt.is_some()) {
      auto disp = JsonHelper__unquote(ben::or_else(disp_opt, ben::String("")));
      if ((!disp.empty())) {
        Settings__set_display_layout(settings, disp, settings.layouts[lay_idx].id);
      }
    }
    settings.active_layout = lay_idx;
    (void)((Settings__save(settings)).unwrap());
    KwinBridge__write_settings(settings);
    (void)(KwinBridge__set_runtime_layout(lay_idx));
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(87);
  if ((act == ben::String("syncActiveLayout"))) {
    auto lay_idx = string__parse_i64(ben::or_else(JsonHelper__extract_field(p, ben::String("layout")), ben::String("-1")), (-static_cast<int64_t>(1LL)));
    if (((lay_idx < static_cast<int64_t>(0LL)) || (lay_idx >= __ben_field_or_len(settings.layouts)))) {
      return __ben_try_err((ben::String("layout ") + ben::to_str((lay_idx + static_cast<int64_t>(1LL))) + ben::String(" does not exist")));
    }
    settings.active_layout = ben::move(lay_idx);
    (void)((Settings__save(settings)).unwrap());
    KwinBridge__write_settings(settings);
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(96);
  if ((act == ben::String("updateSettings"))) {
    auto patch_raw = ben::or_else(JsonHelper__extract_field(p, ben::String("patch")), ben::String("{}"));
    Settings__apply_patch(settings, patch_raw);
    (void)((Settings__save(settings)).unwrap());
    KwinBridge__write_settings(settings);
    (void)(KwinBridge__reload_kwin());
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(104);
  if ((act == ben::String("snap"))) {
    auto lay_idx = string__parse_i64(ben::or_else(JsonHelper__extract_field(p, ben::String("layout")), ben::to_str(settings.active_layout)), settings.active_layout);
    auto zone_idx = string__parse_i64(ben::or_else(JsonHelper__extract_field(p, ben::String("zone")), ben::String("0")), static_cast<int64_t>(0LL));
    (void)((SnapEngine__snap_to_zone(settings, lay_idx, zone_idx)).unwrap());
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(110);
  if ((act == ben::String("setSnapMode"))) {
    auto mstr = JsonHelper__unquote(ben::or_else(JsonHelper__extract_field(p, ben::String("mode")), ben::String("modifier")));
    settings.snap_mode = SnapMode__from_str(mstr);
    (void)((Settings__save(settings)).unwrap());
    KwinBridge__write_settings(settings);
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(117);
  if ((act == ben::String("saveLayout"))) {
    auto res_raw = ben::or_else(JsonHelper__extract_field(p, ben::String("result")), ben::String("{}"));
    auto nm = JsonHelper__unquote(ben::or_else(JsonHelper__extract_field(res_raw, ben::String("name")), ben::String("My Layout")));
    nm = nm.trim();
    if (nm.empty()) {
      nm = ben::String("My Layout");
    }
    auto lid = JsonHelper__unquote(ben::or_else(JsonHelper__extract_field(res_raw, ben::String("id")), ben::String("")));
    if ((lid.empty() || (lid == ben::String("null")))) {
      lid = (ben::String("custom.") + ben::to_str(time__now_millis().value));
    }
    auto z_arr_raw = ben::or_else(JsonHelper__extract_field(res_raw, ben::String("zones")), ben::String("[]"));
    ben::Array<Zone> zs;
    int64_t zi = static_cast<int64_t>(0LL);
    { auto __ben_iter = JsonHelper__split_array(z_arr_raw);
    for (const auto& zobj : __ben_iter) {
      zs.push_back(Zone__parse_zone(zobj, zi));
      zi += static_cast<int64_t>(1LL);
    } }
    if (zs.empty()) {
      return __ben_try_err(ben::String("layout editor returned no zones"));
    }
    Settings__upsert_layout(settings, Layout__custom(lid, nm, zs));
    (void)((Settings__save(settings)).unwrap());
    KwinBridge__write_settings(settings);
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(139);
  if ((act == ben::String("deleteLayout"))) {
    auto lay_idx = string__parse_i64(ben::or_else(JsonHelper__extract_field(p, ben::String("layout")), ben::String("-1")), (-static_cast<int64_t>(1LL)));
    (void)((Settings__delete_custom_layout(settings, lay_idx)).unwrap());
    (void)((Settings__save(settings)).unwrap());
    KwinBridge__write_settings(settings);
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(146);
  if ((act == ben::String("sync"))) {
    (void)(KwinBridge__sync(settings, true));
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(150);
  if ((act == ben::String("reloadSettings"))) {
    KwinBridge__write_settings(settings);
    (void)(KwinBridge__reload_kwin());
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(155);
  if ((act == ben::String("reloadKwin"))) {
    (void)(KwinBridge__reload_kwin());
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(159);
  if (((((((act == ben::String("previousZone")) || (act == ben::String("nextZone"))) || (act == ben::String("openSettings"))) || (act == ben::String("revealConfig"))) || (act == ben::String("about"))) || (act == ben::String("debugPlacement")))) {
    return applet_state_json(settings, ben::String("KWin integration ready"));
  }
  BEN_TRACE_LINE(162);
  BEN_TRACE_LINE(162);
  return __ben_try_err((ben::String("unknown visual menu action '") + ben::to_str(act) + ben::String("'")));
}

bool has_flag(const ben::Array<ben::String>& args, const ben::String& flag) {
  BEN_TRACE_FN("has_flag", "src/main.ben", 164);
  BEN_TRACE_LINE(165);
  { auto __ben_iter = args;
  for (const auto& a : __ben_iter) {
    if ((a == flag)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(168);
  return false;
}

ben::Option<ben::String> flag_value(const ben::Array<ben::String>& args, const ben::String& flag) {
  BEN_TRACE_FN("flag_value", "src/main.ben", 170);
  BEN_TRACE_LINE(171);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(172);
  while ((i < __ben_field_or_len(args))) {
    if (((args[i] == flag) && ((i + static_cast<int64_t>(1LL)) < __ben_field_or_len(args)))) {
      return ben::some(args[(i + static_cast<int64_t>(1LL))]);
    } else {
      if (ben::str_starts_with(args[i], (ben::to_str(flag) + ben::String("=")))) {
        return ben::some(ben::ben_slice(args[i], (__ben_field_or_len(flag) + static_cast<int64_t>(1LL)), static_cast<int64_t>(args[i].size())));
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(178);
  return ben::None;
}

int64_t run_cli(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("run_cli", "src/main.ben", 180);
  BEN_TRACE_LINE(181);
  auto cmd = ben::get_idx<0>(args);
  BEN_TRACE_LINE(183);
  if ((((cmd == ben::String("--help")) || (cmd == ben::String("-h"))) || (cmd == ben::String("help")))) {
    print_usage();
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(187);
  if ((((cmd == ben::String("--version")) || (cmd == ben::String("-V"))) || (cmd == ben::String("version")))) {
    ben::print(ben::String("fanzyzones_ben 0.3.1"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(191);
  if ((cmd == ben::String("config-path"))) {
    ben::print(Settings__settings_path());
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(195);
  if ((cmd == ben::String("print-config"))) {
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    ben::print(Settings__pretty_json(s));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(200);
  if ((cmd == ben::String("reset-config"))) {
    auto s = Settings__default_settings();
    auto res = Settings__save(s);
    if ((!static_cast<bool>(res))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(res))));
      return static_cast<int64_t>(1LL);
    }
    ben::print((ben::String("Wrote ") + ben::to_str(res.value_or(ben::String("")))));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(209);
  if ((cmd == ben::String("import-config"))) {
    if ((__ben_field_or_len(args) < static_cast<int64_t>(2LL))) {
      ben::print(ben::String("error: import-config requires <path>"));
      return static_cast<int64_t>(1LL);
    }
    auto imp = Settings__import_from(ben::get_idx<1>(args));
    if ((!static_cast<bool>(imp))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(imp))));
      return static_cast<int64_t>(1LL);
    }
    auto s = imp.value_or(Settings__default_settings());
    auto sv = Settings__save(s);
    if ((!static_cast<bool>(sv))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(sv))));
      return static_cast<int64_t>(1LL);
    }
    ben::print((ben::String("Imported ") + ben::to_str(sv.value_or(ben::String("")))));
    if (has_flag(args, ben::String("--sync"))) {
      (void)(KwinBridge__sync(s, true));
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(227);
  if ((cmd == ben::String("state-json"))) {
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    (void)(Settings__save(s));
    auto st = ben::String("KWin integration ready");
    if (has_flag(args, ben::String("--sync"))) {
      st = KwinBridge__sync(s, true);
    }
    ben::print(applet_state_json(s, st));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(236);
  if ((cmd == ben::String("invoke-action"))) {
    if ((__ben_field_or_len(args) < static_cast<int64_t>(2LL))) {
      ben::print(ben::String("error: invoke-action requires <payload>"));
      return static_cast<int64_t>(1LL);
    }
    auto res = invoke_action_payload(ben::get_idx<1>(args));
    if ((!static_cast<bool>(res))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(res))));
      return static_cast<int64_t>(1LL);
    }
    ben::print(res.value_or(ben::String("")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(247);
  if ((cmd == ben::String("set-layout"))) {
    if ((__ben_field_or_len(args) < static_cast<int64_t>(2LL))) {
      ben::print(ben::String("error: set-layout requires <layout>"));
      return static_cast<int64_t>(1LL);
    }
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    auto idx_res = Settings__resolve_layout(s, ben::get_idx<1>(args));
    if ((!static_cast<bool>(idx_res))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(idx_res))));
      return static_cast<int64_t>(1LL);
    }
    s.active_layout = idx_res.value_or(static_cast<int64_t>(0LL));
    Settings__normalize(s);
    auto sv = Settings__save(s);
    if ((!static_cast<bool>(sv))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(sv))));
      return static_cast<int64_t>(1LL);
    }
    ben::print((ben::String("Selected ") + ben::to_str(Settings__active_layout_name(s)) + ben::String(" in ") + ben::to_str(sv.value_or(ben::String("")))));
    if (has_flag(args, ben::String("--sync"))) {
      (void)(KwinBridge__sync(s, true));
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(267);
  if ((cmd == ben::String("snap-zone"))) {
    if ((__ben_field_or_len(args) < static_cast<int64_t>(2LL))) {
      ben::print(ben::String("error: snap-zone requires <zone>"));
      return static_cast<int64_t>(1LL);
    }
    auto z_one = string__parse_i64(ben::get_idx<1>(args), static_cast<int64_t>(0LL));
    if ((z_one <= static_cast<int64_t>(0LL))) {
      ben::print(ben::String("error: zone must be 1 or greater"));
      return static_cast<int64_t>(1LL);
    }
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    auto lay_idx = s.active_layout;
    auto lay_opt = flag_value(args, ben::String("--layout"));
    if (lay_opt.is_some()) {
      auto lr = Settings__resolve_layout(s, ben::or_else(lay_opt, ben::String("")));
      if ((!static_cast<bool>(lr))) {
        ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(lr))));
        return static_cast<int64_t>(1LL);
      }
      lay_idx = lr.value_or(static_cast<int64_t>(0LL));
    }
    auto sr = SnapEngine__snap_to_zone(s, lay_idx, (z_one - static_cast<int64_t>(1LL)));
    if ((!static_cast<bool>(sr))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(sr))));
      return static_cast<int64_t>(1LL);
    }
    ben::print(sr.value_or(ben::String("")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(291);
  if ((cmd == ben::String("shortcuts"))) {
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    ben::print(ShortcutCatalog__shortcuts_json(s));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(296);
  if ((cmd == ben::String("set-shortcut"))) {
    if ((__ben_field_or_len(args) < static_cast<int64_t>(3LL))) {
      ben::print(ben::String("error: set-shortcut requires <id> <sequence>"));
      return static_cast<int64_t>(1LL);
    }
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    auto r = ShortcutCatalog__set_foreign_shortcut(s, ben::get_idx<1>(args), ben::get_idx<2>(args));
    if ((!static_cast<bool>(r))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(r))));
      return static_cast<int64_t>(1LL);
    }
    ben::print((ben::String("Updated shortcut ") + ben::to_str(ben::get_idx<1>(args)) + ben::String(" -> ") + ben::to_str(ben::get_idx<2>(args))));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(308);
  if ((cmd == ben::String("write-config"))) {
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    (void)(Settings__save(s));
    KwinBridge__write_settings(s);
    ben::print((ben::String("Wrote KWin config to ") + ben::to_str(KwinBridge__kwinrc_path())));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(315);
  if ((cmd == ben::String("reload-kwin"))) {
    ben::print(KwinBridge__reload_kwin());
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(319);
  if ((cmd == ben::String("install"))) {
    ben::print(KwinBridge__install_all(has_flag(args, ben::String("--reload"))));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(323);
  if ((cmd == ben::String("install-plasmoid"))) {
    ben::print(KwinBridge__install_plasmoid());
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(327);
  if ((cmd == ben::String("disable"))) {
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    if (s.nested_enabled) {
      (void)(WorkspaceStore__dispatch(ben::String("{\"action\":\"disable\"}")));
    }
    ben::print(KwinBridge__disable_script());
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(334);
  if ((cmd == ben::String("workspace"))) {
    if ((__ben_field_or_len(args) < static_cast<int64_t>(2LL))) {
      ben::print(ben::String("error: workspace requires <action>"));
      return static_cast<int64_t>(1LL);
    }
    auto wact = ben::get_idx<1>(args);
    if ((!WorkspaceStore__is_valid_action(wact))) {
      ben::print((ben::String("error: unknown workspace action '") + ben::to_str(wact) + ben::String("'")));
      return static_cast<int64_t>(1LL);
    }
    ben::Array<ben::String> fields = [&]() { auto _v0 = json__kv(ben::String("action"), wact); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    auto disp_o = flag_value(args, ben::String("--display"));
    if (disp_o.is_some()) {
      fields.push_back(json__kv(ben::String("display"), ben::or_else(disp_o, ben::String(""))));
    }
    auto slot_o = flag_value(args, ben::String("--slot"));
    if (slot_o.is_some()) {
      auto sl = string__parse_i64(ben::or_else(slot_o, ben::String("0")), static_cast<int64_t>(0LL));
      if (((sl < static_cast<int64_t>(1LL)) || (sl > static_cast<int64_t>(9LL)))) {
        ben::print(ben::String("error: slot must be 1 through 9"));
        return static_cast<int64_t>(1LL);
      }
      fields.push_back(json__kv_int(ben::String("slot"), sl));
    }
    auto win_o = flag_value(args, ben::String("--window"));
    if (win_o.is_some()) {
      fields.push_back(json__kv(ben::String("window"), ben::or_else(win_o, ben::String(""))));
    }
    auto tgt_o = flag_value(args, ben::String("--target"));
    if (tgt_o.is_some()) {
      fields.push_back(json__kv(ben::String("target"), ben::or_else(tgt_o, ben::String(""))));
    }
    auto edge_o = flag_value(args, ben::String("--edge"));
    if (edge_o.is_some()) {
      fields.push_back(json__kv(ben::String("edge"), ben::or_else(edge_o, ben::String(""))));
    }
    if (has_flag(args, ben::String("--group"))) {
      fields.push_back(json__kv_bool(ben::String("group"), true));
    }
    auto app_o = flag_value(args, ben::String("--app"));
    if (app_o.is_some()) {
      fields.push_back(json__kv(ben::String("app"), ben::or_else(app_o, ben::String(""))));
    }
    auto rect_o = flag_value(args, ben::String("--rect"));
    if (rect_o.is_some()) {
      auto pr = WorkspaceStore__parse_url((ben::String("fanzyzones://frame?rect=") + ben::to_str(ben::or_else(rect_o, ben::String("")))));
      if ((!static_cast<bool>(pr))) {
        ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(pr))));
        return static_cast<int64_t>(1LL);
      }
      auto r_val = ben::or_else(JsonHelper__extract_field(pr.value_or(ben::String("{}")), ben::String("rect")), ben::String("{}"));
      fields.push_back(JsonHelper__kv_raw(ben::String("rect"), r_val));
    }
    auto dr = WorkspaceStore__dispatch(json__obj(fields));
    if ((!static_cast<bool>(dr))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(dr))));
      return static_cast<int64_t>(1LL);
    }
    ben::print(dr.value_or(ben::String("")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(382);
  if ((cmd == ben::String("handle-url"))) {
    if ((__ben_field_or_len(args) < static_cast<int64_t>(2LL))) {
      ben::print(ben::String("error: handle-url requires <url>"));
      return static_cast<int64_t>(1LL);
    }
    auto pr = WorkspaceStore__parse_url(ben::get_idx<1>(args));
    if ((!static_cast<bool>(pr))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(pr))));
      return static_cast<int64_t>(1LL);
    }
    auto dr = WorkspaceStore__dispatch(pr.value_or(ben::String("{}")));
    if ((!static_cast<bool>(dr))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(dr))));
      return static_cast<int64_t>(1LL);
    }
    ben::print(dr.value_or(ben::String("")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(397);
  if ((cmd == ben::String("diagnostics"))) {
    auto s = Settings__load_or_default().value_or(Settings__default_settings());
    ben::print(WorkspaceStore__diagnostics_json(s));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(402);
  if ((cmd == ben::String("check-updates"))) {
    auto ur = WorkspaceStore__check_updates_json();
    if ((!static_cast<bool>(ur))) {
      ben::print((ben::String("error: ") + ben::to_str(ben::RsValue::field_or_error(ur))));
      return static_cast<int64_t>(1LL);
    }
    ben::print(ur.value_or(ben::String("")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(410);
  if ((cmd == ben::String("serve-workspace"))) {
    ben::print((ben::String("{\"service\":\"") + ben::to_str(KwinBridge__dbus_service()) + ben::String("\",\"path\":\"") + ben::to_str(KwinBridge__dbus_path()) + ben::String("\",\"status\":\"ready\"}")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(414);
  ben::print((ben::String("error: unrecognized subcommand '") + ben::to_str(cmd) + ben::String("' (try --help)")));
  BEN_TRACE_LINE(415);
  return static_cast<int64_t>(1LL);
}

void sync_settings_to_ui(const Settings& s, FanzyAppState& st) {
  BEN_TRACE_FN("sync_settings_to_ui", "src/main.ben", 417);
  BEN_TRACE_LINE(418);
  ben::Array<UiLayout> ui_lays;
  BEN_TRACE_LINE(419);
  { auto __ben_iter = s.layouts;
  for (const auto& l : __ben_iter) {
    ben::Array<UiZone> ui_zs;
    { auto __ben_iter = l.zones;
    for (const auto& z : __ben_iter) {
      ui_zs.push_back(UiZone{z.id, z.name, z.x, z.y, z.width, z.height});
    } }
    ui_lays.push_back(UiLayout{l.id, l.name, l.is_built_in, l.padding, ui_zs});
  } }
  BEN_TRACE_LINE(424);
  st.layouts = ben::move(ui_lays);
  BEN_TRACE_LINE(425);
  st.ordered_indexes = Settings__ordered_layout_indexes(s);
  BEN_TRACE_LINE(426);
  st.active_layout = s.active_layout;
  BEN_TRACE_LINE(427);
  st.display_active_layout = Settings__layout_index_for_display(s, st.target_display);
  BEN_TRACE_LINE(428);
  st.snap_mode = SnapMode__mode_str(s.snap_mode);
  BEN_TRACE_LINE(429);
  st.snap_trigger_distance = s.snap_trigger_distance;
  BEN_TRACE_LINE(430);
  st.gap = s.gap;
  BEN_TRACE_LINE(431);
  st.outer_padding = s.outer_padding;
  BEN_TRACE_LINE(432);
  st.overlay_opacity = s.overlay_opacity;
  BEN_TRACE_LINE(433);
  auto rgb = RgbColor__to_rgb255(s.highlight_color);
  BEN_TRACE_LINE(434);
  st.accent_r = ben::get_idx<0>(rgb);
  BEN_TRACE_LINE(435);
  st.accent_g = ben::get_idx<1>(rgb);
  BEN_TRACE_LINE(436);
  st.accent_b = ben::get_idx<2>(rgb);
  BEN_TRACE_LINE(437);
  st.show_zone_numbers = s.show_zone_numbers;
  BEN_TRACE_LINE(438);
  st.enable_zone_overlay = s.enable_zone_overlay;
  BEN_TRACE_LINE(439);
  st.enable_zone_selector = s.enable_zone_selector;
  BEN_TRACE_LINE(440);
  st.track_layout_per_screen = s.track_layout_per_screen;
  BEN_TRACE_LINE(441);
  st.track_layout_per_desktop = s.track_layout_per_desktop;
  BEN_TRACE_LINE(442);
  st.keyboard_shortcuts_enabled = s.keyboard_shortcuts_enabled;
  BEN_TRACE_LINE(443);
  st.macsimize_maximized = s.macsimize_maximized;
  BEN_TRACE_LINE(444);
  st.layout_menu_bottom_up = s.layout_menu_bottom_up;
  BEN_TRACE_LINE(445);
  st.nested_enabled = s.nested_enabled;
  BEN_TRACE_LINE(446);
  st.nested_setup_complete = s.nested_setup_complete;
  BEN_TRACE_LINE(447);
  st.settings_path = Settings__settings_path();
  BEN_TRACE_LINE(449);
  ben::Array<UiShortcut> ui_scs;
  BEN_TRACE_LINE(450);
  { auto __ben_iter = ShortcutCatalog__read_shortcuts(s);
  for (const auto& d : __ben_iter) {
    ui_scs.push_back(UiShortcut{d.id, d.friendly, d.sequence});
  } }
  BEN_TRACE_LINE(452);
  st.shortcuts = ben::move(ui_scs);
}

void sync_ui_to_settings(const FanzyAppState& st, Settings& s) {
  BEN_TRACE_FN("sync_ui_to_settings", "src/main.ben", 454);
  BEN_TRACE_LINE(455);
  s.active_layout = st.active_layout;
  BEN_TRACE_LINE(456);
  s.snap_mode = SnapMode__from_str(st.snap_mode);
  BEN_TRACE_LINE(457);
  s.snap_trigger_distance = st.snap_trigger_distance;
  BEN_TRACE_LINE(458);
  s.gap = st.gap;
  BEN_TRACE_LINE(459);
  s.outer_padding = st.outer_padding;
  BEN_TRACE_LINE(460);
  s.overlay_opacity = st.overlay_opacity;
  BEN_TRACE_LINE(461);
  s.highlight_color = RgbColor{(static_cast<double>(st.accent_r) / 255.0), (static_cast<double>(st.accent_g) / 255.0), (static_cast<double>(st.accent_b) / 255.0)};
  BEN_TRACE_LINE(462);
  s.show_zone_numbers = st.show_zone_numbers;
  BEN_TRACE_LINE(463);
  s.enable_zone_overlay = st.enable_zone_overlay;
  BEN_TRACE_LINE(464);
  s.enable_zone_selector = st.enable_zone_selector;
  BEN_TRACE_LINE(465);
  s.track_layout_per_screen = st.track_layout_per_screen;
  BEN_TRACE_LINE(466);
  s.track_layout_per_desktop = st.track_layout_per_desktop;
  BEN_TRACE_LINE(467);
  s.keyboard_shortcuts_enabled = st.keyboard_shortcuts_enabled;
  BEN_TRACE_LINE(468);
  s.macsimize_maximized = st.macsimize_maximized;
  BEN_TRACE_LINE(469);
  s.layout_menu_bottom_up = st.layout_menu_bottom_up;
  BEN_TRACE_LINE(470);
  s.nested_enabled = st.nested_enabled;
  BEN_TRACE_LINE(471);
  s.nested_setup_complete = st.nested_setup_complete;
  BEN_TRACE_LINE(472);
  Settings__normalize(s);
}

FanzyAppState make_initial_ui_state(const Settings& s) {
  BEN_TRACE_FN("make_initial_ui_state", "src/main.ben", 474);
  BEN_TRACE_LINE(475);
  auto st = FanzyAppState{static_cast<int64_t>(0LL), ben::make_arr_or_tup(ben::String("DP-1"), ben::String("HDMI-A-1")), ben::String("DP-1"), {}, {}, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String("modifier"), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), 0.35, static_cast<int64_t>(46LL), static_cast<int64_t>(122LL), static_cast<int64_t>(245LL), true, true, false, false, false, true, true, true, false, false, Settings__settings_path(), {}, (ben::String("Active: ") + ben::to_str(Settings__active_layout_name(s)) + ben::String(" (") + ben::to_str(SnapMode__mode_str(s.snap_mode)) + ben::String(")")), static_cast<int64_t>(0LL), false, LayoutEditorState__new_default(), ben::String("snap-zone-1"), ben::String("Meta+Ctrl+1"), false, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, false, false, false, ben::String(""), ben::String(""), false, ben::String("")};
  BEN_TRACE_LINE(520);
  sync_settings_to_ui(s, st);
  BEN_TRACE_LINE(521);
  return st;
}

void process_pending_ui_cmd(const ben::String& cmd, Settings& s, FanzyAppState& st) {
  BEN_TRACE_FN("process_pending_ui_cmd", "src/main.ben", 523);
  BEN_TRACE_LINE(524);
  if (cmd.empty()) {
    return;
  }
  BEN_TRACE_LINE(526);
  if (ben::str_starts_with(cmd, ben::String("display:"))) {
    st.display_active_layout = Settings__layout_index_for_display(s, st.target_display);
    return;
  }
  BEN_TRACE_LINE(529);
  if (ben::str_starts_with(cmd, ben::String("set-layout:"))) {
    auto idx = string__parse_i64(ben::ben_slice(cmd, static_cast<int64_t>(11LL), static_cast<int64_t>(cmd.size())), static_cast<int64_t>(0LL));
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(s.layouts)))) {
      if (((__ben_field_or_len(st.displays) > static_cast<int64_t>(1LL)) && (!st.target_display.empty()))) {
        Settings__set_display_layout(s, st.target_display, s.layouts[idx].id);
      }
      s.active_layout = ben::move(idx);
      Settings__normalize(s);
      (void)(Settings__save(s));
      KwinBridge__write_settings(s);
      sync_settings_to_ui(s, st);
    }
    return;
  }
  BEN_TRACE_LINE(540);
  if (ben::str_starts_with(cmd, ben::String("snap-zone:"))) {
    auto parts = ben::str_split(ben::ben_slice(cmd, static_cast<int64_t>(10LL), static_cast<int64_t>(cmd.size())), ben::String(":"));
    if ((__ben_field_or_len(parts) == static_cast<int64_t>(2LL))) {
      auto li = string__parse_i64(ben::get_idx<0>(parts), static_cast<int64_t>(0LL));
      auto zi = string__parse_i64(ben::get_idx<1>(parts), static_cast<int64_t>(0LL));
      st.status_msg = SnapEngine__snap_to_zone(s, li, zi).value_or(ben::String("Snap prepared"));
    }
    return;
  }
  BEN_TRACE_LINE(547);
  if (ben::str_starts_with(cmd, ben::String("delete-layout:"))) {
    auto idx = string__parse_i64(ben::ben_slice(cmd, static_cast<int64_t>(14LL), static_cast<int64_t>(cmd.size())), (-static_cast<int64_t>(1LL)));
    auto res = Settings__delete_custom_layout(s, idx);
    if (static_cast<bool>(res)) {
      (void)(Settings__save(s));
      KwinBridge__write_settings(s);
      sync_settings_to_ui(s, st);
      st.status_msg = ben::String("Deleted custom layout");
    } else {
      st.status_msg = ben::RsValue::field_or_error(res);
    }
    return;
  }
  BEN_TRACE_LINE(558);
  if (ben::str_starts_with(cmd, ben::String("snapmode:"))) {
    s.snap_mode = SnapMode__from_str(ben::ben_slice(cmd, static_cast<int64_t>(9LL), static_cast<int64_t>(cmd.size())));
    (void)(Settings__save(s));
    KwinBridge__write_settings(s);
    sync_settings_to_ui(s, st);
    st.status_msg = (ben::String("Snap mode: ") + ben::to_str(SnapMode__mode_str(s.snap_mode)));
    return;
  }
  BEN_TRACE_LINE(565);
  if ((cmd == ben::String("action:prev_zone"))) {
    auto cnt = __ben_field_or_len(s.layouts[s.active_layout].zones);
    st.hovered_zone_idx = SnapEngine__prev_zone_index(st.hovered_zone_idx, cnt);
    st.status_msg = SnapEngine__snap_to_zone(s, s.active_layout, st.hovered_zone_idx).value_or(ben::String("Previous zone"));
    return;
  }
  BEN_TRACE_LINE(570);
  if ((cmd == ben::String("action:next_zone"))) {
    auto cnt = __ben_field_or_len(s.layouts[s.active_layout].zones);
    st.hovered_zone_idx = SnapEngine__next_zone_index(st.hovered_zone_idx, cnt);
    st.status_msg = SnapEngine__snap_to_zone(s, s.active_layout, st.hovered_zone_idx).value_or(ben::String("Next zone"));
    return;
  }
  BEN_TRACE_LINE(575);
  if ((cmd == ben::String("action:sync_kwin"))) {
    sync_ui_to_settings(st, s);
    (void)(Settings__save(s));
    st.status_msg = KwinBridge__sync(s, false);
    return;
  }
  BEN_TRACE_LINE(580);
  if ((cmd == ben::String("action:reload_kwin"))) {
    st.status_msg = KwinBridge__reload_kwin();
    return;
  }
  BEN_TRACE_LINE(583);
  if ((cmd == ben::String("editor:save_layout"))) {
    auto nm = st.editor.layout_name.trim();
    if (nm.empty()) {
      nm = ben::String("My Layout");
    }
    auto lid = st.editor.layout_id;
    if (lid.empty()) {
      lid = (ben::String("custom.") + ben::to_str(time__now_millis().value));
    }
    ben::Array<Zone> zs;
    int64_t i = static_cast<int64_t>(0LL);
    { auto __ben_iter = st.editor.zones;
    for (const auto& uz : __ben_iter) {
      auto cz = LayoutEditorState__clamp_zone(uz, st.editor.snap_to_grid);
      zs.push_back(Zone__make(i, (ben::String("Zone ") + ben::to_str((i + static_cast<int64_t>(1LL)))), cz.x, cz.y, cz.width, cz.height));
      i += static_cast<int64_t>(1LL);
    } }
    Settings__upsert_layout(s, Layout__custom(lid, nm, zs));
    (void)(Settings__save(s));
    KwinBridge__write_settings(s);
    sync_settings_to_ui(s, st);
    st.status_msg = (ben::String("Saved custom layout '") + ben::to_str(nm) + ben::String("' (") + ben::to_str(__ben_field_or_len(zs)) + ben::String(" zones)"));
    return;
  }
  BEN_TRACE_LINE(602);
  if ((cmd == ben::String("cfg:reorder"))) {
    s.layout_menu_bottom_up = st.layout_menu_bottom_up;
    st.ordered_indexes = Settings__ordered_layout_indexes(s);
    return;
  }
  BEN_TRACE_LINE(606);
  if ((cmd == ben::String("cfg:save"))) {
    sync_ui_to_settings(st, s);
    (void)(Settings__save(s));
    KwinBridge__write_settings(s);
    sync_settings_to_ui(s, st);
    st.status_msg = (ben::String("Saved settings to ") + ben::to_str(Settings__settings_path()));
    return;
  }
  BEN_TRACE_LINE(613);
  if ((cmd == ben::String("cfg:reset"))) {
    s = Settings__default_settings();
    (void)(Settings__save(s));
    KwinBridge__write_settings(s);
    sync_settings_to_ui(s, st);
    st.status_msg = ben::String("Reset settings to defaults");
    return;
  }
  BEN_TRACE_LINE(620);
  if ((cmd == ben::String("shortcut:apply"))) {
    auto r = ShortcutCatalog__set_foreign_shortcut(s, st.selected_shortcut_id, st.shortcut_draft);
    if (static_cast<bool>(r)) {
      sync_settings_to_ui(s, st);
      st.status_msg = (ben::String("Rebound ") + ben::to_str(st.selected_shortcut_id) + ben::String(" -> ") + ben::to_str(st.shortcut_draft));
    } else {
      st.status_msg = ben::RsValue::field_or_error(r);
    }
    return;
  }
  BEN_TRACE_LINE(628);
  if ((cmd == ben::String("shortcut:unbind"))) {
    (void)(ShortcutCatalog__set_foreign_shortcut(s, st.selected_shortcut_id, ben::String("")));
    st.shortcut_draft = ben::String("");
    sync_settings_to_ui(s, st);
    st.status_msg = (ben::String("Unbound ") + ben::to_str(st.selected_shortcut_id));
    return;
  }
  BEN_TRACE_LINE(634);
  if ((cmd == ben::String("ws:toggle_enabled"))) {
    s.nested_enabled = (!s.nested_enabled);
    (void)(Settings__save(s));
    KwinBridge__write_settings(s);
    sync_settings_to_ui(s, st);
    return;
  }
  BEN_TRACE_LINE(640);
  if ((cmd == ben::String("ws:setup_finish"))) {
    s.nested_enabled = true;
    s.nested_setup_complete = true;
    (void)(Settings__save(s));
    KwinBridge__write_settings(s);
    st.ws_setup_open = false;
    sync_settings_to_ui(s, st);
    st.status_msg = ben::String("Nested workspace enabled & arranged");
    return;
  }
  BEN_TRACE_LINE(649);
  if ((cmd == ben::String("ws:diagnostics"))) {
    st.ws_support_open = true;
    st.ws_support_msg = ben::String("Problem Report Draft");
    st.ws_support_draft = WorkspaceStore__diagnostics_json(s);
    return;
  }
  BEN_TRACE_LINE(654);
  if ((cmd == ben::String("ws:check_updates"))) {
    st.ws_support_open = true;
    st.ws_support_msg = ben::String("Release Check");
    auto ur = WorkspaceStore__check_updates_json();
    if (static_cast<bool>(ur)) {
      st.ws_support_draft = ur.value_or(ben::String(""));
    } else {
      st.ws_support_draft = ben::RsValue::field_or_error(ur);
    }
    return;
  }
}

int64_t run_gui() {
  BEN_TRACE_FN("run_gui", "src/main.ben", 664);
  BEN_TRACE_LINE(665);
  auto settings = Settings__load_or_default().value_or(Settings__default_settings());
  BEN_TRACE_LINE(666);
  auto st = make_initial_ui_state(settings);
  BEN_TRACE_LINE(667);
  int64_t win_w = static_cast<int64_t>(840LL);
  BEN_TRACE_LINE(668);
  int64_t win_h = static_cast<int64_t>(640LL);
  BEN_TRACE_LINE(670);
  if ((!ui__window_open(ben::String("FanzyZones")))) {
    print_usage();
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(674);
  auto init_w = ui__window_width();
  BEN_TRACE_LINE(675);
  auto init_h = ui__window_height();
  BEN_TRACE_LINE(676);
  if (((init_w >= static_cast<int64_t>(480LL)) && (init_h >= static_cast<int64_t>(360LL)))) {
    win_w = ben::move(init_w);
    win_h = ben::move(init_h);
  }
  BEN_TRACE_LINE(680);
  auto canvas = ui__canvas_new(win_w, win_h);
  BEN_TRACE_LINE(681);
  auto hovered_act = ben::String("");
  BEN_TRACE_LINE(682);
  while ((!st.should_quit)) {
    auto tree = FanzyUi__build_tree(st, win_w, win_h);
    st.scroll_y = ui__ui_scroll_value(tree);
    ui__render_tree_hovered(canvas, tree, hovered_act);
    FanzyUi__render_custom_overlays(canvas, tree, st);
    (void)(ui__window_present(canvas));
    auto ev = ui__window_wait_event();
    if ((ev < static_cast<int64_t>(0LL))) {
      st.should_quit = true;
    } else {
      if ((ev == static_cast<int64_t>(1LL))) {
        auto mx = ui__mouse_x();
        auto my = ui__mouse_y();
        auto act = ui__hit_test(tree, mx, my);
        FanzyUi__handle_action(st, tree, mx, my, act);
        process_pending_ui_cmd(st.pending_cmd, settings, st);
      } else {
        if ((ev == static_cast<int64_t>(2LL))) {
          auto nw = ui__window_width();
          auto nh = ui__window_height();
          if (((nw >= static_cast<int64_t>(480LL)) && (nh >= static_cast<int64_t>(360LL)))) {
            win_w = nw;
            win_h = nh;
            ui__canvas_resize(canvas, win_w, win_h);
          }
        } else {
          if ((ev == static_cast<int64_t>(3LL))) {
            st.scroll_y += ui__ui_scroll_dy();
            if ((st.scroll_y < static_cast<int64_t>(0LL))) {
              st.scroll_y = static_cast<int64_t>(0LL);
            }
          } else {
            if ((ev == static_cast<int64_t>(4LL))) {
              auto kc = ui__key_code();
              auto ch = ui__key_char();
              if (st.editor.name_focused) {
                st.editor.layout_name = ui__key_edit(st.editor.layout_name, kc, ch);
              } else {
                if (st.shortcut_focused) {
                  st.shortcut_draft = ui__key_edit(st.shortcut_draft, kc, ch);
                }
              }
            } else {
              if ((ev == static_cast<int64_t>(5LL))) {
                hovered_act = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(718);
  return static_cast<int64_t>(0LL);
}

int64_t run_app() {
  BEN_TRACE_FN("run_app", "src/main.ben", 720);
  BEN_TRACE_LINE(721);
  if ((__ben_field_or_len(ben::cli_args()) > static_cast<int64_t>(1LL))) {
    return run_cli(ben::ben_slice(ben::cli_args(), static_cast<int64_t>(1LL), static_cast<int64_t>(ben::cli_args().size())));
  }
  BEN_TRACE_LINE(723);
  return run_gui();
}

