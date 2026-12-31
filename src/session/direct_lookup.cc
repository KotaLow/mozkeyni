// Copyright 2026 Mozkey contributors.
#include "session/direct_lookup.h"

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <utility>

#include "absl/strings/str_cat.h"
#include "base/util.h"
#include "protocol/direct_lookup_id.h"

namespace mozc::session {
namespace {

int32_t AllocateIds(size_t count) {
  // Process-wide to avoid reusing IDs across fields and sessions. Leave
  // room above the last starting ID for a complete bounded result.
  static std::atomic<uint32_t> next{0};
  return commands::kDirectLookupIdBase +
         (next.fetch_add(count, std::memory_order_relaxed) % (1u << 29));
}

}  // namespace

DirectLookupMenu::DirectLookupMenu(std::string reading,
                                   dictionary::DirectLookupResult result,
                                   size_t page_size)
    : reading_(std::move(reading)),
      result_(std::move(result)),
      page_size_(std::clamp<size_t>(page_size, 1, 9)),
      first_id_(AllocateIds(std::max<size_t>(1, result_.entries.size()))) {}

size_t DirectLookupMenu::end() const {
  return std::min(begin() + page_size_, result_.entries.size());
}

void DirectLookupMenu::Last() {
  if (!result_.entries.empty()) focus_ = result_.entries.size() - 1;
}

void DirectLookupMenu::Move(int offset) {
  if (result_.entries.empty()) return;
  const int last = static_cast<int>(result_.entries.size()) - 1;
  focus_ = std::clamp(static_cast<int>(focus_) + offset, 0, last);
}

void DirectLookupMenu::SelectVisible(int32_t id) {
  if (id < first_id_) return;
  const size_t row = id - first_id_;
  if (begin() <= row && row < end()) focus_ = row;
}

void DirectLookupMenu::Fill(commands::Output* output) const {
  using Status = dictionary::DirectLookupResult::Status;
  const bool partial = result_.status == Status::kPartial;
  const bool empty = result_.entries.empty();
  const auto& text = empty ? reading_ : selected();
  auto* preedit = output->mutable_preedit();
  auto* segment = preedit->add_segment();
  segment->set_key(reading_);
  segment->set_value(text);
  segment->set_value_length(Util::CharsLen(text));
  segment->set_annotation(commands::Preedit::Segment::HIGHLIGHT);
  preedit->set_highlighted_position(0);
  preedit->set_cursor(segment->value_length());

  auto* window = output->mutable_candidate_window();
  window->set_category(commands::CONVERSION);
  window->set_position(0);
  window->set_size(empty ? 1 : result_.entries.size());
  window->set_page_size(page_size_);
  window->set_focused_index(focus_);
  auto* footer = window->mutable_footer();
  footer->set_label(absl::StrCat(partial ? "辞書（一部） " : "辞書 ", reading_,
                                "  Esc で戻る"));
  footer->set_index_visible(!empty);
  if (empty) {
    // Informational row only. It has no corresponding entry to commit.
    auto* notice = window->add_candidate();
    notice->set_index(0);
    notice->set_id(first_id_);
    notice->set_value(result_.status == Status::kComplete
                          ? "システム・ユーザー辞書に一致なし"
                          : partial ? "検索を途中で終了しました"
                                    : "辞書を検索できませんでした");
    return;
  }

  // TSF hosts that draw their own list read CandidateList, using indices
  // local to that list. Never export all pages of a dense reading.
  auto* page = output->mutable_all_candidate_words();
  page->set_category(commands::CONVERSION);
  page->set_focused_index(focus_ - begin());
  for (size_t i = begin(); i < end(); ++i) {
    const auto& entry = result_.entries[i];
    auto* row = window->add_candidate();
    row->set_id(first_id_ + static_cast<int32_t>(i));
    row->set_index(i);
    row->set_value(entry.value);
    row->mutable_annotation()->set_description(
        entry.user ? (entry.system ? "システム・ユーザー" : "ユーザー")
                   : "システム");
    auto* word = page->add_candidates();
    word->set_id(row->id());
    word->set_index(i - begin());
    word->set_key(reading_);
    word->set_value(entry.value);
    *word->mutable_annotation() = row->annotation();
  }
}

}  // namespace mozc::session
