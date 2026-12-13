#include "ben_common.hpp"

int64_t ShortcutCatalog__key_meta() {
  BEN_TRACE_FN("ShortcutCatalog__key_meta", "src/core/config.ben", 1266);
  BEN_TRACE_LINE(1266);
  return static_cast<int64_t>(268435456LL);
}

int64_t ShortcutCatalog__key_ctrl() {
  BEN_TRACE_FN("ShortcutCatalog__key_ctrl", "src/core/config.ben", 1267);
  BEN_TRACE_LINE(1267);
  return static_cast<int64_t>(67108864LL);
}

int64_t ShortcutCatalog__key_alt() {
  BEN_TRACE_FN("ShortcutCatalog__key_alt", "src/core/config.ben", 1268);
  BEN_TRACE_LINE(1268);
  return static_cast<int64_t>(134217728LL);
}

int64_t ShortcutCatalog__key_shift() {
  BEN_TRACE_FN("ShortcutCatalog__key_shift", "src/core/config.ben", 1269);
  BEN_TRACE_LINE(1269);
  return static_cast<int64_t>(33554432LL);
}

int64_t ShortcutCatalog__key_space() {
  BEN_TRACE_FN("ShortcutCatalog__key_space", "src/core/config.ben", 1270);
  BEN_TRACE_LINE(1270);
  return static_cast<int64_t>(32LL);
}

int64_t ShortcutCatalog__key_tab() {
  BEN_TRACE_FN("ShortcutCatalog__key_tab", "src/core/config.ben", 1271);
  BEN_TRACE_LINE(1271);
  return static_cast<int64_t>(16777217LL);
}

int64_t ShortcutCatalog__key_return() {
  BEN_TRACE_FN("ShortcutCatalog__key_return", "src/core/config.ben", 1272);
  BEN_TRACE_LINE(1272);
  return static_cast<int64_t>(16777220LL);
}

int64_t ShortcutCatalog__key_left() {
  BEN_TRACE_FN("ShortcutCatalog__key_left", "src/core/config.ben", 1273);
  BEN_TRACE_LINE(1273);
  return static_cast<int64_t>(16777234LL);
}

int64_t ShortcutCatalog__key_up() {
  BEN_TRACE_FN("ShortcutCatalog__key_up", "src/core/config.ben", 1274);
  BEN_TRACE_LINE(1274);
  return static_cast<int64_t>(16777235LL);
}

int64_t ShortcutCatalog__key_right() {
  BEN_TRACE_FN("ShortcutCatalog__key_right", "src/core/config.ben", 1275);
  BEN_TRACE_LINE(1275);
  return static_cast<int64_t>(16777236LL);
}

int64_t ShortcutCatalog__key_down() {
  BEN_TRACE_FN("ShortcutCatalog__key_down", "src/core/config.ben", 1276);
  BEN_TRACE_LINE(1276);
  return static_cast<int64_t>(16777237LL);
}

int64_t ShortcutCatalog__key_pgup() {
  BEN_TRACE_FN("ShortcutCatalog__key_pgup", "src/core/config.ben", 1277);
  BEN_TRACE_LINE(1277);
  return static_cast<int64_t>(16777238LL);
}

int64_t ShortcutCatalog__key_pgdown() {
  BEN_TRACE_FN("ShortcutCatalog__key_pgdown", "src/core/config.ben", 1278);
  BEN_TRACE_LINE(1278);
  return static_cast<int64_t>(16777239LL);
}

int64_t ShortcutCatalog__key_f1() {
  BEN_TRACE_FN("ShortcutCatalog__key_f1", "src/core/config.ben", 1279);
  BEN_TRACE_LINE(1279);
  return static_cast<int64_t>(16777264LL);
}

