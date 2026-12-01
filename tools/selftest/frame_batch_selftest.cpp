// Host self-test for the fc3_dk_frame_batch helpers (Codex 2026-12-01, constant-upload part dropped).
// g++ -std=c++23 -O2 -I sdk/include/rex/x360/deko tools/selftest/frame_batch_selftest.cpp -o fb_selftest && ./fb_selftest
#include "constant_banks.h"
#include "draw_bindings.h"
#include "manual_fetch_plan.h"
#undef NDEBUG
#include <cassert>
#include <cstdio>
#include <random>
#include <vector>
struct Attribute {
  uint32_t k, ranura, formato, offset, zancada, remapeo, componentes16;
  bool con_signo, entero;
};
static uint32_t swap_components(uint32_t code, uint32_t n) {
  uint32_t out = 0;
  for (unsigned i = 0; i < 4; ++i) {
    unsigned v = (code >> (3 * i)) & 7;
    if (v == 7) v = i;
    if (v < 4 && (v < 2 || n == 4)) v ^= 1;
    out |= v << (3 * i);
  }
  return out;
}
int main() {
  std::mt19937 rng(812);
  for (unsigned test = 0; test < 2000; ++test) {
    std::vector<unsigned> slots{11, 95, 0, 61};
    std::shuffle(slots.begin(), slots.end(), rng);
    std::vector<Attribute> attrs;
    for (unsigned k = 0; k < 36; ++k)
      if (rng() & 1)
        attrs.push_back({k, slots[rng() % 4], unsigned(rng() % 64), unsigned(rng()), unsigned(rng() % 256),
                         unsigned(rng() % 4096), (rng() & 1) ? 0u : ((rng() & 1) ? 4u : 2u), bool(rng() & 1), bool(rng() & 1)});
    ManualFetchPlan plan;
    assert(plan.prepare(attrs, slots, swap_components));
    for (unsigned mask = 0; mask < 16; ++mask) {
      std::array<uint32_t, 128> ref{}, result;
      for (const auto& m : attrs) {
        if (m.k >= 32) continue;
        unsigned b = 0;
        while (slots[b] != m.ranura) ++b;
        ref[4 * m.k] = b | (m.formato << 8) | (unsigned(m.con_signo) << 16) | (unsigned(m.entero) << 17);
        ref[4 * m.k + 1] = m.offset;
        ref[4 * m.k + 2] = m.zancada;
        ref[4 * m.k + 3] = (m.componentes16 && (mask & (1u << b))) ? swap_components(m.remapeo, m.componentes16) : m.remapeo;
      }
      plan.write(result.data(), mask);
      assert(ref == result);
    }
  }
  // A repeated descriptor index with a swizzle must refuse (the caller falls back to the per-draw path).
  {
    std::vector<unsigned> slots{3};
    std::vector<Attribute> dup{{5, 3, 1, 0, 16, 0x688, 2, false, false}, {5, 3, 2, 4, 16, 0x688, 2, false, false}};
    ManualFetchPlan plan;
    assert(!plan.prepare(dup, slots, swap_components));
  }
  DrawBindings<16> bindings;
  std::array<uint64_t, 16> address{};
  std::array<unsigned, 16> sizes{};
  std::array<bool, 16> valid{};
  for (unsigned i = 0; i < 100000; ++i) {
    if (!(rng() % 37)) { bindings.valid = 0; valid.fill(false); }
    auto slot = rng() % 16;
    auto gpu = (rng() & 1) ? address[slot] : uint64_t(rng());
    auto bytes = (rng() & 1) ? sizes[slot] : unsigned(rng());
    assert(bindings.changed(slot, gpu, bytes) == (!valid[slot] || gpu != address[slot] || bytes != sizes[slot]));
    address[slot] = gpu; sizes[slot] = bytes; valid[slot] = true;
  }
  std::array<uint32_t, 0x48c0> mirror{}, reference{};
  std::array<uint8_t, 4 * 2240 + 3> input{};
  for (unsigned test = 0; test < 5000; ++test) {
    unsigned start = 0x4000 + rng() % 2240, n = 1 + rng() % (0x48c0 - start), misalign = rng() % 4, dirty = 0;
    for (unsigned i = 0; i < n; ++i) {
      auto word = (rng() % 3) ? reference[start + i] : uint32_t(rng());
      unsigned bank = start + i < 0x4400 ? 0 : start + i < 0x4800 ? 1 : 2;
      if (reference[start + i] != word) dirty |= 1u << bank;
      reference[start + i] = word;
      for (unsigned j = 0; j < 4; ++j) input[misalign + 4 * i + j] = uint8_t(word >> (24 - 8 * j));
    }
    assert(update_constant_banks(mirror.data(), start, input.data() + misalign, n) == dirty);
    assert(mirror == reference);
    assert(update_constant_banks(mirror.data(), start, input.data() + misalign, n) == 0);
  }
  std::array<uint32_t, 96> previous{}, current{};
  for (unsigned mask = 0; mask < 65536; ++mask) {
    unsigned word = rng() % 96;
    current[word] = 1;
    assert(same_sampler_words(mask, previous.data(), current.data()) == !(mask & (1u << (word / 6))));
    current[word] = 0;
    assert(same_sampler_words(mask, previous.data(), current.data()));
  }
  std::puts("PASS frame_batch helpers: 32000 layout/mask cases, duplicate index, bindings, constant banks, sampler runs");
}
