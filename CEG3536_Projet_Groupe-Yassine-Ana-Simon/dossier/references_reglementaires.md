# Références réglementaires et normatives — CEG 3536, projet final (L5-D)

Le véhicule du projet est un **banc pédagogique**, pas un produit. L'analyse
demandée (section 4.12 de l'énoncé) consiste à identifier ce qui
s'appliquerait à un produit réel dérivé du projet, à dire en quelques lignes
ce que cela exigerait, et à le distinguer des consignes internes du
laboratoire STE 2061. La lecture des résumés publics suffit : aucun achat de
norme n'est demandé. Une page au maximum dans le rapport.

## Références remises

| Référence | Objet | Question à se poser pour le projet |
|---|---|---|
| ISO 13850 | Sécurité des machines — fonction d'arrêt d'urgence — principes de conception | L'arrêt d'urgence du véhicule est logiciel (interruption, puis CCR1 = 0 et STB = 0). Que demanderait la norme à un arrêt d'urgence réel ? Qu'est-ce que le projet respecte déjà (aucun redémarrage automatique) ? |
| ISO 26262 | Véhicules routiers — sécurité fonctionnelle | Quelles activités du projet ressemblent, à petite échelle, à ce que la norme organise (exigences, traçabilité vers les essais, analyse des défaillances, état sûr) ? Lesquelles manquent ? |
| CEI 61508 | Sécurité fonctionnelle des systèmes électriques, électroniques et électroniques programmables | Que signifie « état sûr » pour le véhicule (INIT, DÉFAUT, ARRÊT_URGENCE) ? Quelles défaillances sont détectées (encodeur muet, module muet), lesquelles ne le sont pas ? |
| NMB-003 (Innovation, Sciences et Développement économique Canada) | Limites d'émission des appareils numériques | Quelles parties du montage émettraient (commande PWM du moteur, horloges, câblage) ? Pourquoi un banc pédagogique n'est-il pas soumis aux mêmes démarches qu'un produit mis en marché ? |
| Loi sur la santé et la sécurité au travail de l'Ontario | Obligations de l'employeur, du superviseur et du travailleur | Qui porte quelles obligations dans un laboratoire d'enseignement ? Quel lien avec les consignes de sécurité du laboratoire ? |
| Code de déontologie des ingénieurs de l'Ontario (Règlement 941, article 77) | Devoirs de l'ingénieur envers le public, l'employeur, les clients et la profession | Que demande le devoir envers le public à qui livre un système dont la vérification ne porte que sur un modèle (section 4.10, portée de la vérification) ? |

L'intitulé exact et la version en vigueur de chaque référence se vérifient à
la source (organisme de normalisation, Lois-en-ligne de l'Ontario, ISDE) et
se citent dans la déclaration du rapport.

## Consignes internes du laboratoire

Les consignes de sécurité du laboratoire STE 2061 et l'encadré « Sécurité
moteur » de l'énoncé du laboratoire 2 sont des **règles internes** : elles
s'appliquent au banc et aux personnes présentes, et ne sont ni des lois ni
des normes de produit.

## Tableau à remettre

| Référence | S'appliquerait à un produit dérivé ? Pourquoi ? | Ce qu'elle exigerait, en bref | Ce que le projet fait déjà / ce qui manquerait |
|---|---|---|---|
| ISO 13850 | Oui, car un vrai véhicule doit avoir un arrêt d'urgence fiable.|Un arrêt d'urgence de catégorie de sécurité, sans redémarrage automatique et de niveau matériel. |Fait:E-Stop coupe PWM et STB en -1ms Manque: Un vrai arrêt matériel au lieu de logiciel.|
| ISO 26262 | Oui, car c'est la norme de sécurité fonctionnelle des véhicules routiers. |Un cycle de vie complet, une analyse de risques (HARA) et une traçabilité complète. |Fait: état sûr (DÉFAUT, ARRÊT_URGENCE) |
| CEI 61508 |Oui, pour tout système électronique de sécurité programmable. |une analyse des défaillances et une vérification indépendante. | Fait: détection des défaillances, manque:la détection des pannes qui donnent une valeur fausse mais plausible. |
| NMB-003 |Oui, à un produit mis en marché au Canada  |Des limites d'émission et des tests de conformité CEM. |Fait: Rien |
| Loi sur la santé et la sécurité au travail |Oui pour les personnes impliqué dans le projet pas pour la voiture |Des obligations pour l'université, le TA et les étudiants. |Fait: Consigne de sécurité en labo. |
| Règlement 941, article 77 |Oui, à l'ingénieur qui fait ce projet  |Nous avons un devoir envers le public de ne pas livrer un système dangereux. | Fait: Vérification et documentation de notre projet.|
| Consignes du laboratoire STE 2061 | (règle interne) |  Des règles de sécurité au banc|Il ne manque rien, respecté pendant tous le projet. |
