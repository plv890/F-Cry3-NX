#pragma once
// fc3_dk_frame_batch (2026-12-01): skip re-binding the same buffer range; compare sampler fetch words in runs.
#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

template<unsigned Slots>
struct DrawBindings {
  struct Range { uint64_t address = 0; uint32_t bytes = 0; };
  std::array<Range,Slots> previous{};
  uint32_t valid = 0;

  bool changed(unsigned slot, uint64_t address, uint32_t bytes) {
    const uint32_t bit = 1u << slot;
    const auto& old = previous[slot];
    if ((valid & bit) && old.address == address && old.bytes == bytes) return false;
    previous[slot] = {address,bytes};
    valid |= bit;
    return true;
  }
};

// Fetch constants occupy six words per sampler. Consecutive live slots can
// be compared as one range; holes may change independently.
inline bool same_sampler_words(unsigned slots, const uint32_t* previous, const uint32_t* current) {
  while (slots) {
    const unsigned first = std::countr_zero(slots);
    const unsigned count = std::countr_one(slots >> first);
    if (std::memcmp(previous + 6*first, current + 6*first, count*6*sizeof(uint32_t))) return false;
    slots &= ~(((1u<<count)-1)<<first);
  }
  return true;
}
