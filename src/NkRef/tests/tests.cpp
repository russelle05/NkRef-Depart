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

    // Cas limite 1 : copie vide
    if (nkref::NkRefDeserialize(nullptr, 0, items_out, strokes_out, view_out, dark_out, showGrid_out)) {
        nkentseu::NkPrintfSortie("Erreur : une copie vide ne doit pas être acceptée.\n");
        return 4;
    }

    // Cas limite 2 : copie coupée au milieu
    nkentseu::usize moitie = copie.Size() / 2;
    if (nkref::NkRefDeserialize(copie.Data(), moitie, items_out, strokes_out, view_out, dark_out, showGrid_out)) {
        nkentseu::NkPrintfSortie("Erreur : une copie tronquée ne doit pas être acceptée.\n");
        return 5;
    }

    nkentseu::NkPrintfSortie("SUCCÈS : copie automatique, cas vide et cas tronqué validés.\n");
    return 0;
}
// #include "NKContainers/Sequential/NkVector.h"
// #include "NKContainers/String/NkString.h"
// #include "NKCore/Text/NkSnprintf.h" // NkSnprintf (chemins, titre)
// #include "NKLogger/NkLog.h"

// using namespace nkentseu;

// struct ActionHistorique {
    // NkString nomElement;
    // int positionElement;
// };

// struct Planche {
    // NkVector<NkString> elementsSurPlanche;
    // NkVector<ActionHistorique> pileAnnuler;
    // NkVector<ActionHistorique> pileRetablir;
    // int indexElementSelectionne = -1;
    // bool correctionActivee = false;

    // void AjouterElement(const NkString& nomElement) {
        // elementsSurPlanche.PushBack(nomElement);
        // indexElementSelectionne = (int)elementsSurPlanche.Size() - 1;
    // }

    // bool SupprimerElementSelectionne() {
        // if (!correctionActivee || indexElementSelectionne < 0 || indexElementSelectionne >= (int)elementsSurPlanche.Size()) {
            // return false;
        // }
        // pileAnnuler.PushBack({elementsSurPlanche[indexElementSelectionne], indexElementSelectionne});
        // pileRetablir.Clear();
        // elementsSurPlanche.Erase(elementsSurPlanche.Begin() + indexElementSelectionne);
        // indexElementSelectionne = -1;
        // return true;
    // }

    // bool AnnulerAction() {
        // if (!correctionActivee || pileAnnuler.Empty()) return false;
        // ActionHistorique derniereAction = pileAnnuler.Back();
        // pileAnnuler.PopBack();
        // elementsSurPlanche.Insert(elementsSurPlanche.Begin() + derniereAction.positionElement, derniereAction.nomElement);
        // indexElementSelectionne = derniereAction.positionElement;
        // pileRetablir.PushBack(derniereAction);
        // return true;
    // }

    // bool RetablirAction() {
        // if (!correctionActivee || pileRetablir.Empty()) return false;
        // ActionHistorique actionARefaire = pileRetablir.Back();
        // pileRetablir.PopBack();
        // elementsSurPlanche.Erase(elementsSurPlanche.Begin() + actionARefaire.positionElement);
        // indexElementSelectionne = -1;
        // pileAnnuler.PushBack(actionARefaire);
        // return true;
    // }
// };

// bool LancerTestComplet(Planche& planche) {
    // planche.elementsSurPlanche.Clear();
    // planche.pileAnnuler.Clear();
    // planche.pileRetablir.Clear();
    // planche.indexElementSelectionne = -1;
    // planche.AjouterElement(NkString("Forme_1"));

    // return planche.SupprimerElementSelectionne() && planche.elementsSurPlanche.Size() == 0
        // && planche.AnnulerAction() && planche.elementsSurPlanche.Size() == 1
        // && planche.RetablirAction() && planche.elementsSurPlanche.Size() == 0;
// }

// int main() {
    // Planche planche;

    // bool testReussiAvantCorrection = LancerTestComplet(planche);
    // logger.Info(testReussiAvantCorrection ? "Avant: OK" : "Avant: ECHEC");
    // NkPrintf("Avant correction : %s\n", testReussiAvantCorrection ? "REUSSI" : "ECHOUE");

    // planche.correctionActivee = true;

    // bool testReussiApresCorrection = LancerTestComplet(planche);
    // logger.Info(testReussiApresCorrection ? "Apres: OK" : "Apres: ECHEC");
    // NkPrintf("Apres correction : %s\n", testReussiApresCorrection ? "REUSSI" : "ECHOUE");

    // return (!testReussiAvantCorrection && testReussiApresCorrection) ? 0 : 1;
// }