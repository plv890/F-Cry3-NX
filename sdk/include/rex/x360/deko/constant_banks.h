#pragma once
// fc3_dk_frame_batch (2026-12-01): a contiguous PM4 payload into the VS/PS/fetch constant banks in one loop.
#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstring>

// Only the VS, PS and fetch register banks have this contract. All packet
// side effects and discontinuous reads stay in the caller. Returns a bit per
// bank (VS, PS, fetch) whose words changed.
inline unsigned update_constant_banks(uint32_t* mirror, uint32_t index, const uint8_t* source, uint32_t count) {
  unsigned dirty=0;
  while (count) {
    const unsigned bank = index < 0x4400 ? 0 : index < 0x4800 ? 1 : 2;
    const unsigned stop = bank==0 ? 0x4400 : bank==1 ? 0x4800 : 0x48c0;
    const unsigned n = std::min(count, stop-index);
    unsigned changed=0;
    for (unsigned i=0;i<n;++i) {
      uint32_t word;
      std::memcpy(&word,source+i*4,4);
      if constexpr (std::endian::native==std::endian::little) word=std::byteswap(word);
      changed |= word ^ mirror[index+i];
      mirror[index+i]=word;
    }
    if (changed) dirty |= 1u<<bank;
    index+=n; source+=4*n; count-=n;
  }
  return dirty;
}
