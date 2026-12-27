#pragma once
// NkRefRecovery.h — Sauvegarde automatique et reprise apres fermeture brutale (S4).

#include "NkRef/NkRefFile.h"

namespace nkref {

inline bool NkRefShouldAutosave(bool boardDirty, nkentseu::uint32 ticksSinceSave,
                                nkentseu::uint32 intervalTicks = 1800u) {
    return boardDirty && (ticksSinceSave >= intervalTicks);
}

inline bool NkRefTryRecoverBytes(const uint8 *data, usize size,
                                NkVector<NkRefLoadedItem> &outItems,
                                NkVector<NkRefStroke> &outStrokes,
                                NkRefView &outView,
                                bool &outDark,
                                bool &outShowGrid) {
    if (!data || size < 8u)
        return false;
    return NkRefDeserialize(data, size, outItems, outStrokes, outView, outDark, outShowGrid);
}

} // namespace nkref