ben::Option<ben::String> ShortcutCatalog__key_name(int64_t base) {
  BEN_TRACE_FN("ShortcutCatalog__key_name", "src/core/config.ben", 1281);
  BEN_TRACE_LINE(1282);
  if (((base >= static_cast<int64_t>(48LL)) && (base <= static_cast<int64_t>(57LL)))) {
    return ben::some(ben::str_from_byte(base));
  }
  BEN_TRACE_LINE(1284);
  if (((base >= static_cast<int64_t>(65LL)) && (base <= static_cast<int64_t>(90LL)))) {
    return ben::some(ben::str_from_byte(base));
  }
  BEN_TRACE_LINE(1286);
  if ((base == ShortcutCatalog__key_space())) {
    return ben::some(ben::String("Space"));
  }
  BEN_TRACE_LINE(1288);
  if ((base == static_cast<int64_t>(91LL))) {
    return ben::some(ben::String("["));
  }
  BEN_TRACE_LINE(1290);
  if ((base == static_cast<int64_t>(93LL))) {
    return ben::some(ben::String("]"));
  }
  BEN_TRACE_LINE(1292);
  if ((base == ShortcutCatalog__key_tab())) {
    return ben::some(ben::String("Tab"));
  }
  BEN_TRACE_LINE(1294);
  if ((base == ShortcutCatalog__key_return())) {
    return ben::some(ben::String("Return"));
  }
  BEN_TRACE_LINE(1296);
  if ((base == ShortcutCatalog__key_left())) {
    return ben::some(ben::String("Left"));
  }
  BEN_TRACE_LINE(1298);
  if ((base == ShortcutCatalog__key_right())) {
    return ben::some(ben::String("Right"));
  }
  BEN_TRACE_LINE(1300);
  if ((base == ShortcutCatalog__key_up())) {
    return ben::some(ben::String("Up"));
  }
  BEN_TRACE_LINE(1302);
  if ((base == ShortcutCatalog__key_down())) {
    return ben::some(ben::String("Down"));
  }
  BEN_TRACE_LINE(1304);
  if ((base == ShortcutCatalog__key_pgup())) {
    return ben::some(ben::String("PgUp"));
  }
  BEN_TRACE_LINE(1306);
  if ((base == ShortcutCatalog__key_pgdown())) {
    return ben::some(ben::String("PgDown"));
  }
  BEN_TRACE_LINE(1308);
  if (((base >= ShortcutCatalog__key_f1()) && (base <= (ShortcutCatalog__key_f1() + static_cast<int64_t>(11LL))))) {
    return ben::some((ben::String("F") + ben::to_str(((base - ShortcutCatalog__key_f1()) + static_cast<int64_t>(1LL)))));
  }
  BEN_TRACE_LINE(1310);
  return ben::None;
}

