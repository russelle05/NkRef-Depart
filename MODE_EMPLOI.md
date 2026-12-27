MODE D'EMPLOI : 
1. Lancer NkRef (`NkRef.exe`) : une planche vide s'ouvre ; si une reprise `.nkref_autosave.nkref` existe, elle est restaurée avec `*`.
2. Glisser-déposer des images (PNG/JPEG) ou coller (`Ctrl+V`) pour les ajouter sur la planche.
3. Déplacer avec le clic gauche, zoomer à la molette (rendu net auto à partir de `échelle × zoom >= 2.0`).
4. Sélectionner un cadre ou un rectangle pour redimensionner, pivoter, retourner (`X`/`Y`) ou empiler (`PgUp`/`PgDn`).
5. Utiliser l'outil crayon pour annoter ; annuler le dernier trait ou effacer depuis le panneau.
6. Enregistrer la planche complète en `.nkref` (v1, images embarquées) avec `Ctrl+S`.
7. Ouvrir une planche existante avec `Ctrl+O` (compatibilité v1 conservée).
8. En cas de fermeture brutale, la sauvegarde de secours est relue au prochain lancement ; enregistrer avec `Ctrl+S` la nettoie.
9. Consulter `FORMAT.md` pour ce qui est conservé ou perdu à l'enregistrement.
10. Lancer `tests\lancer_tests.bat` pour vérifier la non-régression des tests.