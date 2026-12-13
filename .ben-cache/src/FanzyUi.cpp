#include "ben_common.hpp"

Color FanzyUi__accent_color(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__accent_color", "src/ui/main_window.ben", 278);
  BEN_TRACE_LINE(279);
  return ui__rgb(state.accent_r, state.accent_g, state.accent_b);
}

ben::String FanzyUi__active_layout_name(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__active_layout_name", "src/ui/main_window.ben", 281);
  BEN_TRACE_LINE(282);
  if (((state.active_layout >= static_cast<int64_t>(0LL)) && (state.active_layout < __ben_field_or_len(state.layouts)))) {
    return state.layouts[state.active_layout].name;
  }
  BEN_TRACE_LINE(284);
  return ben::String("Two Panes");
}

ben::Array<El> FanzyUi__build_layout_menu(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__build_layout_menu", "src/ui/main_window.ben", 286);
  BEN_TRACE_LINE(287);
  auto card_bg = ui__rgb(static_cast<int64_t>(39LL), static_cast<int64_t>(40LL), static_cast<int64_t>(44LL));
  BEN_TRACE_LINE(288);
  auto card_bd = ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(58LL), static_cast<int64_t>(63LL));
  BEN_TRACE_LINE(289);
  auto accent = FanzyUi__accent_color(state);
  BEN_TRACE_LINE(290);
  auto fg = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL));
  BEN_TRACE_LINE(291);
  auto muted = ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(160LL), static_cast<int64_t>(168LL));
  BEN_TRACE_LINE(293);
  ben::Array<El> disp_pills;
  BEN_TRACE_LINE(294);
  { auto __ben_iter = state.displays;
  for (const auto& d : __ben_iter) {
    auto is_sel = (d == state.target_display);
    auto prefix = ben::String("○ ");
    if (is_sel) {
      prefix = ben::String("● ");
    }
    disp_pills.push_back(ui__Button((ben::to_str(prefix) + ben::to_str(d)), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, is_sel, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("display:") + ben::to_str(d))));
  } }
  BEN_TRACE_LINE(301);
  auto disp_card = ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Display Layout Assignment:"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(190LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), disp_pills), ui__Button(ben::String("New Custom Layout…"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("menu:new_layout")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(309);
  auto sm = state.snap_mode;
  BEN_TRACE_LINE(310);
  auto snap_card = ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Snap Trigger:"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(110LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Button(ben::String("Shift + Drag"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, (sm == ben::String("modifier")), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("snapmode:modifier")), ui__Button((ben::String("Top Edge (") + ben::to_str(state.snap_trigger_distance) + ben::String("px)")), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, (sm == ben::String("distance")), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("snapmode:distance")), ui__Button(ben::String("Auto"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, (sm == ben::String("auto")), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("snapmode:auto")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Overlay"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("tab:4")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(321);
  ben::Array<El> rows = ben::make_arr_or_tup(ben::move(disp_card), ben::move(snap_card), ui__Label(ben::String("LayoutMenu — Click layout to activate, or click a pane in zone_preview to snap-zone"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String("")));
  BEN_TRACE_LINE(327);
  auto menu_active = state.display_active_layout;
  BEN_TRACE_LINE(328);
  { auto __ben_iter = state.ordered_indexes;
  for (const auto& idx : __ben_iter) {
    if (((idx < static_cast<int64_t>(0LL)) || (idx >= __ben_field_or_len(state.layouts)))) {
      continue;
    }
    auto lay = state.layouts[idx];
    auto is_act = (idx == menu_active);
    auto bd = card_bd;
    if (is_act) {
      bd = accent;
    }
    auto tag = (ben::String("Built-in · ") + ben::to_str(__ben_field_or_len(lay.zones)) + ben::String(" zones"));
    if ((!lay.is_built_in)) {
      tag = (ben::String("Custom · ") + ben::to_str(__ben_field_or_len(lay.zones)) + ben::String(" zones"));
    }
    if (is_act) {
      tag = (ben::String("Active · ") + ben::to_str(__ben_field_or_len(lay.zones)) + ben::String(" zones"));
    }
    ben::Array<El> btns = ben::make_arr_or_tup(ui__Button(ben::String("Apply"), static_cast<int64_t>(58LL), static_cast<int64_t>(24LL), static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, is_act, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("set-layout:") + ben::to_str(idx))), ui__Button(ben::String("Edit"), static_cast<int64_t>(52LL), static_cast<int64_t>(24LL), static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("edit-layout:") + ben::to_str(idx))));
    if ((!lay.is_built_in)) {
      btns.push_back(ui__Button(ben::String("Delete"), static_cast<int64_t>(62LL), static_cast<int64_t>(24LL), static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("delete-layout:") + ben::to_str(idx))));
    }
    auto row_card = ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), card_bg, bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(74LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(210LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(lay.name, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, (ben::String("set-layout:") + ben::to_str(idx))), ui__Label(tag, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String("")), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), btns))), ui__Card(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(72LL), static_cast<int64_t>(1LL), static_cast<int64_t>(6LL), ui__rgb(static_cast<int64_t>(24LL), static_cast<int64_t>(25LL), static_cast<int64_t>(28LL)), bd, (ben::String("diagram:") + ben::to_str(idx)), {}))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
    rows.push_back(row_card);
  } }
  BEN_TRACE_LINE(361);
  rows.push_back(ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("← Prev Zone"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:prev_zone")), ui__Button(ben::String("Next Zone →"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:next_zone")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Sync KWin"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:sync_kwin")), ui__Button(ben::String("Reload KWin"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:reload_kwin")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(370);
  return rows;
}

ben::Array<El> FanzyUi__build_layout_editor(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__build_layout_editor", "src/ui/main_window.ben", 372);
  BEN_TRACE_LINE(373);
  auto card_bg = ui__rgb(static_cast<int64_t>(39LL), static_cast<int64_t>(40LL), static_cast<int64_t>(44LL));
  BEN_TRACE_LINE(374);
  auto card_bd = ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(58LL), static_cast<int64_t>(63LL));
  BEN_TRACE_LINE(375);
  auto fg = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL));
  BEN_TRACE_LINE(376);
  auto muted = ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(160LL), static_cast<int64_t>(168LL));
  BEN_TRACE_LINE(377);
  auto ed = state.editor;
  BEN_TRACE_LINE(378);
  auto has_sel = ((ed.selected_idx >= static_cast<int64_t>(0LL)) && (ed.selected_idx < __ben_field_or_len(ed.zones)));
  BEN_TRACE_LINE(380);
  auto sel_info = ben::String("No zone selected");
  BEN_TRACE_LINE(381);
  if (has_sel) {
    auto sz = ed.zones[ed.selected_idx];
    auto x_pct = UiMath__round_i64((sz.x * 100.0));
    auto y_pct = UiMath__round_i64((sz.y * 100.0));
    auto w_pct = UiMath__round_i64((sz.width * 100.0));
    auto h_pct = UiMath__round_i64((sz.height * 100.0));
    sel_info = (ben::String("Selected Zone ") + ben::to_str((ed.selected_idx + static_cast<int64_t>(1LL))) + ben::String(": x=") + ben::to_str(x_pct) + ben::String("% y=") + ben::to_str(y_pct) + ben::String("% w=") + ben::to_str(w_pct) + ben::String("% h=") + ben::to_str(h_pct) + ben::String("%"));
  }
  BEN_TRACE_LINE(389);
  return ben::make_arr_or_tup(ui__Label(ben::String("LayoutEditor — Draw, move, resize, split_zone, and save_layout"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__TextField(ed.layout_name, ben::String("Layout name"), ed.name_focused, static_cast<int64_t>(190LL), ben::String("editor:name"), ben::String(""), static_cast<int64_t>(0LL)), ui__Button(ben::String("Add Pane"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:add")), ui__Button(ben::String("Split L|R"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, has_sel, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:split_h")), ui__Button(ben::String("Split T/B"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, has_sel, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:split_v")), ui__Button(ben::String("Delete"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, (has_sel && (__ben_field_or_len(ed.zones) > static_cast<int64_t>(1LL))), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:del")), ui__Switch(ben::String("Grid"), ed.snap_to_grid, static_cast<int64_t>(36LL), ben::String("editor:grid")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Save Layout"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:save_layout")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(320LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), ui__rgb(static_cast<int64_t>(22LL), static_cast<int64_t>(23LL), static_cast<int64_t>(26LL)), card_bd, ben::String("editor:canvas"), {}), ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(sel_info, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), muted, ben::String("")), ui__Button(ben::String("←"), static_cast<int64_t>(32LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:nudge_left")), ui__Button(ben::String("→"), static_cast<int64_t>(32LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:nudge_right")), ui__Button(ben::String("↑"), static_cast<int64_t>(32LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:nudge_up")), ui__Button(ben::String("↓"), static_cast<int64_t>(32LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:nudge_down")), ui__Button(ben::String("W-"), static_cast<int64_t>(36LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:shrink_w")), ui__Button(ben::String("W+"), static_cast<int64_t>(36LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:grow_w")), ui__Button(ben::String("H-"), static_cast<int64_t>(36LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:shrink_h")), ui__Button(ben::String("H+"), static_cast<int64_t>(36LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("editor:grow_h")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
}

ben::Array<El> FanzyUi__build_config_general(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__build_config_general", "src/ui/main_window.ben", 419);
  BEN_TRACE_LINE(420);
  auto card_bg = ui__rgb(static_cast<int64_t>(39LL), static_cast<int64_t>(40LL), static_cast<int64_t>(44LL));
  BEN_TRACE_LINE(421);
  auto card_bd = ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(58LL), static_cast<int64_t>(63LL));
  BEN_TRACE_LINE(422);
  auto fg = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL));
  BEN_TRACE_LINE(423);
  auto muted = ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(160LL), static_cast<int64_t>(168LL));
  BEN_TRACE_LINE(424);
  auto sm = state.snap_mode;
  BEN_TRACE_LINE(425);
  auto op_pct = UiMath__round_i64((state.overlay_opacity * 100.0));
  BEN_TRACE_LINE(427);
  return ben::make_arr_or_tup(ui__Label(ben::String("ConfigGeneral — Snapping, Gaps, Padding, Overlay Color & Workspace"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Snap Mode (snap_mode)"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Shift + Drag (Modifier)"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, (sm == ben::String("modifier")), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("snapmode:modifier")), ui__Button((ben::String("Top Edge Distance (") + ben::to_str(state.snap_trigger_distance) + ben::String("px)")), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, (sm == ben::String("distance")), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("snapmode:distance")), ui__Button(ben::String("Auto-Snap on Drag"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, (sm == ben::String("auto")), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("snapmode:auto")))), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Trigger distance: ") + ben::to_str(state.snap_trigger_distance) + ben::String(" px")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(210LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String("")), ui__Button(ben::String("-10"), static_cast<int64_t>(44LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:trig_dec")), ui__Button(ben::String("+10"), static_cast<int64_t>(44LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:trig_inc")))))), ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Zone Geometry & Overlay (gap, outer_padding, overlay_opacity, highlight_color)"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Gap between zones: ") + ben::to_str(state.gap) + ben::String(" px")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(210LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Button(ben::String("-2"), static_cast<int64_t>(40LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:gap_dec")), ui__Button(ben::String("+2"), static_cast<int64_t>(40LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:gap_inc")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Label((ben::String("outer_padding: ") + ben::to_str(state.outer_padding) + ben::String(" px")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(170LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Button(ben::String("-4"), static_cast<int64_t>(40LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:pad_dec")), ui__Button(ben::String("+4"), static_cast<int64_t>(40LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:pad_inc")))), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("overlay_opacity: ") + ben::to_str(op_pct) + ben::String("%")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(210LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Button(ben::String("-5%"), static_cast<int64_t>(44LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:op_dec")), ui__Button(ben::String("+5%"), static_cast<int64_t>(44LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:op_inc")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Label((ben::String("highlight_color (") + ben::to_str(state.accent_r) + ben::String(",") + ben::to_str(state.accent_g) + ben::String(",") + ben::to_str(state.accent_b) + ben::String(")")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String("")))), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Blue"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, ((state.accent_b > static_cast<int64_t>(200LL)) && (state.accent_r < static_cast<int64_t>(80LL))), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("color:blue")), ui__Button(ben::String("Teal"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("color:teal")), ui__Button(ben::String("Purple"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("color:purple")), ui__Button(ben::String("Amber"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("color:amber")), ui__Button(ben::String("Rose"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("color:rose")), ui__Button(ben::String("Green"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("color:green")))))), ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), ben::make_arr_or_tup(ui__Switch(ben::String("Show zone numbers overlay (show_zone_numbers)"), state.show_zone_numbers, static_cast<int64_t>(36LL), ben::String("toggle:nums")), ui__Switch(ben::String("Enable zone overlay during drag (enable_zone_overlay)"), state.enable_zone_overlay, static_cast<int64_t>(36LL), ben::String("toggle:overlay")), ui__Switch(ben::String("Show top-edge layout selector strip (enable_zone_selector)"), state.enable_zone_selector, static_cast<int64_t>(36LL), ben::String("toggle:selector")), ui__Switch(ben::String("Track active layout per screen (track_layout_per_screen)"), state.track_layout_per_screen, static_cast<int64_t>(36LL), ben::String("toggle:perscreen")), ui__Switch(ben::String("Track active layout per desktop (track_layout_per_desktop)"), state.track_layout_per_desktop, static_cast<int64_t>(36LL), ben::String("toggle:perdesk")), ui__Switch(ben::String("Enable global keyboard shortcuts"), state.keyboard_shortcuts_enabled, static_cast<int64_t>(36LL), ben::String("toggle:shortcuts")), ui__Switch(ben::String("Macsimize maximized windows to new desktop"), state.macsimize_maximized, static_cast<int64_t>(36LL), ben::String("toggle:macsimize")), ui__Switch(ben::String("Bottom-up MRU layout menu ordering"), state.layout_menu_bottom_up, static_cast<int64_t>(36LL), ben::String("toggle:bottomup")))), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Save Settings"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:save")), ui__Button(ben::String("Reset Defaults"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("cfg:reset")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Label((ben::String("Settings: ") + ben::to_str(state.settings_path)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String("")))));
}

