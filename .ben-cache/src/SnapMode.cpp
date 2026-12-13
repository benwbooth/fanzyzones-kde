#include "ben_common.hpp"

ben::String SnapMode__mode_str(const SnapMode& self) {
  BEN_TRACE_FN("SnapMode__mode_str", "src/core/config.ben", 520);
  BEN_TRACE_LINE(521);
  return [&]() -> ben::String { auto __m = (self); if (__m == SnapMode::Auto) { return ben::String("auto");
} else if (__m == SnapMode::Modifier) { return ben::String("modifier");
} else if (__m == SnapMode::Distance) { return ben::String("distance");
} }();
}

SnapMode SnapMode__from_str(const ben::String& s) {
  BEN_TRACE_FN("SnapMode__from_str", "src/core/config.ben", 526);
  BEN_TRACE_LINE(527);
  auto t = string__to_ascii_lower(s.trim());
  BEN_TRACE_LINE(528);
  if ((t == ben::String("auto"))) {
    return SnapMode::Auto;
  }
  BEN_TRACE_LINE(530);
  if ((t == ben::String("distance"))) {
    return SnapMode::Distance;
  }
  BEN_TRACE_LINE(532);
  return SnapMode::Modifier;
}

