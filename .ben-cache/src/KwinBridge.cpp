#include "ben_common.hpp"

ben::String KwinBridge__dbus_service() {
  BEN_TRACE_FN("KwinBridge__dbus_service", "src/core/config.ben", 1510);
  BEN_TRACE_LINE(1510);
  return ben::String("com.benwbooth.FanzyZones");
}

ben::String KwinBridge__dbus_path() {
  BEN_TRACE_FN("KwinBridge__dbus_path", "src/core/config.ben", 1511);
  BEN_TRACE_LINE(1511);
  return ben::String("/com/benwbooth/FanzyZones");
}

ben::String KwinBridge__dbus_interface() {
  BEN_TRACE_FN("KwinBridge__dbus_interface", "src/core/config.ben", 1512);
  BEN_TRACE_LINE(1512);
  return ben::String("com.benwbooth.FanzyZones");
}

ben::String KwinBridge__script_id() {
  BEN_TRACE_FN("KwinBridge__script_id", "src/core/config.ben", 1513);
  BEN_TRACE_LINE(1513);
  return ben::String("fanzyzones_kde");
}

ben::String KwinBridge__effect_id() {
  BEN_TRACE_FN("KwinBridge__effect_id", "src/core/config.ben", 1514);
  BEN_TRACE_LINE(1514);
  return ben::String("fanzyzones_workspace");
}

ben::String KwinBridge__plasmoid_id() {
  BEN_TRACE_FN("KwinBridge__plasmoid_id", "src/core/config.ben", 1515);
  BEN_TRACE_LINE(1515);
  return ben::String("com.benwbooth.fanzyzones");
}

ben::String KwinBridge__kwinrc_path() {
  BEN_TRACE_FN("KwinBridge__kwinrc_path", "src/core/config.ben", 1517);
  BEN_TRACE_LINE(1518);
  return (ben::to_str(Settings__xdg_config_home()) + ben::String("/kwinrc"));
}

void KwinBridge__update_ini_file(const ben::String& path, const ben::String& group, const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("KwinBridge__update_ini_file", "src/core/config.ben", 1520);
  BEN_TRACE_LINE(1521);
  (void)(fs__mkdir_p(fs__parent_dir(path)));
  BEN_TRACE_LINE(1522);
  auto existing = fs__read_text(path).value_or(ben::String(""));
  BEN_TRACE_LINE(1523);
  auto target_hdr = (ben::String("[") + ben::to_str(group) + ben::String("]"));
  BEN_TRACE_LINE(1524);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(1525);
  if ((!existing.empty())) {
    lines = ben::str_split(existing, ben::String("\n"));
  }
  BEN_TRACE_LINE(1527);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(1528);
  auto in_group = false;
  BEN_TRACE_LINE(1529);
  auto found_group = false;
  BEN_TRACE_LINE(1530);
  auto wrote_key = false;
  BEN_TRACE_LINE(1531);
  { auto __ben_iter = lines;
  for (const auto& ln : __ben_iter) {
    auto t = ln.trim();
    if ((ben::str_starts_with(t, ben::String("[")) && ben::str_ends_with(t, ben::String("]")))) {
      if ((in_group && (!wrote_key))) {
        out.push_back((ben::to_str(key) + ben::String("=") + ben::to_str(val)));
        wrote_key = true;
      }
      in_group = (t == target_hdr);
      if (in_group) {
        found_group = true;
      }
      out.push_back(ln);
    } else {
      if ((in_group && ben::str_starts_with(t, (ben::to_str(key) + ben::String("="))))) {
        if ((!wrote_key)) {
          out.push_back((ben::to_str(key) + ben::String("=") + ben::to_str(val)));
          wrote_key = true;
        }
      } else {
        out.push_back(ln);
      }
    }
  } }
  BEN_TRACE_LINE(1547);
  if ((in_group && (!wrote_key))) {
    out.push_back((ben::to_str(key) + ben::String("=") + ben::to_str(val)));
    wrote_key = true;
  }
  BEN_TRACE_LINE(1550);
  if ((!found_group)) {
    if (((!out.empty()) && (!out[(__ben_field_or_len(out) - static_cast<int64_t>(1LL))].trim().empty()))) {
      out.push_back(ben::String(""));
    }
    out.push_back(ben::move(target_hdr));
    out.push_back((ben::to_str(key) + ben::String("=") + ben::to_str(val)));
  }
  BEN_TRACE_LINE(1555);
  (void)(fs__write_text(path, (ben::str_join(out, ben::String("\n")) + ben::String("\n"))));
}

