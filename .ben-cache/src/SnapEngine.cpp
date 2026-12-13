#include "ben_common.hpp"

ben::Array<PixelRect> SnapEngine__compute_zone_rects(const Layout& layout, const PixelRect& screen, int64_t gap, int64_t outer_padding) {
  BEN_TRACE_FN("SnapEngine__compute_zone_rects", "src/core/config.ben", 1169);
  BEN_TRACE_LINE(1170);
  ben::Array<PixelRect> out;
  BEN_TRACE_LINE(1171);
  { auto __ben_iter = layout.zones;
  for (const auto& z : __ben_iter) {
    out.push_back(Zone__to_pixels(z, screen, gap, outer_padding));
  } }
  BEN_TRACE_LINE(1173);
  return out;
}

int64_t SnapEngine__snap_engine(const Layout& layout, const PixelRect& screen, int64_t gap, int64_t outer_padding, int64_t px, int64_t py) {
  BEN_TRACE_FN("SnapEngine__snap_engine", "src/core/config.ben", 1175);
  BEN_TRACE_LINE(1176);
  return SnapEngine__hit_test_zone(layout, screen, gap, outer_padding, px, py);
}

int64_t SnapEngine__hit_test_zone(const Layout& layout, const PixelRect& screen, int64_t gap, int64_t outer_padding, int64_t px, int64_t py) {
  BEN_TRACE_FN("SnapEngine__hit_test_zone", "src/core/config.ben", 1178);
  BEN_TRACE_LINE(1179);
  auto rects = SnapEngine__compute_zone_rects(layout, screen, gap, outer_padding);
  BEN_TRACE_LINE(1180);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1181);
  while ((i < __ben_field_or_len(rects))) {
    auto r = rects[i];
    if (((((px >= r.x) && (px <= (r.x + r.width))) && (py >= r.y)) && (py <= (r.y + r.height)))) {
      return i;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1186);
  return (-static_cast<int64_t>(1LL));
}

int64_t SnapEngine__next_zone_index(int64_t current, int64_t count) {
  BEN_TRACE_FN("SnapEngine__next_zone_index", "src/core/config.ben", 1188);
  BEN_TRACE_LINE(1189);
  if ((count <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1191);
  return ((current + static_cast<int64_t>(1LL)) % count);
}

int64_t SnapEngine__prev_zone_index(int64_t current, int64_t count) {
  BEN_TRACE_FN("SnapEngine__prev_zone_index", "src/core/config.ben", 1193);
  BEN_TRACE_LINE(1194);
  if ((count <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1196);
  return (((current - static_cast<int64_t>(1LL)) + count) % count);
}

ben::String SnapEngine__kwin_snap_script(const Settings& settings, int64_t layout_idx, int64_t zone_idx) {
  BEN_TRACE_FN("SnapEngine__kwin_snap_script", "src/core/config.ben", 1198);
  BEN_TRACE_LINE(1199);
  auto layout = settings.layouts[layout_idx];
  BEN_TRACE_LINE(1200);
  auto zone = layout.zones[zone_idx];
  BEN_TRACE_LINE(1201);
  ben::Array<ben::String> skip_items;
  BEN_TRACE_LINE(1202);
  { auto __ben_iter = settings.skipped_window_classes;
  for (const auto& sc : __ben_iter) {
    skip_items.push_back(json__quote(sc));
  } }
  BEN_TRACE_LINE(1204);
  auto action_json = json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("layoutIndex"), layout_idx), json__kv_int(ben::String("zoneIndex"), zone_idx), json__kv_int(ben::String("layoutPadding"), layout.padding), json__kv_int(ben::String("gap"), settings.gap), json__kv_int(ben::String("outerPadding"), settings.outer_padding), JsonHelper__kv_raw(ben::String("skippedWindowClasses"), json__arr(skip_items)), JsonHelper__kv_raw(ben::String("zone"), __ben_json_val(zone))));
  BEN_TRACE_LINE(1213);
  return (ben::String("import QtQuick\nimport org.kde.kwin\nItem {\n    property var action: (") + ben::to_str(action_json) + ben::String(")\n    Component.onCompleted: {\n        var client = Workspace.activeWindow;\n        if (!client || client.desktopWindow || client.dock) return;\n        var area = Workspace.clientArea(KWin.MaximizeArea, client);\n        var op = Math.max(0, action.outerPadding);\n        var g = Math.max(0, action.gap);\n        var uw = Math.max(1, area.width - op * 2);\n        var uh = Math.max(1, area.height - op * 2);\n        var z = action.zone;\n        var rx = Math.round(area.x + op + uw * z.x + g / 2);\n        var ry = Math.round(area.y + op + uh * z.y + g / 2);\n        var rw = Math.max(1, Math.round(uw * z.width - g));\n        var rh = Math.max(1, Math.round(uh * z.height - g));\n        client.frameGeometry = Qt.rect(rx, ry, rw, rh);\n    }\n}"));
}