ben::Array<El> FanzyUi__build_config_shortcuts(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__build_config_shortcuts", "src/ui/main_window.ben", 487);
  BEN_TRACE_LINE(488);
  auto card_bg = ui__rgb(static_cast<int64_t>(39LL), static_cast<int64_t>(40LL), static_cast<int64_t>(44LL));
  BEN_TRACE_LINE(489);
  auto card_bd = ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(58LL), static_cast<int64_t>(63LL));
  BEN_TRACE_LINE(490);
  auto fg = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL));
  BEN_TRACE_LINE(491);
  auto muted = ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(160LL), static_cast<int64_t>(168LL));
  BEN_TRACE_LINE(493);
  ben::Array<El> rows = ben::make_arr_or_tup(ui__Label(ben::String("ConfigShortcuts — View and rebind global shortcuts (set-shortcut)"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Rebind '") + ben::to_str(state.selected_shortcut_id) + ben::String("':")), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(210LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__TextField(state.shortcut_draft, ben::String("e.g. Meta+Ctrl+1"), state.shortcut_focused, static_cast<int64_t>(170LL), ben::String("shortcut:input"), ben::String(""), static_cast<int64_t>(0LL)), ui__Button(ben::String("Apply (set-shortcut)"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("shortcut:apply")), ui__Button(ben::String("Unbind"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("shortcut:unbind")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(505);
  int64_t shown = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(506);
  { auto __ben_iter = state.shortcuts;
  for (const auto& d : __ben_iter) {
    if ((shown >= static_cast<int64_t>(24LL))) {
      break;
    }
    auto is_sel = (d.id == state.selected_shortcut_id);
    auto seq_lbl = d.sequence;
    if (seq_lbl.empty()) {
      seq_lbl = ben::String("(Unbound)");
    }
    rows.push_back(ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), card_bg, card_bd, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(d.friendly, static_cast<int64_t>(12LL), is_sel, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Label(d.id, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(165LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String("")), ui__Button(seq_lbl, static_cast<int64_t>(140LL), static_cast<int64_t>(24LL), static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, is_sel, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("shortcut:pick:") + ben::to_str(d.id))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    shown += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(521);
  return rows;
}

ben::Array<El> FanzyUi__build_zone_overlay(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__build_zone_overlay", "src/ui/main_window.ben", 523);
  BEN_TRACE_LINE(524);
  auto card_bg = ui__rgb(static_cast<int64_t>(39LL), static_cast<int64_t>(40LL), static_cast<int64_t>(44LL));
  BEN_TRACE_LINE(525);
  auto card_bd = ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(58LL), static_cast<int64_t>(63LL));
  BEN_TRACE_LINE(526);
  auto fg = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL));
  BEN_TRACE_LINE(527);
  auto muted = ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(160LL), static_cast<int64_t>(168LL));
  BEN_TRACE_LINE(528);
  auto op_pct = UiMath__round_i64((state.overlay_opacity * 100.0));
  BEN_TRACE_LINE(529);
  auto lname = FanzyUi__active_layout_name(state);
  BEN_TRACE_LINE(531);
  return ben::make_arr_or_tup(ui__Label((ben::String("ZoneOverlay, Top-Edge zone_selector & DropPreview — ") + ben::to_str(lname) + ben::String(" (opacity ") + ben::to_str(op_pct) + ben::String("%)")), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(70LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), ui__rgb(static_cast<int64_t>(26LL), static_cast<int64_t>(27LL), static_cast<int64_t>(31LL)), card_bd, ben::String("overlay:selector"), {}), ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(350LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), ui__rgb(static_cast<int64_t>(18LL), static_cast<int64_t>(20LL), static_cast<int64_t>(24LL)), card_bd, ben::String("overlay:canvas"), {}), ui__Label(ben::String("Click any layout in the top-edge zone_selector strip or click a zone to preview DropPreview and snap-zone."), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String("")));
}

ben::Array<El> FanzyUi__build_workspace_views(const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__build_workspace_views", "src/ui/main_window.ben", 538);
  BEN_TRACE_LINE(539);
  auto card_bg = ui__rgb(static_cast<int64_t>(39LL), static_cast<int64_t>(40LL), static_cast<int64_t>(44LL));
  BEN_TRACE_LINE(540);
  auto card_bd = ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(58LL), static_cast<int64_t>(63LL));
  BEN_TRACE_LINE(541);
  auto fg = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL));
  BEN_TRACE_LINE(542);
  auto muted = ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(160LL), static_cast<int64_t>(168LL));
  BEN_TRACE_LINE(544);
  ben::Array<El> view_btns;
  BEN_TRACE_LINE(545);
  int64_t v = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(546);
  while ((v <= static_cast<int64_t>(9LL))) {
    view_btns.push_back(ui__Button(ben::to_str(v), static_cast<int64_t>(36LL), static_cast<int64_t>(28LL), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, (state.ws_active_view == v), true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("ws:load_view:") + ben::to_str(v))));
    v += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(550);
  ben::Array<El> rows = ben::make_arr_or_tup(ui__Label(ben::String("WorkspaceScene, WorkspaceChrome, WorkspaceSetup & WorkspaceSupport"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Switch(ben::String("Nested Workspace Enabled"), state.nested_enabled, static_cast<int64_t>(36LL), ben::String("ws:toggle_enabled")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("WorkspaceSetup…"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:open_setup")), ui__Button(ben::String("Check Updates"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:check_updates")), ui__Button(ben::String("Diagnostics"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:diagnostics")))), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("← Back"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:back")), ui__Button(ben::String("Forward →"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:forward")), ui__Button(ben::String("Desktop"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, state.ws_show_desktop, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:desktop")), ui__Button(ben::String("Show All"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, state.ws_show_all, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:show_all")), ui__Button(ben::String("Arrange"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:arrange")), ui__Button(ben::String("Float/Dock"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, state.ws_floating_win, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:toggle_float")), ui__Button((ben::String("Save View ") + ben::to_str(state.ws_active_view)), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:save_view")))), ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), view_btns))), ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(250LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), ui__rgb(static_cast<int64_t>(20LL), static_cast<int64_t>(22LL), static_cast<int64_t>(26LL)), card_bd, ben::String("ws:scene"), {}));
  BEN_TRACE_LINE(574);
  if (state.ws_setup_open) {
    rows.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, FanzyUi__accent_color(state), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("WorkspaceSetup Wizard — Arrange windows into nested scopes & tabs"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__WrapLabel(ben::String("Enable nested workspaces to dock windows side-by-side, group windows into tabs with WorkspaceChrome titlebars, and save up to 9 views."), static_cast<int64_t>(12LL), false, muted), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Enable & Arrange Windows"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:setup_finish")), ui__Button(ben::String("Close Wizard"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:close_setup")))))));
  }
  BEN_TRACE_LINE(584);
  if (state.ws_support_open) {
    rows.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), card_bg, card_bd, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("WorkspaceSupport — ") + ben::to_str(state.ws_support_msg)), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__WrapLabel(state.ws_support_draft, static_cast<int64_t>(11LL), false, muted), ui__Button(ben::String("Close Support"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("ws:close_support")))));
  }
  BEN_TRACE_LINE(590);
  return rows;
}