ben::String ShortcutCatalog__keycode_to_string(int64_t key) {
  BEN_TRACE_FN("ShortcutCatalog__keycode_to_string", "src/core/config.ben", 1312);
  BEN_TRACE_LINE(1313);
  if ((key == static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(1315);
  ben::Array<ben::String> parts;
  BEN_TRACE_LINE(1316);
  if (((key & ShortcutCatalog__key_meta()) != static_cast<int64_t>(0LL))) {
    parts.push_back(ben::String("Meta"));
  }
  BEN_TRACE_LINE(1318);
  if (((key & ShortcutCatalog__key_ctrl()) != static_cast<int64_t>(0LL))) {
    parts.push_back(ben::String("Ctrl"));
  }
  BEN_TRACE_LINE(1320);
  if (((key & ShortcutCatalog__key_alt()) != static_cast<int64_t>(0LL))) {
    parts.push_back(ben::String("Alt"));
  }
  BEN_TRACE_LINE(1322);
  if (((key & ShortcutCatalog__key_shift()) != static_cast<int64_t>(0LL))) {
    parts.push_back(ben::String("Shift"));
  }
  BEN_TRACE_LINE(1324);
  auto base = (key & static_cast<int64_t>(33554431LL));
  BEN_TRACE_LINE(1325);
  auto nm_opt = ShortcutCatalog__key_name(base);
  BEN_TRACE_LINE(1326);
  if (nm_opt.is_none()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(1328);
  parts.push_back(ben::or_else(nm_opt, ben::String("")));
  BEN_TRACE_LINE(1329);
  return ben::str_join(parts, ben::String("+"));
}

ben::Option<int64_t> ShortcutCatalog__string_to_keycode(const ben::String& sequence) {
  BEN_TRACE_FN("ShortcutCatalog__string_to_keycode", "src/core/config.ben", 1331);
  BEN_TRACE_LINE(1332);
  auto seq = sequence.trim();
  BEN_TRACE_LINE(1333);
  if (seq.empty()) {
    return ben::None;
  }
  BEN_TRACE_LINE(1335);
  int64_t mods = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1336);
  auto has_base = false;
  BEN_TRACE_LINE(1337);
  int64_t base = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1338);
  { auto __ben_iter = ben::str_split(seq, ben::String("+"));
  for (const auto& tok : __ben_iter) {
    auto t = string__to_ascii_lower(tok.trim());
    if (((t == ben::String("meta")) || (t == ben::String("super")))) {
      mods = (mods | ShortcutCatalog__key_meta());
    } else {
      if (((t == ben::String("ctrl")) || (t == ben::String("control")))) {
        mods = (mods | ShortcutCatalog__key_ctrl());
      } else {
        if ((t == ben::String("alt"))) {
          mods = (mods | ShortcutCatalog__key_alt());
        } else {
          if ((t == ben::String("shift"))) {
            mods = (mods | ShortcutCatalog__key_shift());
          } else {
            if ((t == ben::String("space"))) {
              base = ShortcutCatalog__key_space();
              has_base = true;
            } else {
              if ((t == ben::String("tab"))) {
                base = ShortcutCatalog__key_tab();
                has_base = true;
              } else {
                if (((t == ben::String("return")) || (t == ben::String("enter")))) {
                  base = ShortcutCatalog__key_return();
                  has_base = true;
                } else {
                  if ((t == ben::String("["))) {
                    base = static_cast<int64_t>(91LL);
                    has_base = true;
                  } else {
                    if ((t == ben::String("]"))) {
                      base = static_cast<int64_t>(93LL);
                      has_base = true;
                    } else {
                      if ((t == ben::String("left"))) {
                        base = ShortcutCatalog__key_left();
                        has_base = true;
                      } else {
                        if ((t == ben::String("right"))) {
                          base = ShortcutCatalog__key_right();
                          has_base = true;
                        } else {
                          if ((t == ben::String("up"))) {
                            base = ShortcutCatalog__key_up();
                            has_base = true;
                          } else {
                            if ((t == ben::String("down"))) {
                              base = ShortcutCatalog__key_down();
                              has_base = true;
                            } else {
                              if ((((t == ben::String("pgup")) || (t == ben::String("pageup"))) || (t == ben::String("page up")))) {
                                base = ShortcutCatalog__key_pgup();
                                has_base = true;
                              } else {
                                if ((((t == ben::String("pgdown")) || (t == ben::String("pagedown"))) || (t == ben::String("page down")))) {
                                  base = ShortcutCatalog__key_pgdown();
                                  has_base = true;
                                } else {
                                  if ((__ben_field_or_len(t) == static_cast<int64_t>(1LL))) {
                                    auto b = ben::str_byte_at(t, static_cast<int64_t>(0LL));
                                    if (((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL)))) {
                                      base = (b - static_cast<int64_t>(32LL));
                                      has_base = true;
                                    } else {
                                      if (((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) {
                                        base = b;
                                        has_base = true;
                                      }
                                    }
                                  } else {
                                    if (ben::str_starts_with(t, ben::String("f"))) {
                                      auto n = string__parse_i64(ben::ben_slice(t, static_cast<int64_t>(1LL), static_cast<int64_t>(t.size())), static_cast<int64_t>(0LL));
                                      if (((n >= static_cast<int64_t>(1LL)) && (n <= static_cast<int64_t>(12LL)))) {
                                        base = ((ShortcutCatalog__key_f1() + n) - static_cast<int64_t>(1LL));
                                        has_base = true;
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(1394);
  if ((!has_base)) {
    return ben::None;
  }
  BEN_TRACE_LINE(1396);
  return ben::some((base | mods));
}

ben::Array<ShortcutDef> ShortcutCatalog__defs() {
  BEN_TRACE_FN("ShortcutCatalog__defs", "src/core/config.ben", 1398);
  BEN_TRACE_LINE(1399);
  ben::Array<ShortcutDef> out;
  BEN_TRACE_LINE(1400);
  int64_t n = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(1401);
  while ((n <= static_cast<int64_t>(9LL))) {
    auto kc = ((ShortcutCatalog__key_meta() | ShortcutCatalog__key_ctrl()) | (static_cast<int64_t>(48LL) + n));
    out.push_back(ShortcutDef{(ben::String("snap-zone-") + ben::to_str(n)), (ben::String("Snap window to zone ") + ben::to_str(n)), ShortcutCatalog__keycode_to_string(kc), kc});
    n += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1405);
  n = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(1406);
  while ((n <= static_cast<int64_t>(9LL))) {
    auto kc = ((ShortcutCatalog__key_meta() | ShortcutCatalog__key_shift()) | (static_cast<int64_t>(48LL) + n));
    out.push_back(ShortcutDef{(ben::String("use-layout-") + ben::to_str(n)), (ben::String("Use layout ") + ben::to_str(n)), ShortcutCatalog__keycode_to_string(kc), kc});
    n += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1411);
  auto fixed = ben::make_arr_or_tup(ben::make_arr_or_tup(ben::String("next-zone"), ben::String("Snap window to next zone"), ben::String("Ctrl+Alt+Right")), ben::make_arr_or_tup(ben::String("previous-zone"), ben::String("Snap window to previous zone"), ben::String("Ctrl+Alt+Left")), ben::make_arr_or_tup(ben::String("next-layout"), ben::String("Next layout"), ben::String("Meta+Shift+PgDown")), ben::make_arr_or_tup(ben::String("previous-layout"), ben::String("Previous layout"), ben::String("Meta+Shift+PgUp")), ben::make_arr_or_tup(ben::String("snap-focused"), ben::String("Snap focused window"), ben::String("Meta+Shift+Space")), ben::make_arr_or_tup(ben::String("snap-all"), ben::String("Snap all windows"), ben::String("Meta+Space")), ben::make_arr_or_tup(ben::String("toggle-overlay"), ben::String("Toggle zone overlay"), ben::String("Ctrl+Alt+C")));
  BEN_TRACE_LINE(1420);
  { auto __ben_iter = fixed;
  for (const auto& fx : __ben_iter) {
    auto kc = ben::or_else(ShortcutCatalog__string_to_keycode(ben::get_idx<2>(fx)), static_cast<int64_t>(0LL));
    out.push_back(ShortcutDef{ben::get_idx<0>(fx), ben::get_idx<1>(fx), ben::get_idx<2>(fx), kc});
  } }
  BEN_TRACE_LINE(1424);
  auto ws_fixed = ben::make_arr_or_tup(ben::make_arr_or_tup(ben::String("show-all"), ben::String("Show everything"), ben::String("Ctrl+Alt+Space")), ben::make_arr_or_tup(ben::String("zoom-out"), ben::String("Step out a level"), ben::String("Ctrl+Alt+Up")), ben::make_arr_or_tup(ben::String("zoom-in"), ben::String("Step in toward the pointer"), ben::String("Ctrl+Alt+Down")), ben::make_arr_or_tup(ben::String("focus"), ben::String("Focus window"), ben::String("Ctrl+Alt+Return")), ben::make_arr_or_tup(ben::String("up"), ben::String("Space above"), ben::String("Ctrl+Alt+Shift+Up")), ben::make_arr_or_tup(ben::String("down"), ben::String("Space below"), ben::String("Ctrl+Alt+Shift+Down")), ben::make_arr_or_tup(ben::String("back"), ben::String("Previous view"), ben::String("Ctrl+Alt+[")), ben::make_arr_or_tup(ben::String("forward"), ben::String("Next view"), ben::String("Ctrl+Alt+]")), ben::make_arr_or_tup(ben::String("desktop"), ben::String("Toggle Desktop"), ben::String("Ctrl+Alt+D")), ben::make_arr_or_tup(ben::String("new-window"), ben::String("Split with a file manager"), ben::String("Ctrl+Alt+N")), ben::make_arr_or_tup(ben::String("float"), ben::String("Toggle floating"), ben::String("Ctrl+Alt+F")), ben::make_arr_or_tup(ben::String("frame"), ben::String("Frame a rectangle"), ben::String("Meta+Shift+R")), ben::make_arr_or_tup(ben::String("next-tab"), ben::String("Next workspace tab"), ben::String("Ctrl+Alt+Tab")), ben::make_arr_or_tup(ben::String("previous-tab"), ben::String("Previous workspace tab"), ben::String("Ctrl+Alt+Shift+Tab")), ben::make_arr_or_tup(ben::String("undo"), ben::String("Undo workspace change"), ben::String("Ctrl+Alt+Z")), ben::make_arr_or_tup(ben::String("redo"), ben::String("Redo workspace change"), ben::String("Ctrl+Alt+Shift+Z")), ben::make_arr_or_tup(ben::String("disable"), ben::String("Restore windows and disable nested workspaces"), ben::String("Meta+Ctrl+Shift+F12")));
  BEN_TRACE_LINE(1443);
  { auto __ben_iter = ws_fixed;
  for (const auto& wf : __ben_iter) {
    auto kc = ben::or_else(ShortcutCatalog__string_to_keycode(ben::get_idx<2>(wf)), static_cast<int64_t>(0LL));
    out.push_back(ShortcutDef{(ben::String("workspace-") + ben::to_str(ben::get_idx<0>(wf))), (ben::String("Workspace ") + ben::to_str(ben::get_idx<1>(wf))), ben::get_idx<2>(wf), kc});
  } }
  BEN_TRACE_LINE(1447);
  n = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(1448);
  while ((n <= static_cast<int64_t>(9LL))) {
    auto kc_s = (((ShortcutCatalog__key_ctrl() | ShortcutCatalog__key_alt()) | ShortcutCatalog__key_shift()) | (static_cast<int64_t>(48LL) + n));
    out.push_back(ShortcutDef{(ben::String("workspace-save-view-") + ben::to_str(n)), (ben::String("Workspace Save view ") + ben::to_str(n)), ShortcutCatalog__keycode_to_string(kc_s), kc_s});
    auto kc_l = ((ShortcutCatalog__key_ctrl() | ShortcutCatalog__key_alt()) | (static_cast<int64_t>(48LL) + n));
    out.push_back(ShortcutDef{(ben::String("workspace-load-view-") + ben::to_str(n)), (ben::String("Workspace Go to view ") + ben::to_str(n)), ShortcutCatalog__keycode_to_string(kc_l), kc_l});
    n += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1454);
  return out;
}

ben::Array<ShortcutDef> ShortcutCatalog__read_shortcuts(const Settings& settings) {
  BEN_TRACE_FN("ShortcutCatalog__read_shortcuts", "src/core/config.ben", 1456);
  BEN_TRACE_LINE(1457);
  auto defs = ShortcutCatalog__defs();
  BEN_TRACE_LINE(1458);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1459);
  while ((i < __ben_field_or_len(ShortcutCatalog__defs()))) {
    auto d = ShortcutCatalog__defs()[i];
    auto ov = Settings__get_shortcut_override(settings, d.id);
    if (ov.is_some()) {
      d.sequence = ben::or_else(ov, ben::String(""));
      ShortcutCatalog__defs().set(i, d);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1466);
  return ShortcutCatalog__defs();
}

ben::String ShortcutCatalog__shortcuts_json(const Settings& settings) {
  BEN_TRACE_FN("ShortcutCatalog__shortcuts_json", "src/core/config.ben", 1468);
  BEN_TRACE_LINE(1469);
  auto list = ShortcutCatalog__read_shortcuts(settings);
  BEN_TRACE_LINE(1470);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(1471);
  { auto __ben_iter = list;
  for (const auto& d : __ben_iter) {
    items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), d.id), json__kv(ben::String("friendly"), d.friendly), json__kv(ben::String("sequence"), d.sequence))));
  } }
  BEN_TRACE_LINE(1477);
  return json__arr(items);
}

ben::Result<ben::Unit, ben::String> ShortcutCatalog__set_foreign_shortcut(Settings& settings, const ben::String& id, const ben::String& sequence) {
  BEN_TRACE_FN("ShortcutCatalog__set_foreign_shortcut", "src/core/config.ben", 1479);
  BEN_TRACE_LINE(1480);
  auto friendly = ben::String("");
  BEN_TRACE_LINE(1481);
  { auto __ben_iter = ShortcutCatalog__defs();
  for (const auto& d : __ben_iter) {
    if ((d.id == id)) {
      friendly = d.friendly;
      break;
    }
  } }
  BEN_TRACE_LINE(1485);
  if (friendly.empty()) {
    return __ben_try_err((ben::String("unknown shortcut id ") + ben::to_str(id)));
  }
  BEN_TRACE_LINE(1487);
  auto seq = sequence.trim();
  BEN_TRACE_LINE(1488);
  if ((!seq.empty())) {
    auto kc_opt = ShortcutCatalog__string_to_keycode(seq);
    if (kc_opt.is_none()) {
      return __ben_try_err((ben::String("invalid key sequence '") + ben::to_str(seq) + ben::String("'")));
    }
  }
  BEN_TRACE_LINE(1492);
  Settings__set_shortcut_override(settings, id, seq);
  BEN_TRACE_LINE(1493);
  (void)(Settings__save(settings));
  BEN_TRACE_LINE(1494);
  auto action_name = (ben::String("FanzyZones: ") + ben::to_str(friendly));
  BEN_TRACE_LINE(1495);
  auto kc = ben::or_else(ShortcutCatalog__string_to_keycode(seq), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1496);
  (void)(process__run_sh((ben::String("busctl --user call org.kde.kglobalaccel /kglobalaccel org.kde.KGlobalAccel setForeignShortcut asai 4 kwin '") + ben::to_str(action_name) + ben::String("' KWin '") + ben::to_str(action_name) + ben::String("' 1 ") + ben::to_str(kc) + ben::String(" >/dev/null 2>&1"))));
  BEN_TRACE_LINE(1497);
  return ben::Unit{};
}

void ShortcutCatalog__apply_default_bindings(const Settings& settings) {
  BEN_TRACE_FN("ShortcutCatalog__apply_default_bindings", "src/core/config.ben", 1499);
  BEN_TRACE_LINE(1500);
  { auto __ben_iter = ShortcutCatalog__read_shortcuts(settings);
  for (const auto& d : __ben_iter) {
    if ((!d.sequence.empty())) {
      auto action_name = (ben::String("FanzyZones: ") + ben::to_str(d.friendly));
      auto kc = ben::or_else(ShortcutCatalog__string_to_keycode(d.sequence), d.default_key);
      (void)(process__run_sh((ben::String("busctl --user call org.kde.kglobalaccel /kglobalaccel org.kde.KGlobalAccel setForeignShortcut asai 4 kwin '") + ben::to_str(action_name) + ben::String("' KWin '") + ben::to_str(action_name) + ben::String("' 1 ") + ben::to_str(kc) + ben::String(" >/dev/null 2>&1"))));
    }
  } }
}

