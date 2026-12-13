#include "ben_common.hpp"

UnixSecs time__now_secs() {
  BEN_TRACE_FN("time__now_secs", "/home/ben/src/benos/benlang/stdlib/time.ben", 6);
  BEN_TRACE_LINE(6);
  return UnixSecs(ben::time_unix_secs());
}

UnixMillis time__now_millis() {
  BEN_TRACE_FN("time__now_millis", "/home/ben/src/benos/benlang/stdlib/time.ben", 7);
  BEN_TRACE_LINE(7);
  return UnixMillis(ben::time_unix_millis());
}

