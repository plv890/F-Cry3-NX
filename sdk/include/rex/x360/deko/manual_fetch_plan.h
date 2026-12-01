#pragma once
// fc3_dk_frame_batch (2026-12-01): the manual-fetch descriptor table of one vertex layout, built once.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>

// Immutable after vertex layout decoding. A shader can fetch from up to four
// storage buffers. Only the component swizzle depends on live fetch registers.
struct ManualFetchPlan {
  using Words = std::array<uint32_t, 128>;
  struct Swizzle { uint32_t word, binding, value; };
  Words words{};
  std::array<Swizzle, 32> swizzles{};
  unsigned count = 0;

  template<class Elements, class Slots, class Remap>
  bool prepare(const Elements& elements, const Slots& slots, Remap remap) {
    if (slots.size() > 4) return false;
    for (const auto& m : elements) {
      if (m.k >= 32) continue;
      auto it = std::find(slots.begin(), slots.end(), m.ranura);
      if (it == slots.end()) return false;
      unsigned b = static_cast<unsigned>(it - slots.begin());
      unsigned i = m.k * 4;
      words[i] = b | (m.formato << 8) | (uint32_t(m.con_signo) << 16) | (uint32_t(m.entero) << 17);
      words[i+1] = m.offset;
      words[i+2] = m.zancada;
      words[i+3] = m.remapeo;
      // A repeated descriptor index needs last-write semantics. Fall back.
      for (unsigned j = 0; j < count; ++j)
        if (swizzles[j].word == i+3) return false;
      if (m.componentes16)
        swizzles[count++] = {i+3, b, remap(m.remapeo, m.componentes16)};
    }
    return true;
  }

  void write(void* destination, unsigned swapped) const {
    std::memcpy(destination, words.data(), sizeof(words));
    for (unsigned j = 0; j < count; ++j) {
      const auto& s = swizzles[j];
      if ((swapped >> s.binding) & 1)
        std::memcpy(static_cast<char*>(destination) + 4 * s.word, &s.value, sizeof(s.value));
    }
  }
};
