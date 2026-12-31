// Copyright 2026 Mozkey contributors.
#ifndef MOZC_PROTOCOL_DIRECT_LOOKUP_ID_H_
#define MOZC_PROTOCOL_DIRECT_LOOKUP_ID_H_

#include <cstdint>

namespace mozc::commands {
// Ordinary segment indices are small. Meta candidates have negative IDs.
// Reserve a disjoint range for short-lived dictionary window callbacks.
inline constexpr int32_t kDirectLookupIdBase = 1 << 30;
}  // namespace mozc::commands
#endif  // MOZC_PROTOCOL_DIRECT_LOOKUP_ID_H_