UiTree FanzyUi__build_tree(const FanzyAppState& state, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("FanzyUi__build_tree", "src/ui/main_window.ben", 592);
  BEN_TRACE_LINE(593);
  auto bg = ui__rgb(static_cast<int64_t>(27LL), static_cast<int64_t>(28LL), static_cast<int64_t>(31LL));
  BEN_TRACE_LINE(594);
  auto hdr_bg = ui__rgb(static_cast<int64_t>(35LL), static_cast<int64_t>(36LL), static_cast<int64_t>(40LL));
  BEN_TRACE_LINE(595);
  auto fg = ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL));
  BEN_TRACE_LINE(596);
  auto muted = ui__rgb(static_cast<int64_t>(152LL), static_cast<int64_t>(156LL), static_cast<int64_t>(164LL));
  BEN_TRACE_LINE(598);
  ben::Array<El> body;
  BEN_TRACE_LINE(599);
  if ((state.active_tab == static_cast<int64_t>(0LL))) {
    body = FanzyUi__build_layout_menu(state);
  } else {
    if ((state.active_tab == static_cast<int64_t>(1LL))) {
      body = FanzyUi__build_layout_editor(state);
    } else {
      if ((state.active_tab == static_cast<int64_t>(2LL))) {
        body = FanzyUi__build_config_general(state);
      } else {
        if ((state.active_tab == static_cast<int64_t>(3LL))) {
          body = FanzyUi__build_config_shortcuts(state);
        } else {
          if ((state.active_tab == static_cast<int64_t>(4LL))) {
            body = FanzyUi__build_zone_overlay(state);
          } else {
            body = FanzyUi__build_workspace_views(state);
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(612);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_w, win_h, static_cast<int64_t>(0LL), true, bg, ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(46LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, hdr_bg, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("FanzyZones"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(110LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")), ui__Label((ben::String("v0.3.1 · ") + ben::to_str(FanzyUi__active_layout_name(state))), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), muted, ben::String("")), ui__ChromeButtons())), ui__ToolBar(static_cast<int64_t>(36LL), static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), ben::make_arr_or_tup(ui__TabButton(ben::String("Layouts"), ben::String("tab:0"), (state.active_tab == static_cast<int64_t>(0LL)), static_cast<int64_t>(0LL)), ui__TabButton(ben::String("Editor"), ben::String("tab:1"), (state.active_tab == static_cast<int64_t>(1LL)), static_cast<int64_t>(0LL)), ui__TabButton(ben::String("General"), ben::String("tab:2"), (state.active_tab == static_cast<int64_t>(2LL)), static_cast<int64_t>(0LL)), ui__TabButton(ben::String("Shortcuts"), ben::String("tab:3"), (state.active_tab == static_cast<int64_t>(3LL)), static_cast<int64_t>(0LL)), ui__TabButton(ben::String("Overlay"), ben::String("tab:4"), (state.active_tab == static_cast<int64_t>(4LL)), static_cast<int64_t>(0LL)), ui__TabButton(ben::String("Workspace"), ben::String("tab:5"), (state.active_tab == static_cast<int64_t>(5LL)), static_cast<int64_t>(0LL)))), ui__Scroll(state.scroll_y, static_cast<int64_t>(16LL), static_cast<int64_t>(10LL), static_cast<int64_t>(1LL), body), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, hdr_bg, ben::String(""), ben::make_arr_or_tup(ui__Label(state.status_msg, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), muted, ben::String("")), ui__Label(ben::String("BenUI · KWin"), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(90LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), muted, ben::String(""))))));
  BEN_TRACE_LINE(632);
  return ui__build(root, win_w, win_h);
}

void FanzyUi__draw_zone_diagram(int64_t canvas, const UiRect& r, const ben::Array<UiZone>& zones, int64_t ar, int64_t ag, int64_t ab, bool is_active, bool show_nums, int64_t gap, int64_t outer_pad, int64_t hover_idx) {
  BEN_TRACE_FN("FanzyUi__draw_zone_diagram", "src/ui/main_window.ben", 634);
  BEN_TRACE_LINE(635);
  if (((r.width < static_cast<int64_t>(12LL)) || (r.height < static_cast<int64_t>(12LL)))) {
    return;
  }
  BEN_TRACE_LINE(637);
  ui__ui_fill_rect(canvas, r.x, r.y, r.width, r.height, static_cast<int64_t>(5LL), static_cast<int64_t>(22LL), static_cast<int64_t>(24LL), static_cast<int64_t>(28LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(638);
  auto br = static_cast<int64_t>(70LL);
  BEN_TRACE_LINE(639);
  auto bg = static_cast<int64_t>(74LL);
  BEN_TRACE_LINE(640);
  auto bb = static_cast<int64_t>(82LL);
  BEN_TRACE_LINE(641);
  if (is_active) {
    br = ar;
    bg = ag;
    bb = ab;
  }
  BEN_TRACE_LINE(645);
  ui__ui_stroke_rect(canvas, r.x, r.y, r.width, r.height, static_cast<int64_t>(5LL), br, bg, bb, static_cast<int64_t>(220LL));
  BEN_TRACE_LINE(647);
  auto pad = (static_cast<int64_t>(4LL) + UiMath__min_i64((outer_pad / static_cast<int64_t>(4LL)), static_cast<int64_t>(8LL)));
  BEN_TRACE_LINE(648);
  auto ix = (r.x + pad);
  BEN_TRACE_LINE(649);
  auto iy = (r.y + pad);
  BEN_TRACE_LINE(650);
  auto iw = UiMath__max_i64((r.width - (pad * static_cast<int64_t>(2LL))), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(651);
  auto ih = UiMath__max_i64((r.height - (pad * static_cast<int64_t>(2LL))), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(652);
  auto g = (static_cast<int64_t>(2LL) + UiMath__min_i64((gap / static_cast<int64_t>(4LL)), static_cast<int64_t>(6LL)));
  BEN_TRACE_LINE(654);
  int64_t zi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(655);
  { auto __ben_iter = zones;
  for (const auto& z : __ben_iter) {
    auto zx = ((ix + UiMath__round_i64((z.x * static_cast<double>(iw)))) + (g / static_cast<int64_t>(2LL)));
    auto zy = ((iy + UiMath__round_i64((z.y * static_cast<double>(ih)))) + (g / static_cast<int64_t>(2LL)));
    auto zw = UiMath__max_i64((UiMath__round_i64((z.width * static_cast<double>(iw))) - g), static_cast<int64_t>(4LL));
    auto zh = UiMath__max_i64((UiMath__round_i64((z.height * static_cast<double>(ih))) - g), static_cast<int64_t>(4LL));
    int64_t fill_a = static_cast<int64_t>(52LL);
    int64_t bd_a = static_cast<int64_t>(140LL);
    if (is_active) {
      fill_a = static_cast<int64_t>(85LL);
      bd_a = static_cast<int64_t>(210LL);
    }
    if ((zi == hover_idx)) {
      fill_a = static_cast<int64_t>(145LL);
      bd_a = static_cast<int64_t>(255LL);
    }
    ui__ui_fill_rect(canvas, zx, zy, zw, zh, static_cast<int64_t>(3LL), ar, ag, ab, fill_a);
    ui__ui_stroke_rect(canvas, zx, zy, zw, zh, static_cast<int64_t>(3LL), ar, ag, ab, bd_a);
    if (((show_nums && (zw >= static_cast<int64_t>(14LL))) && (zh >= static_cast<int64_t>(14LL)))) {
      int64_t tsz = static_cast<int64_t>(11LL);
      if ((zh >= static_cast<int64_t>(50LL))) {
        tsz = static_cast<int64_t>(18LL);
      }
      ui__ui_draw_text(canvas, ((zx + (zw / static_cast<int64_t>(2LL))) - static_cast<int64_t>(4LL)), ((zy + (zh / static_cast<int64_t>(2LL))) - (tsz / static_cast<int64_t>(2LL))), ben::to_str((zi + static_cast<int64_t>(1LL))), tsz, true, static_cast<int64_t>(240LL), static_cast<int64_t>(244LL), static_cast<int64_t>(252LL), static_cast<int64_t>(240LL));
    }
    zi += static_cast<int64_t>(1LL);
  } }
}

UiRect FanzyUi__find_scroll_rect(const UiTree& tree) {
  BEN_TRACE_FN("FanzyUi__find_scroll_rect", "src/ui/main_window.ben", 677);
  BEN_TRACE_LINE(678);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((n.kind == ben::String("scroll"))) {
      return UiRect{n.rect.x, n.rect.y, n.rect.w, n.rect.h};
    }
  } }
  BEN_TRACE_LINE(681);
  return UiRect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(840LL), static_cast<int64_t>(640LL)};
}

void FanzyUi__render_custom_overlays(int64_t canvas, const UiTree& tree, const FanzyAppState& state) {
  BEN_TRACE_FN("FanzyUi__render_custom_overlays", "src/ui/main_window.ben", 683);
  BEN_TRACE_LINE(684);
  auto sv = FanzyUi__find_scroll_rect(tree);
  BEN_TRACE_LINE(685);
  auto ar = state.accent_r;
  BEN_TRACE_LINE(686);
  auto ag = state.accent_g;
  BEN_TRACE_LINE(687);
  auto ab = state.accent_b;
  BEN_TRACE_LINE(688);
  auto menu_active = state.display_active_layout;
  BEN_TRACE_LINE(690);
  ui__ui_clip_set(canvas, sv.x, sv.y, sv.width, sv.height);
  BEN_TRACE_LINE(691);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    auto nr = UiRect{n.rect.x, n.rect.y, n.rect.w, n.rect.h};
    if ((((nr.y + nr.height) < sv.y) || (nr.y > (sv.y + sv.height)))) {
      continue;
    }
    if (ben::str_starts_with(n.action, ben::String("diagram:"))) {
      auto li = string__parse_i64(ben::ben_slice(n.action, static_cast<int64_t>(8LL), static_cast<int64_t>(n.action.size())), (-static_cast<int64_t>(1LL)));
      if (((li >= static_cast<int64_t>(0LL)) && (li < __ben_field_or_len(state.layouts)))) {
        auto lay = state.layouts[li];
        FanzyUi__draw_zone_diagram(canvas, nr, lay.zones, ar, ag, ab, (li == menu_active), state.show_zone_numbers, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)));
      }
    } else {
      if ((n.action == ben::String("editor:canvas"))) {
        ui__ui_fill_rect(canvas, nr.x, nr.y, nr.width, nr.height, static_cast<int64_t>(8LL), static_cast<int64_t>(24LL), static_cast<int64_t>(26LL), static_cast<int64_t>(31LL), static_cast<int64_t>(255LL));
        int64_t gx = static_cast<int64_t>(1LL);
        while ((gx < static_cast<int64_t>(12LL))) {
          auto lx = (nr.x + ((nr.width * gx) / static_cast<int64_t>(12LL)));
          ui__ui_draw_line(canvas, lx, nr.y, lx, (nr.y + nr.height), static_cast<int64_t>(45LL), static_cast<int64_t>(48LL), static_cast<int64_t>(56LL), static_cast<int64_t>(110LL));
          gx += static_cast<int64_t>(1LL);
        }
        int64_t gy = static_cast<int64_t>(1LL);
        while ((gy < static_cast<int64_t>(8LL))) {
          auto ly = (nr.y + ((nr.height * gy) / static_cast<int64_t>(8LL)));
          ui__ui_draw_line(canvas, nr.x, ly, (nr.x + nr.width), ly, static_cast<int64_t>(45LL), static_cast<int64_t>(48LL), static_cast<int64_t>(56LL), static_cast<int64_t>(110LL));
          gy += static_cast<int64_t>(1LL);
        }
        int64_t zi = static_cast<int64_t>(0LL);
        { auto __ben_iter = state.editor.zones;
        for (const auto& z : __ben_iter) {
          auto zx = (nr.x + UiMath__round_i64((z.x * static_cast<double>(nr.width))));
          auto zy = (nr.y + UiMath__round_i64((z.y * static_cast<double>(nr.height))));
          auto zw = UiMath__max_i64(UiMath__round_i64((z.width * static_cast<double>(nr.width))), static_cast<int64_t>(8LL));
          auto zh = UiMath__max_i64(UiMath__round_i64((z.height * static_cast<double>(nr.height))), static_cast<int64_t>(8LL));
          auto is_sel = (zi == state.editor.selected_idx);
          auto fa = static_cast<int64_t>(55LL);
          if (is_sel) {
            fa = static_cast<int64_t>(105LL);
          }
          ui__ui_fill_rect(canvas, (zx + static_cast<int64_t>(2LL)), (zy + static_cast<int64_t>(2LL)), (zw - static_cast<int64_t>(4LL)), (zh - static_cast<int64_t>(4LL)), static_cast<int64_t>(6LL), ar, ag, ab, fa);
          ui__ui_stroke_rect(canvas, (zx + static_cast<int64_t>(2LL)), (zy + static_cast<int64_t>(2LL)), (zw - static_cast<int64_t>(4LL)), (zh - static_cast<int64_t>(4LL)), static_cast<int64_t>(6LL), ar, ag, ab, static_cast<int64_t>(230LL));
          ui__ui_draw_text(canvas, ((zx + (zw / static_cast<int64_t>(2LL))) - static_cast<int64_t>(6LL)), ((zy + (zh / static_cast<int64_t>(2LL))) - static_cast<int64_t>(11LL)), ben::to_str((zi + static_cast<int64_t>(1LL))), static_cast<int64_t>(22LL), true, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(245LL));
          ui__ui_fill_rect(canvas, ((zx + zw) - static_cast<int64_t>(18LL)), ((zy + zh) - static_cast<int64_t>(18LL)), static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), ar, ag, ab, static_cast<int64_t>(255LL));
          ui__ui_stroke_rect(canvas, ((zx + zw) - static_cast<int64_t>(18LL)), ((zy + zh) - static_cast<int64_t>(18LL)), static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(240LL), static_cast<int64_t>(244LL), static_cast<int64_t>(250LL), static_cast<int64_t>(230LL));
          zi += static_cast<int64_t>(1LL);
        } }
      } else {
        if ((n.action == ben::String("overlay:selector"))) {
          ui__ui_fill_rect(canvas, nr.x, nr.y, nr.width, nr.height, static_cast<int64_t>(6LL), static_cast<int64_t>(28LL), static_cast<int64_t>(30LL), static_cast<int64_t>(35LL), static_cast<int64_t>(245LL));
          auto cnt = UiMath__min_i64(__ben_field_or_len(state.layouts), static_cast<int64_t>(7LL));
          if ((cnt > static_cast<int64_t>(0LL))) {
            auto slot_w = ((nr.width - static_cast<int64_t>(16LL)) / cnt);
            int64_t si = static_cast<int64_t>(0LL);
            while ((si < cnt)) {
              auto lay = state.layouts[si];
              auto sr = UiRect{(((nr.x + static_cast<int64_t>(8LL)) + (si * slot_w)) + static_cast<int64_t>(3LL)), (nr.y + static_cast<int64_t>(6LL)), (slot_w - static_cast<int64_t>(6LL)), (nr.height - static_cast<int64_t>(12LL))};
              FanzyUi__draw_zone_diagram(canvas, sr, lay.zones, ar, ag, ab, (si == state.active_layout), false, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)));
              si += static_cast<int64_t>(1LL);
            }
          }
        } else {
          if ((n.action == ben::String("overlay:canvas"))) {
            if (((state.active_layout >= static_cast<int64_t>(0LL)) && (state.active_layout < __ben_field_or_len(state.layouts)))) {
              auto lay = state.layouts[state.active_layout];
              FanzyUi__draw_zone_diagram(canvas, nr, lay.zones, ar, ag, ab, true, state.show_zone_numbers, state.gap, state.outer_padding, state.hovered_zone_idx);
              if (((state.hovered_zone_idx >= static_cast<int64_t>(0LL)) && (state.hovered_zone_idx < __ben_field_or_len(lay.zones)))) {
                auto hz = lay.zones[state.hovered_zone_idx];
                auto bx = ((nr.x + UiMath__round_i64((hz.x * static_cast<double>(nr.width)))) + static_cast<int64_t>(12LL));
                auto by = ((nr.y + UiMath__round_i64((hz.y * static_cast<double>(nr.height)))) + static_cast<int64_t>(12LL));
                ui__ui_fill_rect(canvas, bx, by, static_cast<int64_t>(130LL), static_cast<int64_t>(24LL), static_cast<int64_t>(4LL), ar, ag, ab, static_cast<int64_t>(230LL));
                ui__ui_draw_text(canvas, (bx + static_cast<int64_t>(8LL)), (by + static_cast<int64_t>(5LL)), (ben::String("DropPreview #") + ben::to_str((state.hovered_zone_idx + static_cast<int64_t>(1LL)))), static_cast<int64_t>(12LL), true, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
              }
            }
          } else {
            if ((n.action == ben::String("ws:scene"))) {
              ui__ui_fill_rect(canvas, nr.x, nr.y, nr.width, nr.height, static_cast<int64_t>(8LL), static_cast<int64_t>(20LL), static_cast<int64_t>(22LL), static_cast<int64_t>(27LL), static_cast<int64_t>(255LL));
              auto p1 = UiRect{(nr.x + static_cast<int64_t>(14LL)), (nr.y + static_cast<int64_t>(14LL)), ((nr.width / static_cast<int64_t>(2LL)) - static_cast<int64_t>(20LL)), (nr.height - static_cast<int64_t>(28LL))};
              auto p2 = UiRect{((nr.x + (nr.width / static_cast<int64_t>(2LL))) + static_cast<int64_t>(6LL)), (nr.y + static_cast<int64_t>(14LL)), ((nr.width / static_cast<int64_t>(2LL)) - static_cast<int64_t>(20LL)), (nr.height - static_cast<int64_t>(28LL))};
              ui__ui_fill_rect(canvas, p1.x, p1.y, p1.width, p1.height, static_cast<int64_t>(6LL), static_cast<int64_t>(33LL), static_cast<int64_t>(36LL), static_cast<int64_t>(42LL), static_cast<int64_t>(255LL));
              ui__ui_stroke_rect(canvas, p1.x, p1.y, p1.width, p1.height, static_cast<int64_t>(6LL), ar, ag, ab, static_cast<int64_t>(220LL));
              ui__ui_fill_rect(canvas, p1.x, p1.y, p1.width, static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(44LL), static_cast<int64_t>(48LL), static_cast<int64_t>(56LL), static_cast<int64_t>(255LL));
              ui__ui_draw_text(canvas, (p1.x + static_cast<int64_t>(10LL)), (p1.y + static_cast<int64_t>(6LL)), (ben::String("WorkspaceChrome · Tab 1: Editor (View ") + ben::to_str(state.ws_active_view) + ben::String(")")), static_cast<int64_t>(11LL), true, static_cast<int64_t>(235LL), static_cast<int64_t>(238LL), static_cast<int64_t>(245LL), static_cast<int64_t>(255LL));
              ui__ui_fill_rect(canvas, p2.x, p2.y, p2.width, p2.height, static_cast<int64_t>(6LL), static_cast<int64_t>(33LL), static_cast<int64_t>(36LL), static_cast<int64_t>(42LL), static_cast<int64_t>(255LL));
              ui__ui_stroke_rect(canvas, p2.x, p2.y, p2.width, p2.height, static_cast<int64_t>(6LL), static_cast<int64_t>(76LL), static_cast<int64_t>(80LL), static_cast<int64_t>(90LL), static_cast<int64_t>(220LL));
              ui__ui_fill_rect(canvas, p2.x, p2.y, p2.width, static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(44LL), static_cast<int64_t>(48LL), static_cast<int64_t>(56LL), static_cast<int64_t>(255LL));
              ui__ui_draw_text(canvas, (p2.x + static_cast<int64_t>(10LL)), (p2.y + static_cast<int64_t>(6LL)), ben::String("WorkspaceChrome · Tab 2: Terminal"), static_cast<int64_t>(11LL), true, static_cast<int64_t>(200LL), static_cast<int64_t>(205LL), static_cast<int64_t>(215LL), static_cast<int64_t>(255LL));
              if (state.ws_floating_win) {
                auto fx = (nr.x + (nr.width / static_cast<int64_t>(3LL)));
                auto fy = (nr.y + (nr.height / static_cast<int64_t>(4LL)));
                auto fw = (nr.width / static_cast<int64_t>(3LL));
                auto fh = (nr.height / static_cast<int64_t>(2LL));
                ui__ui_fill_rect(canvas, fx, fy, fw, fh, static_cast<int64_t>(8LL), static_cast<int64_t>(46LL), static_cast<int64_t>(50LL), static_cast<int64_t>(60LL), static_cast<int64_t>(245LL));
                ui__ui_stroke_rect(canvas, fx, fy, fw, fh, static_cast<int64_t>(8LL), ar, ag, ab, static_cast<int64_t>(255LL));
                ui__ui_draw_text(canvas, (fx + static_cast<int64_t>(12LL)), (fy + static_cast<int64_t>(10LL)), ben::String("Floating Window"), static_cast<int64_t>(12LL), true, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(770);
  ui__ui_clip_clear(canvas);
}

ben::Option<UiRect> FanzyUi__find_node_rect(const UiTree& tree, const ben::String& act) {
  BEN_TRACE_FN("FanzyUi__find_node_rect", "src/ui/main_window.ben", 772);
  BEN_TRACE_LINE(773);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((n.action == act)) {
      return ben::some(UiRect{n.rect.x, n.rect.y, n.rect.w, n.rect.h});
    }
  } }
  BEN_TRACE_LINE(776);
  return ben::None;
}

void FanzyUi__handle_action(FanzyAppState& state, const UiTree& tree, int64_t mx, int64_t my, const ben::String& act) {
  BEN_TRACE_FN("FanzyUi__handle_action", "src/ui/main_window.ben", 778);
  BEN_TRACE_LINE(779);
  state.pending_cmd = ben::String("");
  BEN_TRACE_LINE(780);
  if (act.empty()) {
    return;
  }
  BEN_TRACE_LINE(782);
  if ((act == ben::String("window:close"))) {
    state.should_quit = true;
    return;
  }
  BEN_TRACE_LINE(785);
  if ((act == ben::String("window:minimize"))) {
    ui__window_minimize();
    return;
  }
  BEN_TRACE_LINE(788);
  if ((act == ben::String("window:maximize"))) {
    ui__window_toggle_maximize();
    return;
  }
  BEN_TRACE_LINE(791);
  if (ben::str_starts_with(act, ben::String("tab:"))) {
    state.active_tab = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    state.scroll_y = static_cast<int64_t>(0LL);
    return;
  }
  BEN_TRACE_LINE(795);
  if (ben::str_starts_with(act, ben::String("display:"))) {
    state.target_display = ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size()));
    state.status_msg = (ben::String("Target display: ") + ben::to_str(state.target_display));
    state.pending_cmd = act;
    return;
  }
  BEN_TRACE_LINE(800);
  if (ben::str_starts_with(act, ben::String("set-layout:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(state.layouts)))) {
      state.active_layout = idx;
      state.display_active_layout = idx;
      state.pending_cmd = (ben::String("set-layout:") + ben::to_str(idx));
      state.status_msg = (ben::String("Activated layout: ") + ben::to_str(state.layouts[idx].name));
    }
    return;
  }
  BEN_TRACE_LINE(808);
  if (ben::str_starts_with(act, ben::String("diagram:"))) {
    auto li = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    if (((li >= static_cast<int64_t>(0LL)) && (li < __ben_field_or_len(state.layouts)))) {
      auto r_opt = FanzyUi__find_node_rect(tree, act);
      if (r_opt.is_some()) {
        auto r = ben::or_else(r_opt, UiRect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL)});
        auto lay = state.layouts[li];
        auto zi = UiMath__hit_zone(lay.zones, r, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), mx, my);
        if ((zi >= static_cast<int64_t>(0LL))) {
          state.pending_cmd = (ben::String("snap-zone:") + ben::to_str(li) + ben::String(":") + ben::to_str(zi));
          return;
        }
      }
      state.active_layout = li;
      state.display_active_layout = li;
      state.pending_cmd = (ben::String("set-layout:") + ben::to_str(li));
      state.status_msg = (ben::String("Activated layout: ") + ben::to_str(state.layouts[li].name));
    }
    return;
  }
  BEN_TRACE_LINE(824);
  if ((act == ben::String("menu:new_layout"))) {
    state.editor = LayoutEditorState__new_default();
    state.active_tab = static_cast<int64_t>(1LL);
    state.scroll_y = static_cast<int64_t>(0LL);
    return;
  }
  BEN_TRACE_LINE(829);
  if (ben::str_starts_with(act, ben::String("edit-layout:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(state.layouts)))) {
      state.editor = LayoutEditorState__open_layout(state.layouts[idx]);
      state.active_tab = static_cast<int64_t>(1LL);
      state.scroll_y = static_cast<int64_t>(0LL);
    }
    return;
  }
  BEN_TRACE_LINE(836);
  if (ben::str_starts_with(act, ben::String("delete-layout:"))) {
    state.pending_cmd = act;
    return;
  }
  BEN_TRACE_LINE(839);
  if (ben::str_starts_with(act, ben::String("snapmode:"))) {
    state.snap_mode = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
    state.pending_cmd = act;
    return;
  }
  BEN_TRACE_LINE(843);
  if (((((act == ben::String("action:prev_zone")) || (act == ben::String("action:next_zone"))) || (act == ben::String("action:sync_kwin"))) || (act == ben::String("action:reload_kwin")))) {
    state.pending_cmd = act;
    return;
  }
  BEN_TRACE_LINE(848);
  if ((act == ben::String("editor:name"))) {
    state.editor.name_focused = true;
    state.shortcut_focused = false;
    return;
  }
  BEN_TRACE_LINE(852);
  if ((act == ben::String("editor:add"))) {
    LayoutEditorState__add_zone(state.editor);
    return;
  }
  BEN_TRACE_LINE(855);
  if ((act == ben::String("editor:split_h"))) {
    LayoutEditorState__split_zone(state.editor, false);
    return;
  }
  BEN_TRACE_LINE(858);
  if ((act == ben::String("editor:split_v"))) {
    LayoutEditorState__split_zone(state.editor, true);
    return;
  }
  BEN_TRACE_LINE(861);
  if ((act == ben::String("editor:del"))) {
    LayoutEditorState__delete_selected(state.editor);
    return;
  }
  BEN_TRACE_LINE(864);
  if ((act == ben::String("editor:grid"))) {
    state.editor.snap_to_grid = (!state.editor.snap_to_grid);
    return;
  }
  BEN_TRACE_LINE(867);
  if ((act == ben::String("editor:save_layout"))) {
    state.pending_cmd = ben::String("editor:save_layout");
    state.active_tab = static_cast<int64_t>(0LL);
    return;
  }
  BEN_TRACE_LINE(871);
  if ((act == ben::String("editor:nudge_left"))) {
    LayoutEditorState__nudge_selected(state.editor, (-0.05), 0.0, 0.0, 0.0);
    return;
  }
  BEN_TRACE_LINE(874);
  if ((act == ben::String("editor:nudge_right"))) {
    LayoutEditorState__nudge_selected(state.editor, 0.05, 0.0, 0.0, 0.0);
    return;
  }
  BEN_TRACE_LINE(877);
  if ((act == ben::String("editor:nudge_up"))) {
    LayoutEditorState__nudge_selected(state.editor, 0.0, (-0.05), 0.0, 0.0);
    return;
  }
  BEN_TRACE_LINE(880);
  if ((act == ben::String("editor:nudge_down"))) {
    LayoutEditorState__nudge_selected(state.editor, 0.0, 0.05, 0.0, 0.0);
    return;
  }
  BEN_TRACE_LINE(883);
  if ((act == ben::String("editor:shrink_w"))) {
    LayoutEditorState__nudge_selected(state.editor, 0.0, 0.0, (-0.05), 0.0);
    return;
  }
  BEN_TRACE_LINE(886);
  if ((act == ben::String("editor:grow_w"))) {
    LayoutEditorState__nudge_selected(state.editor, 0.0, 0.0, 0.05, 0.0);
    return;
  }
  BEN_TRACE_LINE(889);
  if ((act == ben::String("editor:shrink_h"))) {
    LayoutEditorState__nudge_selected(state.editor, 0.0, 0.0, 0.0, (-0.05));
    return;
  }
  BEN_TRACE_LINE(892);
  if ((act == ben::String("editor:grow_h"))) {
    LayoutEditorState__nudge_selected(state.editor, 0.0, 0.0, 0.0, 0.05);
    return;
  }
  BEN_TRACE_LINE(895);
  if ((act == ben::String("editor:canvas"))) {
    auto r_opt = FanzyUi__find_node_rect(tree, ben::String("editor:canvas"));
    if (r_opt.is_some()) {
      auto r = ben::or_else(r_opt, UiRect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL)});
      auto zi = (__ben_field_or_len(state.editor.zones) - static_cast<int64_t>(1LL));
      while ((zi >= static_cast<int64_t>(0LL))) {
        auto z = state.editor.zones[zi];
        auto zx = (r.x + UiMath__round_i64((z.x * static_cast<double>(r.width))));
        auto zy = (r.y + UiMath__round_i64((z.y * static_cast<double>(r.height))));
        auto zw = UiMath__round_i64((z.width * static_cast<double>(r.width)));
        auto zh = UiMath__round_i64((z.height * static_cast<double>(r.height)));
        if (((((mx >= zx) && (mx <= (zx + zw))) && (my >= zy)) && (my <= (zy + zh)))) {
          state.editor.selected_idx = zi;
          return;
        }
        zi -= static_cast<int64_t>(1LL);
      }
    }
    return;
  }
  BEN_TRACE_LINE(913);
  if ((act == ben::String("cfg:trig_dec"))) {
    state.snap_trigger_distance = UiMath__max_i64(static_cast<int64_t>(10LL), (state.snap_trigger_distance - static_cast<int64_t>(10LL)));
    return;
  }
  BEN_TRACE_LINE(916);
  if ((act == ben::String("cfg:trig_inc"))) {
    state.snap_trigger_distance = UiMath__min_i64(static_cast<int64_t>(600LL), (state.snap_trigger_distance + static_cast<int64_t>(10LL)));
    return;
  }
  BEN_TRACE_LINE(919);
  if ((act == ben::String("cfg:gap_dec"))) {
    state.gap = UiMath__max_i64(static_cast<int64_t>(0LL), (state.gap - static_cast<int64_t>(2LL)));
    return;
  }
  BEN_TRACE_LINE(922);
  if ((act == ben::String("cfg:gap_inc"))) {
    state.gap = UiMath__min_i64(static_cast<int64_t>(200LL), (state.gap + static_cast<int64_t>(2LL)));
    return;
  }
  BEN_TRACE_LINE(925);
  if ((act == ben::String("cfg:pad_dec"))) {
    state.outer_padding = UiMath__max_i64(static_cast<int64_t>(0LL), (state.outer_padding - static_cast<int64_t>(4LL)));
    return;
  }
  BEN_TRACE_LINE(928);
  if ((act == ben::String("cfg:pad_inc"))) {
    state.outer_padding = UiMath__min_i64(static_cast<int64_t>(200LL), (state.outer_padding + static_cast<int64_t>(4LL)));
    return;
  }
  BEN_TRACE_LINE(931);
  if ((act == ben::String("cfg:op_dec"))) {
    state.overlay_opacity = UiMath__clamp_f64((state.overlay_opacity - 0.05), 0.05, 0.95);
    return;
  }
  BEN_TRACE_LINE(934);
  if ((act == ben::String("cfg:op_inc"))) {
    state.overlay_opacity = UiMath__clamp_f64((state.overlay_opacity + 0.05), 0.05, 0.95);
    return;
  }
  BEN_TRACE_LINE(937);
  if ((act == ben::String("color:blue"))) {
    state.accent_r = static_cast<int64_t>(46LL);
    state.accent_g = static_cast<int64_t>(122LL);
    state.accent_b = static_cast<int64_t>(245LL);
    return;
  }
  BEN_TRACE_LINE(942);
  if ((act == ben::String("color:teal"))) {
    state.accent_r = static_cast<int64_t>(31LL);
    state.accent_g = static_cast<int64_t>(184LL);
    state.accent_b = static_cast<int64_t>(173LL);
    return;
  }
  BEN_TRACE_LINE(947);
  if ((act == ben::String("color:purple"))) {
    state.accent_r = static_cast<int64_t>(148LL);
    state.accent_g = static_cast<int64_t>(89LL);
    state.accent_b = static_cast<int64_t>(242LL);
    return;
  }
  BEN_TRACE_LINE(952);
  if ((act == ben::String("color:amber"))) {
    state.accent_r = static_cast<int64_t>(235LL);
    state.accent_g = static_cast<int64_t>(158LL);
    state.accent_b = static_cast<int64_t>(38LL);
    return;
  }
  BEN_TRACE_LINE(957);
  if ((act == ben::String("color:rose"))) {
    state.accent_r = static_cast<int64_t>(230LL);
    state.accent_g = static_cast<int64_t>(71LL);
    state.accent_b = static_cast<int64_t>(117LL);
    return;
  }
  BEN_TRACE_LINE(962);
  if ((act == ben::String("color:green"))) {
    state.accent_r = static_cast<int64_t>(56LL);
    state.accent_g = static_cast<int64_t>(199LL);
    state.accent_b = static_cast<int64_t>(112LL);
    return;
  }
  BEN_TRACE_LINE(967);
  if ((act == ben::String("toggle:nums"))) {
    state.show_zone_numbers = (!state.show_zone_numbers);
    return;
  }
  BEN_TRACE_LINE(970);
  if ((act == ben::String("toggle:overlay"))) {
    state.enable_zone_overlay = (!state.enable_zone_overlay);
    return;
  }
  BEN_TRACE_LINE(973);
  if ((act == ben::String("toggle:selector"))) {
    state.enable_zone_selector = (!state.enable_zone_selector);
    return;
  }
  BEN_TRACE_LINE(976);
  if ((act == ben::String("toggle:perscreen"))) {
    state.track_layout_per_screen = (!state.track_layout_per_screen);
    return;
  }
  BEN_TRACE_LINE(979);
  if ((act == ben::String("toggle:perdesk"))) {
    state.track_layout_per_desktop = (!state.track_layout_per_desktop);
    return;
  }
  BEN_TRACE_LINE(982);
  if ((act == ben::String("toggle:shortcuts"))) {
    state.keyboard_shortcuts_enabled = (!state.keyboard_shortcuts_enabled);
    return;
  }
  BEN_TRACE_LINE(985);
  if ((act == ben::String("toggle:macsimize"))) {
    state.macsimize_maximized = (!state.macsimize_maximized);
    return;
  }
  BEN_TRACE_LINE(988);
  if ((act == ben::String("toggle:bottomup"))) {
    state.layout_menu_bottom_up = (!state.layout_menu_bottom_up);
    state.pending_cmd = ben::String("cfg:reorder");
    return;
  }
  BEN_TRACE_LINE(992);
  if (((act == ben::String("cfg:save")) || (act == ben::String("cfg:reset")))) {
    state.pending_cmd = act;
    return;
  }
  BEN_TRACE_LINE(997);
  if ((act == ben::String("shortcut:input"))) {
    state.shortcut_focused = true;
    state.editor.name_focused = false;
    return;
  }
  BEN_TRACE_LINE(1001);
  if (ben::str_starts_with(act, ben::String("shortcut:pick:"))) {
    auto sid = ben::ben_slice(act, static_cast<int64_t>(14LL), static_cast<int64_t>(act.size()));
    state.selected_shortcut_id = sid;
    { auto __ben_iter = state.shortcuts;
    for (const auto& d : __ben_iter) {
      if ((d.id == sid)) {
        state.shortcut_draft = d.sequence;
        break;
      }
    } }
    state.status_msg = (ben::String("Selected shortcut: ") + ben::to_str(sid));
    return;
  }
  BEN_TRACE_LINE(1010);
  if (((act == ben::String("shortcut:apply")) || (act == ben::String("shortcut:unbind")))) {
    state.pending_cmd = act;
    return;
  }
  BEN_TRACE_LINE(1015);
  if ((act == ben::String("overlay:selector"))) {
    auto r_opt = FanzyUi__find_node_rect(tree, ben::String("overlay:selector"));
    if (r_opt.is_some()) {
      auto r = ben::or_else(r_opt, UiRect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL)});
      auto cnt = UiMath__min_i64(__ben_field_or_len(state.layouts), static_cast<int64_t>(7LL));
      if ((cnt > static_cast<int64_t>(0LL))) {
        auto slot_w = ((r.width - static_cast<int64_t>(16LL)) / cnt);
        auto idx = (((mx - r.x) - static_cast<int64_t>(8LL)) / UiMath__max_i64(slot_w, static_cast<int64_t>(1LL)));
        if (((idx >= static_cast<int64_t>(0LL)) && (idx < cnt))) {
          state.active_layout = idx;
          state.display_active_layout = idx;
          state.pending_cmd = (ben::String("set-layout:") + ben::to_str(idx));
          state.status_msg = (ben::String("zone_selector switched to ") + ben::to_str(state.layouts[idx].name));
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(1029);
  if ((act == ben::String("overlay:canvas"))) {
    auto r_opt = FanzyUi__find_node_rect(tree, ben::String("overlay:canvas"));
    if (r_opt.is_some()) {
      auto r = ben::or_else(r_opt, UiRect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL)});
      if (((state.active_layout >= static_cast<int64_t>(0LL)) && (state.active_layout < __ben_field_or_len(state.layouts)))) {
        auto lay = state.layouts[state.active_layout];
        auto zi = UiMath__hit_zone(lay.zones, r, state.gap, state.outer_padding, mx, my);
        if ((zi >= static_cast<int64_t>(0LL))) {
          state.hovered_zone_idx = zi;
          state.pending_cmd = (ben::String("snap-zone:") + ben::to_str(state.active_layout) + ben::String(":") + ben::to_str(zi));
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(1042);
  if (((((act == ben::String("ws:toggle_enabled")) || (act == ben::String("ws:setup_finish"))) || (act == ben::String("ws:diagnostics"))) || (act == ben::String("ws:check_updates")))) {
    state.pending_cmd = act;
    return;
  }
  BEN_TRACE_LINE(1045);
  if ((act == ben::String("ws:open_setup"))) {
    state.ws_setup_open = true;
    return;
  }
  BEN_TRACE_LINE(1048);
  if ((act == ben::String("ws:close_setup"))) {
    state.ws_setup_open = false;
    return;
  }
  BEN_TRACE_LINE(1051);
  if ((act == ben::String("ws:close_support"))) {
    state.ws_support_open = false;
    return;
  }
  BEN_TRACE_LINE(1054);
  if ((act == ben::String("ws:toggle_float"))) {
    state.ws_floating_win = (!state.ws_floating_win);
    return;
  }
  BEN_TRACE_LINE(1057);
  if ((act == ben::String("ws:desktop"))) {
    state.ws_show_desktop = (!state.ws_show_desktop);
    return;
  }
  BEN_TRACE_LINE(1060);
  if ((act == ben::String("ws:show_all"))) {
    state.ws_show_all = (!state.ws_show_all);
    return;
  }
  BEN_TRACE_LINE(1063);
  if (ben::str_starts_with(act, ben::String("ws:load_view:"))) {
    state.ws_active_view = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(1LL));
    state.status_msg = (ben::String("Workspace view ") + ben::to_str(state.ws_active_view));
    return;
  }
  BEN_TRACE_LINE(1067);
  if ((act == ben::String("ws:save_view"))) {
    state.status_msg = (ben::String("Saved workspace view ") + ben::to_str(state.ws_active_view));
    return;
  }
  BEN_TRACE_LINE(1070);
  state.status_msg = (ben::String("Executed ") + ben::to_str(act));
}

