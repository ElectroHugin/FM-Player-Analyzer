# Changements

<!-- French translation of CHANGELOG.md, shown in the app ("What's new").
     Only the newest versions are translated; older ones show in English. -->

## Unreleased

## 2.3.3 – 2026-12-07

- Meilleur XI FM27 : les joueurs gardent leur côté entre les deux compositions (la gauche reste à gauche, la droite à droite) ; seuls les ailiers de la ligne des milieux offensifs peuvent permuter. Au choix Strict, Équilibré (par défaut) ou Libre, ou ligne par ligne, sous Paramètres → Effectif et analyse → Composition automatique. Les places fixées par clic droit ne sont pas limitées.
- Quand deux compositions sont presque égales (jusqu'à 2 DWRS pour toute l'équipe, réglable), celle qui a le plus de joueurs à leur poste naturel l'emporte.
- Corrigé : la tolérance DWRS pour des chemins plus courts était enregistrée à 1 au maximum ; les valeurs jusqu'à 20 sont désormais conservées. L'aperçu de la connaissance du poste dans les paramètres n'est plus coupé.
- Corrigé : certaines sauvegardes FM27 ne pouvaient pas être importées (« the save layout … differs from the known builds »). Les joueurs créés au cours d'une carrière pouvaient masquer l'Unique ID d'autres joueurs.

## 2.3.2 – 2026-12-06

- Nouvelles langues de l'interface : chinois simplifié (简体中文, proposé par la communauté), français, italien, espagnol et russe. À choisir dans le menu Langue. Le français, l'italien, l'espagnol et le russe ont été traduits avec un outil d'IA et ne sont pas encore relus par des locuteurs natifs ; les corrections sont les bienvenues sous forme de ticket Translation.
- Les textes pas encore traduits s'affichent en anglais.
- Traduire l'application dans d'autres langues est désormais bien plus simple : voir TRANSLATING.md ou ouvrir un ticket Translation.
- Les termes du jeu (attributs, postes, qualité du pied, personnalités, temps de jeu, etc.) suivent désormais les textes officiels de chaque version linguistique du jeu.
- Les noms et abréviations des rôles FM27 suivent la langue de l'interface, formulés comme dans cette version linguistique du jeu. Vos tactiques et paramètres restent inchangés.
- Les valeurs des joueurs suivent de même la langue de l'interface : attributs, personnalité, qualité du pied, pied préféré et postes.
- Les montants peuvent s'afficher en livres, dollars américains, euros, francs suisses, yuans chinois ou roubles russes (Langue → Devise), convertis avec les taux de change du jeu. Par défaut, la devise correspond à la langue de l'interface. Les valeurs enregistrées restent inchangées.
- Pour FM27, l'import propose désormais d'abord la sauvegarde. Les exports HTML/CSV fonctionnent toujours comme avant.
- Les exports HTML/CSV sont lus dans toutes les langues de jeu prises en charge (anglais, allemand, français, italien, chinois simplifié, russe, espagnol). La langue est reconnue d'après les en-têtes de colonnes ; elle peut aussi être définie dans Paramètres → Import.
- Vérification des mises à jour facultative, désactivée par défaut : l'application demande une fois si elle peut chercher de nouvelles versions au démarrage. Elle demande seulement à GitHub la dernière version et n'envoie aucune donnée sur vous ou vos sauvegardes.
- Une nouvelle version s'affiche comme indication avec ses changements et un bouton de téléchargement qui ouvre la page de la version. Rien n'est installé automatiquement ; une version peut être ignorée.
- Paramètres → Sauvegardes → Mises à jour : activer ou désactiver la vérification, inclure les versions de test ou vérifier maintenant.
- Après une mise à jour, l'application affiche une fois les nouveautés, dans la langue de l'interface. « Ne plus afficher » désactive cela (aussi dans Paramètres → Sauvegardes → Mises à jour) ; Aide → Nouveautés les affiche à tout moment. L'indication de mise à jour montre elle aussi les changements de la nouvelle version dans la langue de l'interface.
- Meilleur XI FM27 : un joueur peut dépanner à une place hors de ses postes dans l'une des deux compositions, pour que des places ne restent plus vides simplement parce que personne n'a les deux postes. Le rôle apparaît hachuré quand sa valeur y est réduite.
- Le Meilleur XI FM27 utilise la connaissance de chaque joueur pour chaque poste tirée de la sauvegarde (1–20, les points de couleur dans le jeu). À partir de 8, il compte entièrement à une place, car les tests du moteur de match FM27 ne montrent aucune pénalité à partir de là ; de 7 à 5, sa valeur baisse un peu ; sous 5, il n'y joue pas. Réglable dans Paramètres → Effectif et analyse. Les exports sans ces valeurs gardent le facteur 0,80.
- Les attributs cachés (Régularité, Matchs Importants, Pression, Professionnalisme, Tempérament, Tendance à se blesser, Violence, Polyvalence) peuvent être lus dans une sauvegarde FM27 si tu le souhaites : Paramètres → Import, désactivé par défaut. Les profils d'évaluation DWRS peuvent alors les pondérer ; leur poids reste 0 tant que tu ne le changes pas. Les joueurs sans ces valeurs sont évalués comme avant.
- Les joueurs sont aussi évalués pour des rôles qui ne leur sont pas attribués quand la composition en a besoin.
- Meilleur XI FM27 : les joueurs de l'équipe B se déplacent aussi par clic droit, comme le onze de départ.
- La tolérance DWRS pour des chemins plus courts entre les deux dispositifs va maintenant jusqu'à 20 (avant 1).
- Vue combinée : une place libre avec et sans ballon s'affiche dans une seule case, et les places libres ne tracent plus de lignes de liaison.
- Le profil de notation FM27 « DWRS FM27 · harvestgreen22 » utilise les nouvelles mesures de harvestgreen22 : niveaux d'attribut de 1 à 20 (jusqu'ici jusqu'à 18), matchs contre les 19 clubs de Premier League avec leurs vraies tactiques. Vitesse et Accélération comptent toujours le plus ; Volume de jeu compte moins, Qualités phys. nat. et Centres ne comptent plus, Décisions compte désormais.
- Les sauvegardes utilisant ce profil passent aux nouvelles données et sont recalculées une fois. Les profils modifiés gardent vos changements ; « Restaurer l'original » donne les nouvelles données.