void KwinBridge__write_kwinrc_key(const ben::String& group, const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("KwinBridge__write_kwinrc_key", "src/core/config.ben", 1557);
  BEN_TRACE_LINE(1558);
  auto res = process__run_cmd(ben::String("kwriteconfig6"), ben::make_arr_or_tup(ben::String("--file"), ben::String("kwinrc"), ben::String("--group"), group, ben::String("--key"), key, val));
  BEN_TRACE_LINE(1559);
  if ((!static_cast<bool>(res))) {
    KwinBridge__update_ini_file(KwinBridge__kwinrc_path(), group, key, val);
  }
}

void KwinBridge__write_settings(const Settings& settings) {
  BEN_TRACE_FN("KwinBridge__write_settings", "src/core/config.ben", 1562);
  BEN_TRACE_LINE(1563);
  auto cjson = Settings__compact_json(settings);
  BEN_TRACE_LINE(1564);
  KwinBridge__write_kwinrc_key((ben::String("Script-") + ben::to_str(KwinBridge__script_id())), ben::String("settingsJson"), cjson);
  BEN_TRACE_LINE(1565);
  KwinBridge__write_kwinrc_key((ben::String("Effect-") + ben::to_str(KwinBridge__effect_id())), ben::String("settingsJson"), cjson);
  BEN_TRACE_LINE(1566);
  auto nes = ben::String("false");
  BEN_TRACE_LINE(1567);
  if (settings.nested_enabled) {
    nes = ben::String("true");
  }
  BEN_TRACE_LINE(1569);
  KwinBridge__write_kwinrc_key(ben::String("Plugins"), (ben::to_str(KwinBridge__effect_id()) + ben::String("Enabled")), nes);
}

ben::String KwinBridge__reload_kwin() {
  BEN_TRACE_FN("KwinBridge__reload_kwin", "src/core/config.ben", 1571);
  BEN_TRACE_LINE(1572);
  auto r1 = process__run_sh(ben::String("busctl --user call org.kde.KWin /KWin org.kde.KWin reconfigure >/dev/null 2>&1"));
  BEN_TRACE_LINE(1573);
  if (static_cast<bool>(r1)) {
    return ben::String("KWin reconfigured via D-Bus");
  }
  BEN_TRACE_LINE(1575);
  auto r2 = process__run_sh(ben::String("qdbus6 org.kde.KWin /KWin org.kde.KWin.reconfigure >/dev/null 2>&1"));
  BEN_TRACE_LINE(1576);
  if (static_cast<bool>(r2)) {
    return ben::String("KWin reconfigured via qdbus6");
  }
  BEN_TRACE_LINE(1578);
  return ben::String("KWin D-Bus unavailable (saved local kwinrc)");
}

ben::String KwinBridge__set_runtime_layout(int64_t layout_idx) {
  BEN_TRACE_FN("KwinBridge__set_runtime_layout", "src/core/config.ben", 1580);
  BEN_TRACE_LINE(1581);
  auto nonce = time__now_millis().value;
  BEN_TRACE_LINE(1582);
  auto payload = json__obj(ben::make_arr_or_tup(json__kv(ben::String("action"), ben::String("applyLayout")), json__kv_int(ben::String("layout"), layout_idx), json__kv_int(ben::String("nonce"), nonce)));
  BEN_TRACE_LINE(1587);
  KwinBridge__write_kwinrc_key((ben::String("Script-") + ben::to_str(KwinBridge__script_id())), ben::String("pendingActionJson"), payload);
  BEN_TRACE_LINE(1588);
  (void)(KwinBridge__reload_kwin());
  BEN_TRACE_LINE(1589);
  (void)(process__run_sh(ben::String("busctl --user call org.kde.kglobalaccel /component/kwin org.kde.kglobalaccel.Component invokeShortcut s 'FanzyZones: Process pending action' >/dev/null 2>&1")));
  BEN_TRACE_LINE(1590);
  return (ben::String("Layout ") + ben::to_str(layout_idx) + ben::String(" synced"));
}

