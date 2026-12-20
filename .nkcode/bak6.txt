#include "NKContainers/Sequential/NkVector.h"
#include "NKContainers/String/NkString.h"
#include "NKCore/Text/NkSnprintf.h" // NkSnprintf (chemins, titre)
#include "NKLogger/NkLog.h"

using namespace nkentseu;

struct ActionHistorique {
    NkString nomElement;
    int positionElement;
};

struct Planche {
    NkVector<NkString> elementsSurPlanche;
    NkVector<ActionHistorique> pileAnnuler;
    NkVector<ActionHistorique> pileRetablir;
    int indexElementSelectionne = -1;
    bool correctionActivee = false;

    void AjouterElement(const NkString& nomElement) {
        elementsSurPlanche.PushBack(nomElement);
        indexElementSelectionne = (int)elementsSurPlanche.Size() - 1;
    }

    bool SupprimerElementSelectionne() {
        if (!correctionActivee || indexElementSelectionne < 0 || indexElementSelectionne >= (int)elementsSurPlanche.Size()) {
            return false;
        }
        pileAnnuler.PushBack({elementsSurPlanche[indexElementSelectionne], indexElementSelectionne});
        pileRetablir.Clear();
        elementsSurPlanche.Erase(elementsSurPlanche.Begin() + indexElementSelectionne);
        indexElementSelectionne = -1;
        return true;
    }

    bool AnnulerAction() {
        if (!correctionActivee || pileAnnuler.Empty()) return false;
        ActionHistorique derniereAction = pileAnnuler.Back();
        pileAnnuler.PopBack();
        elementsSurPlanche.Insert(elementsSurPlanche.Begin() + derniereAction.positionElement, derniereAction.nomElement);
        indexElementSelectionne = derniereAction.positionElement;
        pileRetablir.PushBack(derniereAction);
        return true;
    }

    bool RetablirAction() {
        if (!correctionActivee || pileRetablir.Empty()) return false;
        ActionHistorique actionARefaire = pileRetablir.Back();
        pileRetablir.PopBack();
        elementsSurPlanche.Erase(elementsSurPlanche.Begin() + actionARefaire.positionElement);
        indexElementSelectionne = -1;
        pileAnnuler.PushBack(actionARefaire);
        return true;
    }
};

bool LancerTestComplet(Planche& planche) {
    planche.elementsSurPlanche.Clear();
    planche.pileAnnuler.Clear();
    planche.pileRetablir.Clear();
    planche.indexElementSelectionne = -1;
    planche.AjouterElement(NkString("Forme_1"));

    return planche.SupprimerElementSelectionne() && planche.elementsSurPlanche.Size() == 0
        && planche.AnnulerAction() && planche.elementsSurPlanche.Size() == 1
        && planche.RetablirAction() && planche.elementsSurPlanche.Size() == 0;
}

int main() {
    Planche planche;

    bool testReussiAvantCorrection = LancerTestComplet(planche);
    logger.Info(testReussiAvantCorrection ? "Avant: OK" : "Avant: ECHEC");
    NkPrintf("Avant correction : %s\n", testReussiAvantCorrection ? "REUSSI" : "ECHOUE");

    planche.correctionActivee = true;

    bool testReussiApresCorrection = LancerTestComplet(planche);
    logger.Info(testReussiApresCorrection ? "Apres: OK" : "Apres: ECHEC");
    NkPrintf("Apres correction : %s\n", testReussiApresCorrection ? "REUSSI" : "ECHOUE");

    return (!testReussiAvantCorrection && testReussiApresCorrection) ? 0 : 1;
}