ben::Result<ben::String, ben::String> SnapEngine__snap_to_zone(const Settings& settings, int64_t layout_idx, int64_t zone_idx) {
  BEN_TRACE_FN("SnapEngine__snap_to_zone", "src/core/config.ben", 1236);
  BEN_TRACE_LINE(1237);
  if (((layout_idx < static_cast<int64_t>(0LL)) || (layout_idx >= __ben_field_or_len(settings.layouts)))) {
    return __ben_try_err((ben::String("layout ") + ben::to_str((layout_idx + static_cast<int64_t>(1LL))) + ben::String(" does not exist")));
  }
  BEN_TRACE_LINE(1239);
  auto layout = settings.layouts[layout_idx];
  BEN_TRACE_LINE(1240);
  if (((zone_idx < static_cast<int64_t>(0LL)) || (zone_idx >= __ben_field_or_len(layout.zones)))) {
    return __ben_try_err((ben::String("zone ") + ben::to_str((zone_idx + static_cast<int64_t>(1LL))) + ben::String(" does not exist in ") + ben::to_str(layout.name)));
  }
  BEN_TRACE_LINE(1242);
  auto zone = layout.zones[zone_idx];
  BEN_TRACE_LINE(1243);
  auto px = Zone__to_pixels(zone, PixelRect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1920LL), static_cast<int64_t>(1080LL)}, settings.gap, settings.outer_padding);
  BEN_TRACE_LINE(1244);
  auto script = SnapEngine__kwin_snap_script(settings, layout_idx, zone_idx);
  BEN_TRACE_LINE(1245);
  auto tmp_qml = (ben::String("/tmp/fanzyzones-snap-") + ben::to_str(time__now_millis().value) + ben::String(".qml"));
  BEN_TRACE_LINE(1246);
  (void)(fs__write_text(tmp_qml, script));
  BEN_TRACE_LINE(1247);
  auto r = process__run_sh((ben::String("busctl --user call org.kde.KWin /Scripting org.kde.kwin.Scripting loadDeclarativeScript ss '") + ben::to_str(tmp_qml) + ben::String("' fanzyzones_snap_once >/dev/null 2>&1")));
  BEN_TRACE_LINE(1248);
  if (static_cast<bool>(r)) {
    (void)(process__run_sh(ben::String("busctl --user call org.kde.KWin /Scripting org.kde.kwin.Scripting start >/dev/null 2>&1")));
    (void)(process__run_sh(ben::String("busctl --user call org.kde.KWin /Scripting org.kde.kwin.Scripting unloadScript s fanzyzones_snap_once >/dev/null 2>&1")));
    (void)(fs__remove_file(tmp_qml));
    return (ben::String("Snapped active window to ") + ben::to_str(layout.name) + ben::String(" zone ") + ben::to_str((zone_idx + static_cast<int64_t>(1LL))) + ben::String(" (") + ben::to_str(px.x) + ben::String(",") + ben::to_str(px.y) + ben::String(" ") + ben::to_str(px.width) + ben::String("x") + ben::to_str(px.height) + ben::String(")"));
  }
  BEN_TRACE_LINE(1253);
  (void)(fs__remove_file(tmp_qml));
  BEN_TRACE_LINE(1254);
  return (ben::String("Prepared snap for ") + ben::to_str(layout.name) + ben::String(" zone ") + ben::to_str((zone_idx + static_cast<int64_t>(1LL))) + ben::String(" (") + ben::to_str(px.x) + ben::String(",") + ben::to_str(px.y) + ben::String(" ") + ben::to_str(px.width) + ben::String("x") + ben::to_str(px.height) + ben::String(")"));
}

