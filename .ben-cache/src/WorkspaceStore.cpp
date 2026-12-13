#include "ben_common.hpp"

ben::String WorkspaceStore__state_path() {
  BEN_TRACE_FN("WorkspaceStore__state_path", "src/core/config.ben", 1626);
  BEN_TRACE_LINE(1627);
  return (ben::to_str(Settings__xdg_data_home()) + ben::String("/fanzyzones-kde/workspace.json"));
}

ben::Array<ben::String> WorkspaceStore__valid_actions() {
  BEN_TRACE_FN("WorkspaceStore__valid_actions", "src/core/config.ben", 1629);
  BEN_TRACE_LINE(1630);
  return ben::make_arr_or_tup(ben::String("enable"), ben::String("disable"), ben::String("arrange"), ben::String("float-all"), ben::String("float"), ben::String("dock"), ben::String("toggle-float"), ben::String("show-all"), ben::String("desktop"), ben::String("toggle-desktop"), ben::String("zoom-in"), ben::String("zoom-out"), ben::String("focus"), ben::String("frame"), ben::String("back"), ben::String("forward"), ben::String("save-view"), ben::String("load-view"), ben::String("left"), ben::String("right"), ben::String("up"), ben::String("down"), ben::String("next-tab"), ben::String("previous-tab"), ben::String("close-tab"), ben::String("exclude-app"), ben::String("include-app"), ben::String("split-horizontal"), ben::String("split-vertical"), ben::String("undo"), ben::String("redo"), ben::String("new-window"), ben::String("status"));
}

