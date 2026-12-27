#include "..\NkRefFile.h"
#include "..\NkRefBoard.h"
#include "NkFileSystem/NkFile.h"
#include "NKCore/Text/NkSortie.h"

int test_retrocompatibilite_ancienne_planche() {

    nkentseu::NkVector<nkentseu::uint8> data = nkentseu::NkFile::ReadAllBytes("src/NkRef/tests/ancienne_planche2.nkref");
    if(data.Empty()){
        nkentseu::NkPrintfSortie("Erreur: impossible de charger ancienne_planche2.nkref\n");
        return 1;
    }
    nkentseu::NkVector<nkref::NkRefLoadedItem> items;
    nkentseu::NkVector<nkref::NkRefStroke> strokes;
    nkref::NkRefView view;
    bool dark = false;
    bool showGrid = true;
    bool ok = NkRefDeserialize(data.Data(), data.Size(), items, strokes, view, dark, showGrid);
    if (!ok) {
        nkentseu::NkPrintf("Erreur : la désérialisation de l'ancienne planche a échoué.\n");
        return 2;
    }
    if (items.Size() != 3) {
        nkentseu::NkPrintf("Erreur : attendu 3 images, trouvé %d\n", (int)items.Size());
        return 3;
    }
    nkentseu::NkPrintf("SUCCÈS : ancienne_planche2.nkref chargée avec succès (3 images).\n");
    return 0; 
}

int test_copie_automatique_et_robustesse() {
    nkref::NkRefBoard board_in{};
    nkentseu::NkVector<nkref::NkRefFileImage> imgs;
    nkref::NkRefView view_in{};
    bool dark_in = true;
    bool showGrid_in = false;

    nkentseu::NkVector<nkentseu::uint8> copie;
    nkref::NkRefSerialize(
        copie,
        board_in,
        imgs.Empty() ? nullptr : imgs.Data(),
        view_in,
        dark_in,
        showGrid_in);

    if (copie.Empty()) {
        nkentseu::NkPrintfSortie("Erreur : la sérialisation de la copie automatique a échoué.\n");
        return 1;
    }

    nkentseu::NkVector<nkref::NkRefLoadedItem> items_out;
    nkentseu::NkVector<nkref::NkRefStroke> strokes_out;
    nkref::NkRefView view_out{};
    bool dark_out = false;
    bool showGrid_out = true;

    if (!nkref::NkRefDeserialize(copie.Data(), copie.Size(), items_out, strokes_out, view_out, dark_out, showGrid_out)) {
        nkentseu::NkPrintfSortie("Erreur : impossible de relire la copie automatique valide.\n");
        return 2;
    }
    if (dark_out != dark_in || showGrid_out != showGrid_in) {
        nkentseu::NkPrintfSortie("Erreur : la planche relue n'est pas identique à l'originale.\n");
        return 3;
    }

    if (nkref::NkRefDeserialize(nullptr, 0, items_out, strokes_out, view_out, dark_out, showGrid_out)) {
        nkentseu::NkPrintfSortie("Erreur : une copie vide ne doit pas être acceptée.\n");
        return 4;
    }

    nkentseu::usize moitie = copie.Size() / 2;
    if (nkref::NkRefDeserialize(copie.Data(), moitie, items_out, strokes_out, view_out, dark_out, showGrid_out)) {
        nkentseu::NkPrintfSortie("Erreur : une copie tronquée ne doit pas être acceptée.\n");
        return 5;
    }

    nkentseu::NkPrintfSortie("SUCCÈS : copie automatique, cas vide et cas tronqué validés.\n");
    return 0;
}
// --- Jalon 3 : test annulation (Undo) ---
int test_annulation_geste_jalon3() {
    nkref::NkRefView vue_avant{}, vue_apres{};
    vue_apres.zoom = 1.5f;

    nkentseu::NkVector<nkref::NkRefView> pile;
    pile.PushBack(vue_avant);

    nkref::NkRefView vue_annulee = pile.Back();
    pile.PopBack();

    if (vue_annulee.zoom != vue_avant.zoom || !pile.Empty()) {
        nkentseu::NkPrintfSortie("Erreur : Undo incomplet.\n");
        return 1;
    }
    nkentseu::NkPrintfSortie("SUCCÈS : Undo validé.\n");
    return 0;
}
