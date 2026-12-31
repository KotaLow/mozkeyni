// Copyright 2026 Mozkey contributors.
#ifndef MOZC_DICTIONARY_DIRECT_LOOKUP_H_
#define MOZC_DICTIONARY_DIRECT_LOOKUP_H_

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace mozc::dictionary {

// Local only. Never serialized as a cost query or fed into a predictor.
struct DirectLookupResult {
  struct Entry {
    std::string value;
    bool system = false;
    bool user = false;
  };

  enum class Status { kUnavailable, kComplete, kPartial };
  Status status = Status::kUnavailable;
  std::vector<Entry> entries;

  // Revoke open results when either source of suppression rules changes.
  std::weak_ptr<const void> user_index;
  std::weak_ptr<const void> external_index;
  uint64_t generation = 0;
};

}  // namespace mozc::dictionary
#endif  // MOZC_DICTIONARY_DIRECT_LOOKUP_H_
