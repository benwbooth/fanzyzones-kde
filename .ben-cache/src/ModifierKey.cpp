#include "ben_common.hpp"

ben::String ModifierKey__mod_str(const ModifierKey& self) {
  BEN_TRACE_FN("ModifierKey__mod_str", "src/core/config.ben", 535);
  BEN_TRACE_LINE(536);
  return [&]() -> ben::String { auto __m = (self); if (__m == ModifierKey::Shift) { return ben::String("shift");
} else if (__m == ModifierKey::Control) { return ben::String("control");
} else if (__m == ModifierKey::Alt) { return ben::String("alt");
} else if (__m == ModifierKey::Meta) { return ben::String("meta");
} }();
}

ModifierKey ModifierKey__from_str(const ben::String& s) {
  BEN_TRACE_FN("ModifierKey__from_str", "src/core/config.ben", 542);
  BEN_TRACE_LINE(543);
  auto t = string__to_ascii_lower(s.trim());
  BEN_TRACE_LINE(544);
  if (((t == ben::String("control")) || (t == ben::String("ctrl")))) {
    return ModifierKey::Control;
  }
  BEN_TRACE_LINE(546);
  if ((t == ben::String("alt"))) {
    return ModifierKey::Alt;
  }
  BEN_TRACE_LINE(548);
  if (((t == ben::String("meta")) || (t == ben::String("super")))) {
    return ModifierKey::Meta;
  }
  BEN_TRACE_LINE(550);
  return ModifierKey::Shift;
}

