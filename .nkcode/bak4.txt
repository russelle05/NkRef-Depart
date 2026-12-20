# Décisions techniques et d'organisation — NkRef

Décision S1-1 : Impossibilité de supprimer et d'annuler une action faite
- Problème :L'artiste observé ne peut ni supprimer facilement un élément/une action réalisée sur la planche ni annuler (et rétablir) une action effectuée par erreur, ce qui rallonge la tâche et provoque des manipulations répétitives ou des abandons.
- Option A : Ajouter un historique d'actions dédié (pile d'annulation/rétablissement) et une action de suppression ciblée sur la sélection courante via la modification la plus petite possible, en utilisant uniquement les types et conteneurs du moteur (`NkVector`, `NkString`, `NkPrintf`, logger) et en démarrant par un test qui échoue avant la correction et passe après.
- Option B : Réécrire ou refondre l'ensemble de la gestion de la scène et de l'interface en introduisant des structures génériques externes avant de traiter la suppression et l'annulation.
- Choix : Option A.
- Raison : L'Option A limite l'impact au périmètre nécessaire (suppression d'une action/élément et pile annuler/rétablir), respecte l'interdiction d'utiliser la bibliothèque standard et l'architecture du kit Nkentseu, facilite la preuve par test avant/après ainsi que la relecture par le binôme, et prépare directement l'exigence d'annulation des gestes ajoutés.