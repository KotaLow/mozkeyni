// Copyright 2026 Mozkey contributors.
#ifndef MOZC_SESSION_DIRECT_LOOKUP_H_
#define MOZC_SESSION_DIRECT_LOOKUP_H_

#include <cstddef>
#include <cstdint>
#include <string>

#include "dictionary/direct_lookup.h"
#include "protocol/commands.pb.h"

namespace mozc::session {

// Separate from converter segments and Undo snapshots. Only a visible row
// from this opening can be selected by an asynchronous renderer callback.
class DirectLookupMenu {
 public:
  DirectLookupMenu(std::string reading, dictionary::DirectLookupResult result,
                   size_t page_size);

  const std::string& reading() const { return reading_; }
  const dictionary::DirectLookupResult& result() const { return result_; }
  const std::string& selected() const { return result_.entries[focus_].value; }
  void Move(int offset);
  void First() { focus_ = 0; }
  void Last();
  void SelectVisible(int32_t id);
  void Fill(commands::Output* output) const;
  int page_size() const { return page_size_; }

 private:
  size_t begin() const { return focus_ - focus_ % page_size_; }
  size_t end() const;
  std::string reading_;
  dictionary::DirectLookupResult result_;
  size_t page_size_;
  size_t focus_ = 0;
  int32_t first_id_;
};

}  // namespace mozc::session
#endif  // MOZC_SESSION_DIRECT_LOOKUP_H_