ben::String KwinBridge__sync(const Settings& settings, bool reload) {
  BEN_TRACE_FN("KwinBridge__sync", "src/core/config.ben", 1592);
  BEN_TRACE_LINE(1593);
  KwinBridge__write_kwinrc_key(ben::String("Windows"), ben::String("ElectricBorderTiling"), ben::String("false"));
  BEN_TRACE_LINE(1594);
  KwinBridge__write_kwinrc_key(ben::String("Windows"), ben::String("ElectricBorderMaximize"), ben::String("false"));
  BEN_TRACE_LINE(1595);
  KwinBridge__write_kwinrc_key(ben::String("Plugins"), (ben::to_str(KwinBridge__script_id()) + ben::String("Enabled")), ben::String("true"));
  BEN_TRACE_LINE(1596);
  KwinBridge__write_settings(settings);
  BEN_TRACE_LINE(1597);
  if (reload) {
    return KwinBridge__reload_kwin();
  }
  BEN_TRACE_LINE(1599);
  return ben::String("Settings synced to kwinrc");
}

ben::String KwinBridge__disable_script() {
  BEN_TRACE_FN("KwinBridge__disable_script", "src/core/config.ben", 1601);
  BEN_TRACE_LINE(1602);
  KwinBridge__write_kwinrc_key(ben::String("Plugins"), (ben::to_str(KwinBridge__script_id()) + ben::String("Enabled")), ben::String("false"));
  BEN_TRACE_LINE(1603);
  KwinBridge__write_kwinrc_key(ben::String("Plugins"), (ben::to_str(KwinBridge__effect_id()) + ben::String("Enabled")), ben::String("false"));
  BEN_TRACE_LINE(1604);
  (void)(KwinBridge__reload_kwin());
  BEN_TRACE_LINE(1605);
  return ben::String("FanzyZones KWin script disabled");
}

ben::String KwinBridge__install_plasmoid() {
  BEN_TRACE_FN("KwinBridge__install_plasmoid", "src/core/config.ben", 1607);
  BEN_TRACE_LINE(1608);
  auto dbus_dir = (ben::to_str(Settings__xdg_data_home()) + ben::String("/dbus-1/services"));
  BEN_TRACE_LINE(1609);
  (void)(fs__mkdir_p(dbus_dir));
  BEN_TRACE_LINE(1610);
  (void)(fs__write_text((ben::to_str(dbus_dir) + ben::String("/") + ben::to_str(KwinBridge__dbus_service()) + ben::String(".service")), (ben::String("[D-BUS Service]\nName=") + ben::to_str(KwinBridge__dbus_service()) + ben::String("\nExec=fanzyzones_ben serve-workspace\n"))));
  BEN_TRACE_LINE(1611);
  auto apps_dir = (ben::to_str(Settings__xdg_data_home()) + ben::String("/applications"));
  BEN_TRACE_LINE(1612);
  (void)(fs__mkdir_p(apps_dir));
  BEN_TRACE_LINE(1613);
  (void)(fs__write_text((ben::to_str(apps_dir) + ben::String("/fanzyzones-workspace-url.desktop")), ben::String("[Desktop Entry]\nType=Application\nName=FanzyZones Workspace\nExec=fanzyzones_ben handle-url %u\nIcon=fanzyzones-kde\nNoDisplay=true\nMimeType=x-scheme-handler/fanzyzones;\n")));
  BEN_TRACE_LINE(1614);
  return (ben::String("Installed D-Bus service ") + ben::to_str(KwinBridge__dbus_service()) + ben::String(" and URL handler"));
}

ben::String KwinBridge__install_all(bool reload) {
  BEN_TRACE_FN("KwinBridge__install_all", "src/core/config.ben", 1616);
  BEN_TRACE_LINE(1617);
  auto m1 = KwinBridge__install_plasmoid();
  BEN_TRACE_LINE(1618);
  auto s = Settings__load_or_default().value_or(Settings__default_settings());
  BEN_TRACE_LINE(1619);
  auto m2 = KwinBridge__sync(s, reload);
  BEN_TRACE_LINE(1620);
  return (ben::to_str(m1) + ben::String("; ") + ben::to_str(m2));
}

