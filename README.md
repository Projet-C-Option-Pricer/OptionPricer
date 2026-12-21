# Option Pricer en C++

**C++ for Finance · ESILV A4 · Groupe IF6 · 2026**

Charles Boullay · Clément Romano · Johann Cali · Paul Gouret

Le programme calcule le prix d’options européennes, asiatiques et américaines. Au lancement, il exécute les tests de l’équipe, compare les méthodes de valorisation sur les mêmes options européennes et affiche deux exemples d’options américaines.

## Compiler et lancer le projet

Sous Windows, installer Visual Studio avec la charge de travail **Développement Desktop en C++** et le SDK Windows. Le projet utilise C++20 et sélectionne les outils MSVC `v143` avec Visual Studio 2022 ou `v145` avec Visual Studio 2026.

1. Cloner le dépôt ou télécharger puis décompresser la branche `main`.
2. Ouvrir la solution [Projet_Pricer_Cpp.sln](Projet_Pricer_Cpp.sln) à la racine.
3. Sélectionner **Release** et **x64**. La configuration **Debug x64** fonctionne également.
4. Compiler la solution avec **Ctrl + Maj + B**, puis lancer le programme avec **Ctrl + F5**.

### En ligne de commande

Depuis la racine du dépôt, exécuter les deux commandes suivantes dans **Developer PowerShell for Visual Studio**.

```powershell
msbuild .\Projet_Pricer_Cpp.sln /p:Configuration=Release /p:Platform=x64 /m /v:minimal
.\x64\Release\Projet_Pricer_Cpp.exe
```

## Lire les résultats des tests

Les 40 vérifications de l’équipe sont dans [main.cpp](Projet_Pricer_Cpp/main.cpp). Elles se lancent automatiquement, sans saisie. Chaque ligne affiche `[OK]` ou `[FAIL]`, la valeur obtenue et la valeur attendue. Si toutes les vérifications passent, le programme renvoie le code 0 et se termine par le message suivant.

```text
0 test(s) en echec.
```

| Vérifications | Nombre | Ce que le programme contrôle |
|---|---:|---|
| Options européennes vanilla | 8 | Payoffs, prix et deltas du call et du put |
| Arbre CRR à deux périodes | 20 | Prix par induction et par somme binomiale, cohérence des deux méthodes, valeur à la racine et appels successifs |
| Exercice anticipé | 8 | Prix du call et du put américains, décisions d’exercice et cas d’égalité |
| Arbre CRR à 150 périodes | 4 | Accord entre l’arbre et la somme binomiale pour les calls et puts vanilla et digitaux |

La console affiche aussi les prix de Black-Scholes, les prix CRR et les estimations de Monte Carlo sur 100 000 trajectoires avec leurs intervalles de confiance à 95 %. Ces estimations servent à la comparaison et ne comptent pas dans les 40 vérifications.

### Tests du cours

Les trois programmes de notation fournis sur DVL possèdent chacun leur propre fonction `main()`. Pour en lancer un dans une copie locale du projet, exclure `Projet_Pricer_Cpp/main.cpp` de la génération, ajouter le fichier du test dans le dossier du projet et dans la solution, puis recompiler. Garder un seul `main()` actif à la fois.

| Programme | Fonctionnalités couvertes |
|---|---|
| Test 1 | Prix et deltas Black-Scholes, deux méthodes CRR, affichage et redimensionnement de l’arbre |
| Test 2 | Monte Carlo sur six options, dont deux asiatiques, jusqu’à une largeur d’intervalle de confiance inférieure ou égale à 0,01 |
| Test 3 | Comparaison des options européennes et américaines sur un arbre à 150 périodes |

## Architecture

Les sources sont regroupées dans [Projet_Pricer_Cpp](Projet_Pricer_Cpp/). La classe abstraite [Option](Projet_Pricer_Cpp/Option.h) contient la maturité et déclare la méthode virtuelle pure `payoff(double)`. Chaque type d’option définit le gain qu’il verse. Le pricer applique ensuite la méthode de calcul adaptée.

| Partie | Classes principales | Rôle |
|---|---|---|
| I · Black-Scholes | `EuropeanVanillaOption`, `CallOption`, `PutOption`, `BlackScholesPricer` | Calculer le prix et le delta d’une option européenne à partir des formules analytiques. |
| II · Cox-Ross-Rubinstein | `BinaryTree<T>`, `CRRPricer`, `EuropeanDigitalOption` | Stocker les valeurs aux nœuds, remonter l’arbre avec `pricer()` et comparer au calcul par somme binomiale avec `pricer(true)` pour les européennes. |
| III · Monte Carlo | `AsianOption`, `MT`, `BlackScholesMCPricer` | Simuler les cours aux dates d’observation. Pour une asiatique, `payoffPath` applique le payoff à la moyenne arithmétique des cours. |
| IV · Options américaines | `AmericanOption`, `AmericanCallOption`, `AmericanPutOption`, `CRRPricer` | Comparer à chaque nœud la valeur d’exercice immédiat et la valeur d’attente. `getExercise(n, i)` donne la décision mémorisée dans un `BinaryTree<bool>`. |

## Organisation du travail

Chaque membre développe sur sa branche personnelle. Les modifications sont intégrées dans `pre-main` par pull request. Après compilation et vérification des résultats, l’équipe fusionne `pre-main` dans `main`, la branche de référence.