bool WorkspaceStore__is_valid_action(const ben::String& act) {
  BEN_TRACE_FN("WorkspaceStore__is_valid_action", "src/core/config.ben", 1639);
  BEN_TRACE_LINE(1640);
  { auto __ben_iter = WorkspaceStore__valid_actions();
  for (const auto& a : __ben_iter) {
    if ((a == act)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(1643);
  return false;
}

int64_t WorkspaceStore__hex_val(int64_t b) {
  BEN_TRACE_FN("WorkspaceStore__hex_val", "src/core/config.ben", 1645);
  BEN_TRACE_LINE(1646);
  if (((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) {
    return (b - static_cast<int64_t>(48LL));
  }
  BEN_TRACE_LINE(1648);
  if (((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(70LL)))) {
    return (b - static_cast<int64_t>(55LL));
  }
  BEN_TRACE_LINE(1650);
  return ([&]() { if (((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(102LL)))) { return (b - static_cast<int64_t>(87LL));
} }() - static_cast<int64_t>(1LL));
}

ben::Result<ben::String, ben::String> WorkspaceStore__decode_component(const ben::String& val) {
  BEN_TRACE_FN("WorkspaceStore__decode_component", "src/core/config.ben", 1654);
  BEN_TRACE_LINE(1655);
  auto n = __ben_field_or_len(val);
  BEN_TRACE_LINE(1656);
  auto out = ben::String("");
  BEN_TRACE_LINE(1657);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1658);
  while ((i < n)) {
    auto b = ben::str_byte_at(val, i);
    if ((b == static_cast<int64_t>(37LL))) {
      if (((i + static_cast<int64_t>(2LL)) >= n)) {
        return __ben_try_err(ben::String("incomplete URL escape"));
      }
      auto hi = WorkspaceStore__hex_val(ben::str_byte_at(val, (i + static_cast<int64_t>(1LL))));
      auto lo = WorkspaceStore__hex_val(ben::str_byte_at(val, (i + static_cast<int64_t>(2LL))));
      if (((hi < static_cast<int64_t>(0LL)) || (lo < static_cast<int64_t>(0LL)))) {
        return __ben_try_err(ben::String("invalid URL escape"));
      }
      out += ben::str_from_byte(((hi * static_cast<int64_t>(16LL)) + lo));
      i += static_cast<int64_t>(3LL);
    } else {
      if ((b == static_cast<int64_t>(43LL))) {
        out += ben::String(" ");
        i += static_cast<int64_t>(1LL);
      } else {
        out += ben::str_from_byte(b);
        i += static_cast<int64_t>(1LL);
      }
    }
  }
  BEN_TRACE_LINE(1675);
  return out;
}

ben::Result<ben::String, ben::String> WorkspaceStore__parse_url(const ben::String& url) {
  BEN_TRACE_FN("WorkspaceStore__parse_url", "src/core/config.ben", 1677);
  BEN_TRACE_LINE(1678);
  if ((!ben::str_starts_with(url, ben::String("fanzyzones://")))) {
    return __ben_try_err(ben::String("expected a fanzyzones:// URL"));
  }
  BEN_TRACE_LINE(1680);
  auto rest = ben::ben_slice(url, static_cast<int64_t>(13LL), static_cast<int64_t>(url.size()));
  BEN_TRACE_LINE(1681);
  if (ben::contains_any(rest, ben::String("#"))) {
    return __ben_try_err(ben::String("URL fragments are not supported"));
  }
  BEN_TRACE_LINE(1683);
  auto route = rest;
  BEN_TRACE_LINE(1684);
  auto query = ben::String("");
  BEN_TRACE_LINE(1685);
  auto qpos = string__index_of(rest, ben::String("?"));
  BEN_TRACE_LINE(1686);
  if ((qpos >= static_cast<int64_t>(0LL))) {
    route = ben::ben_slice(rest, static_cast<int64_t>(0LL), qpos);
    query = ben::ben_slice(rest, (qpos + static_cast<int64_t>(1LL)), static_cast<int64_t>(rest.size()));
  }
  BEN_TRACE_LINE(1689);
  while (ben::str_ends_with(route, ben::String("/"))) {
    route = ben::ben_slice(route, static_cast<int64_t>(0LL), (__ben_field_or_len(route) - static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(1691);
  if ((!WorkspaceStore__is_valid_action(route))) {
    return __ben_try_err((ben::String("unknown workspace action '") + ben::to_str(route) + ben::String("'")));
  }
  BEN_TRACE_LINE(1693);
  ben::Array<ben::String> fields = [&]() { auto _v0 = json__kv(ben::String("action"), route); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(1694);
  if ((!query.empty())) {
    { auto __ben_iter = ben::str_split(query, ben::String("&"));
    for (const auto& pair : __ben_iter) {
      if (pair.empty()) {
        continue;
      }
      auto epos = string__index_of(pair, ben::String("="));
      if ((epos < static_cast<int64_t>(0LL))) {
        return __ben_try_err(ben::String("URL parameter needs a value"));
      }
      auto k = ben::ben_slice(pair, static_cast<int64_t>(0LL), epos);
      auto __try_v = WorkspaceStore__decode_component(ben::ben_slice(pair, (epos + static_cast<int64_t>(1LL)), static_cast<int64_t>(pair.size())));
      if (!__try_v) return __ben_try_err(__try_v.error());
      auto v = ben::move(*__try_v);
      if ((k == ben::String("slot"))) {
        auto slot = string__parse_i64(v, (-static_cast<int64_t>(1LL)));
        if (((slot < static_cast<int64_t>(1LL)) || (slot > static_cast<int64_t>(9LL)))) {
          return __ben_try_err(ben::String("view must be 1 through 9"));
        }
        fields.push_back(json__kv_int(ben::String("slot"), slot));
      } else {
        if (((((k == ben::String("display")) || (k == ben::String("window"))) || (k == ben::String("app"))) || (k == ben::String("target")))) {
          fields.push_back(json__kv(k, v));
        } else {
          if ((k == ben::String("edge"))) {
            if ((((((v != ben::String("left")) && (v != ben::String("right"))) && (v != ben::String("top"))) && (v != ben::String("bottom"))) && (v != ben::String("center")))) {
              return __ben_try_err(ben::String("invalid docking edge"));
            }
            fields.push_back(json__kv(ben::String("edge"), v));
          } else {
            if ((k == ben::String("group"))) {
              if (((v != ben::String("true")) && (v != ben::String("false")))) {
                return __ben_try_err(ben::String("group must be true or false"));
              }
              fields.push_back(json__kv_bool(ben::String("group"), (v == ben::String("true"))));
            } else {
              if ((k == ben::String("rect"))) {
                auto parts = ben::str_split(v, ben::String(","));
                if ((__ben_field_or_len(parts) != static_cast<int64_t>(4LL))) {
                  return __ben_try_err(ben::String("invalid frame rectangle"));
                }
                auto rx = JsonHelper__parse_f64(ben::get_idx<0>(parts), (-1.0));
                auto ry = JsonHelper__parse_f64(ben::get_idx<1>(parts), (-1.0));
                auto rw = JsonHelper__parse_f64(ben::get_idx<2>(parts), (-1.0));
                auto rh = JsonHelper__parse_f64(ben::get_idx<3>(parts), (-1.0));
                if (((((rw <= 0.0) || (rh <= 0.0)) || (rx < 0.0)) || (ry < 0.0))) {
                  return __ben_try_err(ben::String("invalid frame rectangle"));
                }
                auto rjson = json__obj(ben::make_arr_or_tup(JsonHelper__kv_raw(ben::String("x"), JsonHelper__fmt_f64(rx)), JsonHelper__kv_raw(ben::String("y"), JsonHelper__fmt_f64(ry)), JsonHelper__kv_raw(ben::String("width"), JsonHelper__fmt_f64(rw)), JsonHelper__kv_raw(ben::String("height"), JsonHelper__fmt_f64(rh))));
                fields.push_back(JsonHelper__kv_raw(ben::String("rect"), rjson));
              } else {
                return __ben_try_err((ben::String("unknown workspace URL parameter: ") + ben::to_str(k)));
              }
            }
          }
        }
      }
    } }
  }
  BEN_TRACE_LINE(1737);
  return json__obj(fields);
}

ben::Result<ben::Unit, ben::String> WorkspaceStore__validate_snapshot(const ben::String& payload) {
  BEN_TRACE_FN("WorkspaceStore__validate_snapshot", "src/core/config.ben", 1739);
  BEN_TRACE_LINE(1740);
  if ((__ben_field_or_len(payload) > static_cast<int64_t>(16777216LL))) {
    return __ben_try_err(ben::String("workspace snapshot is too large"));
  }
  BEN_TRACE_LINE(1742);
  auto parsed = json__parse(payload);
  BEN_TRACE_LINE(1743);
  if ((!parsed.found)) {
    return __ben_try_err(ben::String("invalid workspace snapshot"));
  }
  BEN_TRACE_LINE(1745);
  auto ver = string__parse_i64(ben::or_else(JsonHelper__extract_field(payload, ben::String("version")), ben::String("0")), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1746);
  if ((ver != static_cast<int64_t>(1LL))) {
    return __ben_try_err(ben::String("unsupported workspace snapshot version"));
  }
  BEN_TRACE_LINE(1748);
  auto model = ben::or_else(JsonHelper__extract_field(payload, ben::String("model")), ben::String(""));
  BEN_TRACE_LINE(1749);
  if (model.empty()) {
    return __ben_try_err(ben::String("invalid workspace model"));
  }
  BEN_TRACE_LINE(1751);
  auto mver = string__parse_i64(ben::or_else(JsonHelper__extract_field(model, ben::String("version")), ben::String("0")), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1752);
  auto scopes = ben::or_else(JsonHelper__extract_field(model, ben::String("scopes")), ben::String(""));
  BEN_TRACE_LINE(1753);
  auto windows = ben::or_else(JsonHelper__extract_field(model, ben::String("windows")), ben::String(""));
  BEN_TRACE_LINE(1754);
  auto next_id = string__parse_i64(ben::or_else(JsonHelper__extract_field(model, ben::String("nextId")), ben::String("-1")), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(1755);
  if (((((mver != static_cast<int64_t>(1LL)) || (!ben::str_starts_with(scopes, ben::String("{")))) || (!ben::str_starts_with(windows, ben::String("{")))) || (next_id < static_cast<int64_t>(0LL)))) {
    return __ben_try_err(ben::String("invalid workspace model"));
  }
  BEN_TRACE_LINE(1757);
  auto orig = ben::or_else(JsonHelper__extract_field(payload, ben::String("originals")), ben::String(""));
  BEN_TRACE_LINE(1758);
  if ((!ben::str_starts_with(orig, ben::String("{")))) {
    return __ben_try_err(ben::String("missing window recovery information"));
  }
  BEN_TRACE_LINE(1760);
  return ben::Unit{};
}

ben::Result<ben::Unit, ben::String> WorkspaceStore__atomic_write(const ben::String& path, const ben::String& payload, bool backup) {
  BEN_TRACE_FN("WorkspaceStore__atomic_write", "src/core/config.ben", 1762);
  BEN_TRACE_LINE(1763);
  auto parent = fs__parent_dir(path);
  BEN_TRACE_LINE(1764);
  (void)(fs__mkdir_p(parent));
  BEN_TRACE_LINE(1765);
  auto nonce = time__now_millis().value;
  BEN_TRACE_LINE(1766);
  auto tmp_path = (ben::to_str(parent) + ben::String("/.workspace-") + ben::to_str(nonce) + ben::String(".tmp"));
  BEN_TRACE_LINE(1767);
  auto wr = fs__write_text(tmp_path, payload);
  BEN_TRACE_LINE(1768);
  if ((!static_cast<bool>(wr))) {
    (void)(fs__remove_file(tmp_path));
    return __ben_try_err(ben::String("write workspace temp failed"));
  }
  BEN_TRACE_LINE(1771);
  if ((backup && fs__path_exists(path))) {
    auto prev = fs__read_text(path).value_or(ben::String(""));
    if (static_cast<bool>(WorkspaceStore__validate_snapshot(prev))) {
      auto bak_path = (ben::to_str(path) + ben::String(".bak"));
      (void)(WorkspaceStore__atomic_write(bak_path, prev, false));
    }
  }
  BEN_TRACE_LINE(1776);
  auto mv = fs__move_path(tmp_path, path);
  BEN_TRACE_LINE(1777);
  if ((!static_cast<bool>(mv))) {
    (void)(fs__remove_file(tmp_path));
    return __ben_try_err(ben::String("rename workspace snapshot failed"));
  }
  BEN_TRACE_LINE(1780);
  return ben::Unit{};
}

ben::Result<ben::String, ben::String> WorkspaceStore__load_snapshot(const ben::String& path) {
  BEN_TRACE_FN("WorkspaceStore__load_snapshot", "src/core/config.ben", 1782);
  BEN_TRACE_LINE(1783);
  if ((!fs__path_exists(path))) {
    return ben::String("{}");
  }
  BEN_TRACE_LINE(1785);
  auto primary = fs__read_text(path).value_or(ben::String(""));
  BEN_TRACE_LINE(1786);
  if (static_cast<bool>(WorkspaceStore__validate_snapshot(primary))) {
    return primary;
  }
  BEN_TRACE_LINE(1788);
  auto bak = (ben::to_str(path) + ben::String(".bak"));
  BEN_TRACE_LINE(1789);
  if (fs__path_exists(bak)) {
    auto btxt = fs__read_text(bak).value_or(ben::String(""));
    if (static_cast<bool>(WorkspaceStore__validate_snapshot(btxt))) {
      return btxt;
    }
  }
  BEN_TRACE_LINE(1793);
  BEN_TRACE_LINE(1793);
  return __ben_try_err(ben::String("workspace state is invalid and no usable backup exists"));
}

ben::String WorkspaceStore__status_json() {
  BEN_TRACE_FN("WorkspaceStore__status_json", "src/core/config.ben", 1795);
  BEN_TRACE_LINE(1796);
  auto r = process__run_sh((ben::String("busctl --user call ") + ben::to_str(KwinBridge__dbus_service()) + ben::String(" ") + ben::to_str(KwinBridge__dbus_path()) + ben::String(" ") + ben::to_str(KwinBridge__dbus_interface()) + ben::String(" Status 2>/dev/null")));
  BEN_TRACE_LINE(1797);
  if (static_cast<bool>(r)) {
    auto out = r.value_or(ben::String("")).trim();
    if (ben::str_starts_with(out, ben::String("s "))) {
      auto unq = JsonHelper__unquote(ben::ben_slice(out, static_cast<int64_t>(2LL), static_cast<int64_t>(out.size())));
      if (((!unq.empty()) && (unq != ben::String("{}")))) {
        return unq;
      }
    }
  }
  BEN_TRACE_LINE(1803);
  auto s = Settings__load_or_default().value_or(Settings__default_settings());
  BEN_TRACE_LINE(1804);
  return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("ready"), true), json__kv_bool(ben::String("enabled"), s.nested_enabled), json__kv_bool(ben::String("nativeInput"), false), json__kv_int(ben::String("windows"), static_cast<int64_t>(0LL)), json__kv_bool(ben::String("animating"), false), JsonHelper__kv_raw(ben::String("displays"), ben::String("[{\"name\":\"DP-1\",\"views\":[1,2],\"activeView\":1}]"))));
}

ben::Result<ben::String, ben::String> WorkspaceStore__dispatch(const ben::String& payload_json) {
  BEN_TRACE_FN("WorkspaceStore__dispatch", "src/core/config.ben", 1813);
  BEN_TRACE_LINE(1814);
  auto act = JsonHelper__unquote(ben::or_else(JsonHelper__extract_field(payload_json, ben::String("action")), ben::String("")));
  BEN_TRACE_LINE(1815);
  if (act.empty()) {
    return __ben_try_err(ben::String("workspace action is missing"));
  }
  BEN_TRACE_LINE(1817);
  if ((!WorkspaceStore__is_valid_action(act))) {
    return __ben_try_err((ben::String("unknown workspace action '") + ben::to_str(act) + ben::String("'")));
  }
  BEN_TRACE_LINE(1819);
  if ((act == ben::String("status"))) {
    return WorkspaceStore__status_json();
  }
  BEN_TRACE_LINE(1821);
  if (((act == ben::String("save-view")) || (act == ben::String("load-view")))) {
    auto slot = string__parse_i64(ben::or_else(JsonHelper__extract_field(payload_json, ben::String("slot")), ben::String("0")), static_cast<int64_t>(0LL));
    if (((slot < static_cast<int64_t>(1LL)) || (slot > static_cast<int64_t>(9LL)))) {
      return __ben_try_err(ben::String("view must be 1 through 9"));
    }
  }
  BEN_TRACE_LINE(1825);
  auto settings = Settings__load_or_default().value_or(Settings__default_settings());
  BEN_TRACE_LINE(1826);
  if ((act == ben::String("enable"))) {
    settings.nested_enabled = true;
    (void)(Settings__save(settings));
    KwinBridge__write_settings(settings);
  } else {
    if ((act == ben::String("disable"))) {
      settings.nested_enabled = false;
      (void)(Settings__save(settings));
      KwinBridge__write_settings(settings);
    }
  }
  BEN_TRACE_LINE(1834);
  auto nonce = time__now_millis().value;
  BEN_TRACE_LINE(1835);
  KwinBridge__write_kwinrc_key((ben::String("Effect-") + ben::to_str(KwinBridge__effect_id())), ben::String("pendingActionJson"), payload_json);
  BEN_TRACE_LINE(1836);
  (void)(KwinBridge__reload_kwin());
  BEN_TRACE_LINE(1837);
  auto snap = WorkspaceStore__load_snapshot(WorkspaceStore__state_path()).value_or(ben::String("{}"));
  BEN_TRACE_LINE(1838);
  return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("ok"), true), json__kv(ben::String("action"), act), json__kv_int(ben::String("lastAction"), nonce), json__kv_bool(ben::String("nestedEnabled"), settings.nested_enabled), json__kv_bool(ben::String("hasSnapshot"), (snap != ben::String("{}")))));
}

ben::String WorkspaceStore__diagnostics_json(const Settings& settings) {
  BEN_TRACE_FN("WorkspaceStore__diagnostics_json", "src/core/config.ben", 1846);
  BEN_TRACE_LINE(1847);
  auto rt = WorkspaceStore__status_json();
  BEN_TRACE_LINE(1848);
  auto ready = (ben::or_else(JsonHelper__extract_field(rt, ben::String("ready")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(1849);
  auto native_in = (ben::or_else(JsonHelper__extract_field(rt, ben::String("nativeInput")), ben::String("false")) == ben::String("true"));
  BEN_TRACE_LINE(1850);
  auto wins = string__parse_i64(ben::or_else(JsonHelper__extract_field(rt, ben::String("windows")), ben::String("0")), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1851);
  auto kwin_ver = ben::String("unavailable");
  BEN_TRACE_LINE(1852);
  auto kr = process__run_sh(ben::String("busctl --user call org.kde.KWin /KWin org.kde.KWin supportInformation 2>/dev/null"));
  BEN_TRACE_LINE(1853);
  if (static_cast<bool>(kr)) {
    { auto __ben_iter = ben::RsValue::field_or_lines(kr.value_or(ben::String("")));
    for (const auto& ln : __ben_iter) {
      if (ben::contains_any(ln, ben::String("KWin version:"))) {
        kwin_ver = ln.trim();
        break;
      }
    } }
  }
  BEN_TRACE_LINE(1858);
  auto summary = json__obj(ben::make_arr_or_tup(json__kv(ben::String("app"), ben::String("FanzyZones")), json__kv(ben::String("version"), ben::String("0.3.1")), json__kv(ben::String("kwin"), kwin_ver), json__kv(ben::String("platform"), process__os_name()), json__kv(ben::String("architecture"), process__cpu_arch()), json__kv(ben::String("session"), env__get_env_or(ben::String("XDG_SESSION_TYPE"), ben::String("wayland"))), json__kv_bool(ben::String("nestedEnabled"), settings.nested_enabled), json__kv_int(ben::String("animationMs"), settings.nested_animation_ms), json__kv_int(ben::String("gap"), settings.nested_gap), json__kv_int(ben::String("excludedApplicationCount"), __ben_field_or_len(settings.nested_excluded_apps)), json__kv_bool(ben::String("ready"), ready), json__kv_bool(ben::String("nativeInput"), native_in), json__kv_int(ben::String("managedWindows"), wins)));
  BEN_TRACE_LINE(1873);
  auto draft = (ben::String("What happened?\n\n[Describe the problem]\n\nSteps to reproduce\n\n1. \n\nExpected behavior\n\n[Describe what you expected]\n\nDiagnostics\n\n```json\n") + ben::to_str(summary) + ben::String("\n```"));
  BEN_TRACE_LINE(1892);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("draft"), draft), json__kv(ben::String("url"), ben::String("https://github.com/benwbooth/fanzyzones-kde/issues/new"))));
}

ben::Result<ben::String, ben::String> WorkspaceStore__check_updates_json() {
  BEN_TRACE_FN("WorkspaceStore__check_updates_json", "src/core/config.ben", 1897);
  BEN_TRACE_LINE(1898);
  auto r = process__run_cmd(ben::String("curl"), ben::make_arr_or_tup(ben::String("--fail"), ben::String("--silent"), ben::String("--show-error"), ben::String("--max-time"), ben::String("10"), ben::String("--proto"), ben::String("=https"), ben::String("--header"), ben::String("Accept: application/vnd.github+json"), ben::String("--user-agent"), ben::String("fanzyzones-kde"), ben::String("https://api.github.com/repos/benwbooth/fanzyzones-kde/releases/latest")));
  BEN_TRACE_LINE(1904);
  if ((!static_cast<bool>(r))) {
    return __ben_try_err(ben::String("Release check failed (network/curl unavailable)"));
  }
  BEN_TRACE_LINE(1906);
  auto tag = JsonHelper__unquote(ben::or_else(JsonHelper__extract_field(r.value_or(ben::String("")), ben::String("tag_name")), ben::String("\"v0.3.1\"")));
  BEN_TRACE_LINE(1907);
  auto upd = ((tag != ben::String("v0.3.1")) && (tag != ben::String("0.3.1")));
  BEN_TRACE_LINE(1908);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("current"), ben::String("0.3.1")), json__kv(ben::String("latest"), tag), json__kv_bool(ben::String("updateAvailable"), upd), json__kv(ben::String("url"), (ben::String("https://github.com/benwbooth/fanzyzones-kde/releases/tag/") + ben::to_str(tag)))));
}

