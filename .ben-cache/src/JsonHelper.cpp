#include "ben_common.hpp"

bool JsonHelper__is_ws(int64_t b) {
  BEN_TRACE_FN("JsonHelper__is_ws", "src/core/config.ben", 57);
  BEN_TRACE_LINE(58);
  return ((((b == static_cast<int64_t>(32LL)) || (b == static_cast<int64_t>(9LL))) || (b == static_cast<int64_t>(10LL))) || (b == static_cast<int64_t>(13LL)));
}

double JsonHelper__clamp_f64(double v, double lo, double hi) {
  BEN_TRACE_FN("JsonHelper__clamp_f64", "src/core/config.ben", 60);
  BEN_TRACE_LINE(61);
  if ((v < lo)) {
    return lo;
  }
  BEN_TRACE_LINE(63);
  if ((v > hi)) {
    return hi;
  }
  BEN_TRACE_LINE(65);
  return v;
}

double JsonHelper__max_f64(double a, double b) {
  BEN_TRACE_FN("JsonHelper__max_f64", "src/core/config.ben", 67);
  BEN_TRACE_LINE(68);
  if ((a > b)) {
    return a;
  }
  BEN_TRACE_LINE(70);
  return b;
}

double JsonHelper__min_f64(double a, double b) {
  BEN_TRACE_FN("JsonHelper__min_f64", "src/core/config.ben", 72);
  BEN_TRACE_LINE(73);
  if ((a < b)) {
    return a;
  }
  BEN_TRACE_LINE(75);
  return b;
}

int64_t JsonHelper__max_i64(int64_t a, int64_t b) {
  BEN_TRACE_FN("JsonHelper__max_i64", "src/core/config.ben", 77);
  BEN_TRACE_LINE(78);
  if ((a > b)) {
    return a;
  }
  BEN_TRACE_LINE(80);
  return b;
}

int64_t JsonHelper__min_i64(int64_t a, int64_t b) {
  BEN_TRACE_FN("JsonHelper__min_i64", "src/core/config.ben", 82);
  BEN_TRACE_LINE(83);
  if ((a < b)) {
    return a;
  }
  BEN_TRACE_LINE(85);
  return b;
}

int64_t JsonHelper__clamp_i64(int64_t v, int64_t lo, int64_t hi) {
  BEN_TRACE_FN("JsonHelper__clamp_i64", "src/core/config.ben", 87);
  BEN_TRACE_LINE(88);
  if ((v < lo)) {
    return lo;
  }
  BEN_TRACE_LINE(90);
  if ((v > hi)) {
    return hi;
  }
  BEN_TRACE_LINE(92);
  return v;
}

int64_t JsonHelper__round_i64(double v) {
  BEN_TRACE_FN("JsonHelper__round_i64", "src/core/config.ben", 94);
  BEN_TRACE_LINE(95);
  int64_t r = ben::rs_round(v);
  BEN_TRACE_LINE(96);
  return r;
}

