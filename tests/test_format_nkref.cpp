// tests/test_format_nkref.cpp
#include "NkRef/NkRefFile.h"

namespace {
void PushU32(nkentseu::NkVector<nkref::uint8> &out, nkentseu::uint32 v) {
    const nkentseu::uint8 *p = reinterpret_cast<const nkentseu::uint8 *>(&v);
    for (int i = 0; i < 4; ++i) out.PushBack(p[i]);
}
void PushF32(nkentseu::NkVector<nkref::uint8> &out, float v) {
    const nkentseu::uint8 *p = reinterpret_cast<const nkentseu::uint8 *>(&v);
    for (int i = 0; i < 4; ++i) out.PushBack(p[i]);
}
} // namespace

int main() {
    using namespace nkref;

    // 1. Vraie planche v1 minimale (0 item, 0 stroke) lue par NkRefDeserialize
    NkVector<uint8> v1;
    v1.PushBack('N'); v1.PushBack('K'); v1.PushBack('R'); v1.PushBack('F');
    PushU32(v1, 1u);          // version 1
    PushF32(v1, 0.0f);        // view.center.x
    PushF32(v1, 0.0f);        // view.center.y
    PushF32(v1, 1.5f);        // view.zoom
    v1.PushBack(1u);          // darkTheme
    v1.PushBack(0u);          // showGrid (0 = visible)
    v1.PushBack(0u); v1.PushBack(0u);
    PushU32(v1, 0u);          // nItems
    PushU32(v1, 0u);          // nStrokes

    NkVector<NkRefLoadedItem> items;
    NkVector<NkRefStroke> strokes;
    NkRefView view;
    bool dark = false;
    bool showGrid = false;

    if (!NkRefDeserialize(v1.Data(), v1.Size(), items, strokes, view, dark, showGrid))
        return 1;
    if (!dark || !showGrid || view.zoom != 1.5f)
        return 2;

    // 2. Version non supportee (ex. v99) -> doit etre rejetee par NkRefDeserialize
    NkVector<uint8> v99 = v1;
    v99[4] = 99u; v99[5] = 0u; v99[6] = 0u; v99[7] = 0u;
    if (NkRefDeserialize(v99.Data(), v99.Size(), items, strokes, view, dark, showGrid))
        return 3;

    return 0;
}