ben::String JsonHelper__fmt_f64(double v) {
  BEN_TRACE_FN("JsonHelper__fmt_f64", "src/core/config.ben", 98);
  BEN_TRACE_LINE(99);
  auto neg = false;
  BEN_TRACE_LINE(100);
  auto av = v;
  BEN_TRACE_LINE(101);
  if ((av < 0.0)) {
    neg = true;
    av = (0.0 - av);
  }
  BEN_TRACE_LINE(104);
  auto scaled = JsonHelper__round_i64((av * 10000.0));
  BEN_TRACE_LINE(105);
  auto whole = (scaled / static_cast<int64_t>(10000LL));
  BEN_TRACE_LINE(106);
  auto frac = (scaled % static_cast<int64_t>(10000LL));
  BEN_TRACE_LINE(107);
  auto pfx = ben::String("");
  BEN_TRACE_LINE(108);
  if ((neg && (scaled > static_cast<int64_t>(0LL)))) {
    pfx = ben::String("-");
  }
  BEN_TRACE_LINE(110);
  if ((frac == static_cast<int64_t>(0LL))) {
    return (ben::to_str(pfx) + ben::to_str(whole) + ben::String(".0"));
  }
  BEN_TRACE_LINE(112);
  auto fstr = ben::to_str(frac);
  BEN_TRACE_LINE(113);
  while ((__ben_field_or_len(fstr) < static_cast<int64_t>(4LL))) {
    fstr = (ben::String("0") + ben::to_str(fstr));
  }
  BEN_TRACE_LINE(115);
  while (((__ben_field_or_len(fstr) > static_cast<int64_t>(1LL)) && ben::str_ends_with(fstr, ben::String("0")))) {
    fstr = ben::ben_slice(fstr, static_cast<int64_t>(0LL), (__ben_field_or_len(fstr) - static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(117);
  return (ben::to_str(pfx) + ben::to_str(whole) + ben::String(".") + ben::to_str(fstr));
}

double JsonHelper__parse_f64(const ben::String& s, double fallback) {
  BEN_TRACE_FN("JsonHelper__parse_f64", "src/core/config.ben", 119);
  BEN_TRACE_LINE(120);
  auto t = s.trim();
  BEN_TRACE_LINE(121);
  auto n = __ben_field_or_len(t);
  BEN_TRACE_LINE(122);
  if ((n == static_cast<int64_t>(0LL))) {
    return fallback;
  }
  BEN_TRACE_LINE(124);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(125);
  auto neg = false;
  BEN_TRACE_LINE(126);
  if ((ben::str_byte_at(t, static_cast<int64_t>(0LL)) == static_cast<int64_t>(45LL))) {
    neg = true;
    i = static_cast<int64_t>(1LL);
  } else {
    if ((ben::str_byte_at(t, static_cast<int64_t>(0LL)) == static_cast<int64_t>(43LL))) {
      i = static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(131);
  if ((i >= n)) {
    return fallback;
  }
  BEN_TRACE_LINE(133);
  double whole = 0.0;
  BEN_TRACE_LINE(134);
  double frac = 0.0;
  BEN_TRACE_LINE(135);
  double div = 1.0;
  BEN_TRACE_LINE(136);
  auto in_frac = false;
  BEN_TRACE_LINE(137);
  int64_t digits = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(138);
  while ((i < n)) {
    auto b = ben::str_byte_at(t, i);
    if (((b == static_cast<int64_t>(46LL)) && (!in_frac))) {
      in_frac = true;
    } else {
      if (((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) {
        auto d = static_cast<double>((b - static_cast<int64_t>(48LL)));
        digits += static_cast<int64_t>(1LL);
        if (in_frac) {
          div = (div * 10.0);
          frac += (d / div);
        } else {
          whole = ((whole * 10.0) + d);
        }
      } else {
        return fallback;
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(153);
  if ((digits == static_cast<int64_t>(0LL))) {
    return fallback;
  }
  BEN_TRACE_LINE(155);
  auto res = (whole + frac);
  BEN_TRACE_LINE(156);
  if (neg) {
    res = (0.0 - res);
  }
  BEN_TRACE_LINE(158);
  return res;
}

ben::String JsonHelper__unquote(const ben::String& raw) {
  BEN_TRACE_FN("JsonHelper__unquote", "src/core/config.ben", 160);
  BEN_TRACE_LINE(161);
  auto t = raw.trim();
  BEN_TRACE_LINE(162);
  if ((((__ben_field_or_len(t) >= static_cast<int64_t>(2LL)) && (ben::str_byte_at(t, static_cast<int64_t>(0LL)) == static_cast<int64_t>(34LL))) && (ben::str_byte_at(t, (__ben_field_or_len(t) - static_cast<int64_t>(1LL))) == static_cast<int64_t>(34LL)))) {
    auto inner = ben::ben_slice(t, static_cast<int64_t>(1LL), (__ben_field_or_len(t) - static_cast<int64_t>(1LL)));
    auto out = ben::String("");
    int64_t i = static_cast<int64_t>(0LL);
    auto n = __ben_field_or_len(inner);
    while ((i < n)) {
      auto b = ben::str_byte_at(inner, i);
      if (((b == static_cast<int64_t>(92LL)) && ((i + static_cast<int64_t>(1LL)) < n))) {
        i += static_cast<int64_t>(1LL);
        auto c = ben::str_byte_at(inner, i);
        if ((c == static_cast<int64_t>(110LL))) {
          out += ben::String("\n");
        } else {
          if ((c == static_cast<int64_t>(114LL))) {
            out += ben::String("\r");
          } else {
            if ((c == static_cast<int64_t>(116LL))) {
              out += ben::String("\t");
            } else {
              out += ben::str_from_byte(c);
            }
          }
        }
      } else {
        out += ben::str_from_byte(b);
      }
      i += static_cast<int64_t>(1LL);
    }
    return out;
  }
  BEN_TRACE_LINE(184);
  return t;
}

int64_t JsonHelper__skip_string(const ben::String& s, int64_t start) {
  BEN_TRACE_FN("JsonHelper__skip_string", "src/core/config.ben", 186);
  BEN_TRACE_LINE(187);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(188);
  auto i = (start + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(189);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b == static_cast<int64_t>(92LL))) {
      i += static_cast<int64_t>(2LL);
    } else {
      if ((b == static_cast<int64_t>(34LL))) {
        return (i + static_cast<int64_t>(1LL));
      } else {
        i += static_cast<int64_t>(1LL);
      }
    }
  }
  BEN_TRACE_LINE(197);
  return n;
}

int64_t JsonHelper__skip_value(const ben::String& s, int64_t start) {
  BEN_TRACE_FN("JsonHelper__skip_value", "src/core/config.ben", 199);
  BEN_TRACE_LINE(200);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(201);
  auto i = start;
  BEN_TRACE_LINE(202);
  while (((i < n) && JsonHelper__is_ws(ben::str_byte_at(s, i)))) {
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(204);
  if ((i >= n)) {
    return n;
  }
  BEN_TRACE_LINE(206);
  auto b0 = ben::str_byte_at(s, i);
  BEN_TRACE_LINE(207);
  if ((b0 == static_cast<int64_t>(34LL))) {
    return JsonHelper__skip_string(s, i);
  }
  BEN_TRACE_LINE(209);
  if (((b0 == static_cast<int64_t>(123LL)) || (b0 == static_cast<int64_t>(91LL)))) {
    int64_t depth = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto b = ben::str_byte_at(s, i);
      if ((b == static_cast<int64_t>(34LL))) {
        i = JsonHelper__skip_string(s, i);
        continue;
      } else {
        if (((b == static_cast<int64_t>(123LL)) || (b == static_cast<int64_t>(91LL)))) {
          depth += static_cast<int64_t>(1LL);
        } else {
          if (((b == static_cast<int64_t>(125LL)) || (b == static_cast<int64_t>(93LL)))) {
            depth -= static_cast<int64_t>(1LL);
            if ((depth == static_cast<int64_t>(0LL))) {
              return (i + static_cast<int64_t>(1LL));
            }
          }
        }
      }
      i += static_cast<int64_t>(1LL);
    }
    return n;
  }
  BEN_TRACE_LINE(224);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if (((((b == static_cast<int64_t>(44LL)) || (b == static_cast<int64_t>(125LL))) || (b == static_cast<int64_t>(93LL))) || JsonHelper__is_ws(b))) {
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(229);
  return i;
}

ben::Option<ben::String> JsonHelper__extract_field(const ben::String& raw, const ben::String& key) {
  BEN_TRACE_FN("JsonHelper__extract_field", "src/core/config.ben", 231);
  BEN_TRACE_LINE(232);
  auto s = raw.trim();
  BEN_TRACE_LINE(233);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(234);
  if (((n < static_cast<int64_t>(2LL)) || (ben::str_byte_at(s, static_cast<int64_t>(0LL)) != static_cast<int64_t>(123LL)))) {
    return ben::None;
  }
  BEN_TRACE_LINE(236);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(237);
  while ((i < n)) {
    while (((i < n) && (JsonHelper__is_ws(ben::str_byte_at(s, i)) || (ben::str_byte_at(s, i) == static_cast<int64_t>(44LL))))) {
      i += static_cast<int64_t>(1LL);
    }
    if (((i >= n) || (ben::str_byte_at(s, i) == static_cast<int64_t>(125LL)))) {
      break;
    }
    if ((ben::str_byte_at(s, i) != static_cast<int64_t>(34LL))) {
      break;
    }
    auto kend = JsonHelper__skip_string(s, i);
    auto k = JsonHelper__unquote(ben::ben_slice(s, i, kend));
    auto j = kend;
    while (((j < n) && JsonHelper__is_ws(ben::str_byte_at(s, j)))) {
      j += static_cast<int64_t>(1LL);
    }
    if (((j >= n) || (ben::str_byte_at(s, j) != static_cast<int64_t>(58LL)))) {
      break;
    }
    j += static_cast<int64_t>(1LL);
    while (((j < n) && JsonHelper__is_ws(ben::str_byte_at(s, j)))) {
      j += static_cast<int64_t>(1LL);
    }
    auto vend = JsonHelper__skip_value(s, j);
    if ((k == key)) {
      return ben::some(ben::ben_slice(s, j, vend).trim());
    }
    i = vend;
  }
  BEN_TRACE_LINE(258);
  return ben::None;
}

ben::Array<ben::String> JsonHelper__split_array(const ben::String& raw) {
  BEN_TRACE_FN("JsonHelper__split_array", "src/core/config.ben", 260);
  BEN_TRACE_LINE(261);
  auto s = raw.trim();
  BEN_TRACE_LINE(262);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(263);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(264);
  if (((n < static_cast<int64_t>(2LL)) || (ben::str_byte_at(s, static_cast<int64_t>(0LL)) != static_cast<int64_t>(91LL)))) {
    return out;
  }
  BEN_TRACE_LINE(266);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(267);
  while ((i < n)) {
    while (((i < n) && (JsonHelper__is_ws(ben::str_byte_at(s, i)) || (ben::str_byte_at(s, i) == static_cast<int64_t>(44LL))))) {
      i += static_cast<int64_t>(1LL);
    }
    if (((i >= n) || (ben::str_byte_at(s, i) == static_cast<int64_t>(93LL)))) {
      break;
    }
    auto vend = JsonHelper__skip_value(s, i);
    out.push_back(ben::ben_slice(s, i, vend).trim());
    i = vend;
  }
  BEN_TRACE_LINE(275);
  return out;
}

ben::Array<KeyValue> JsonHelper__object_entries(const ben::String& raw) {
  BEN_TRACE_FN("JsonHelper__object_entries", "src/core/config.ben", 277);
  BEN_TRACE_LINE(278);
  auto s = raw.trim();
  BEN_TRACE_LINE(279);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(280);
  ben::Array<KeyValue> out;
  BEN_TRACE_LINE(281);
  if (((n < static_cast<int64_t>(2LL)) || (ben::str_byte_at(s, static_cast<int64_t>(0LL)) != static_cast<int64_t>(123LL)))) {
    return out;
  }
  BEN_TRACE_LINE(283);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(284);
  while ((i < n)) {
    while (((i < n) && (JsonHelper__is_ws(ben::str_byte_at(s, i)) || (ben::str_byte_at(s, i) == static_cast<int64_t>(44LL))))) {
      i += static_cast<int64_t>(1LL);
    }
    if (((i >= n) || (ben::str_byte_at(s, i) == static_cast<int64_t>(125LL)))) {
      break;
    }
    if ((ben::str_byte_at(s, i) != static_cast<int64_t>(34LL))) {
      break;
    }
    auto kend = JsonHelper__skip_string(s, i);
    auto k = JsonHelper__unquote(ben::ben_slice(s, i, kend));
    auto j = kend;
    while (((j < n) && JsonHelper__is_ws(ben::str_byte_at(s, j)))) {
      j += static_cast<int64_t>(1LL);
    }
    if (((j >= n) || (ben::str_byte_at(s, j) != static_cast<int64_t>(58LL)))) {
      break;
    }
    j += static_cast<int64_t>(1LL);
    while (((j < n) && JsonHelper__is_ws(ben::str_byte_at(s, j)))) {
      j += static_cast<int64_t>(1LL);
    }
    auto vend = JsonHelper__skip_value(s, j);
    auto v = JsonHelper__unquote(ben::ben_slice(s, j, vend));
    out.push_back(KeyValue{k, v});
    i = vend;
  }
  BEN_TRACE_LINE(305);
  return out;
}

ben::Array<ben::String> JsonHelper__sort_dedup(const ben::Array<ben::String>& xs, bool lower) {
  BEN_TRACE_FN("JsonHelper__sort_dedup", "src/core/config.ben", 307);
  BEN_TRACE_LINE(308);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(309);
  { auto __ben_iter = xs;
  for (const auto& item : __ben_iter) {
    auto t = item.trim();
    if (lower) {
      t = string__to_ascii_lower(t);
    }
    if (t.empty()) {
      continue;
    }
    auto dup = false;
    { auto __ben_iter = out;
    for (const auto& ex : __ben_iter) {
      if ((ex == t)) {
        dup = true;
        break;
      }
    } }
    if ((!dup)) {
      out.push_back(t);
    }
  } }
  BEN_TRACE_LINE(322);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(323);
  while ((i < __ben_field_or_len(out))) {
    auto j = (i + static_cast<int64_t>(1LL));
    while ((j < __ben_field_or_len(out))) {
      if ((out[j] < out[i])) {
        auto tmp = out[i];
        out.set(i, out[j]);
        out.set(j, tmp);
      }
      j += static_cast<int64_t>(1LL);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(332);
  return out;
}

ben::String JsonHelper__kv_raw(const ben::String& key, const ben::String& val_raw) {
  BEN_TRACE_FN("JsonHelper__kv_raw", "src/core/config.ben", 334);
  BEN_TRACE_LINE(335);
  return (ben::to_str(json__quote(key)) + ben::String(":") + ben::to_str(val_raw));
}

