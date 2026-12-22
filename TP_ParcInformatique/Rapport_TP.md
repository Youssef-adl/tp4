# Rapport TP 4 - Systeme de gestion d'un parc informatique (C++)

**Module :** Programmation C avancee et complexite - CI 1
**Langage :** C++17
**Projet :** `TP_ParcInformatique/`

---

## Sommaire

1. [Partie 1 - Analyse et modelisation](#partie-1)
2. [Partie 2 - Classes, encapsulation](#partie-2)
3. [Partie 3 - Constructeurs, destructeurs, cycle de vie](#partie-3)
4. [Partie 4 - Heritage](#partie-4)
5. [Partie 5 - Polymorphisme et gestionnaire](#partie-5)
6. [Partie 6 - Tests, complexite, synthese](#partie-6)
7. [Compilation et execution](#compilation)

---

<a id="partie-1"></a>
## Partie 1 - Analyse du probleme et modelisation

### 1.1.a) Representation des equipements en C modulaire

Deux strategies classiques existent en C :

1. **Une structure unique avec un champ `type` et une `union`** :

   ```c
   typedef enum { POSTE, SERVEUR, RESEAU } TypeEquipement;

   typedef struct {
       TypeEquipement type;
       int id;
       char numeroSerie[32];
       double prixAchat;
       Etat etat;
       union {
           struct { char os[32]; int ramGo; char utilisateur[64]; } poste;
           struct { int nbCoeurs; double stockageTo; bool virtualise; } serveur;
           struct { int nbPorts; double debitGbps; char ip[16]; } reseau;
       } specificites;
   } Equipement;
   ```

2. **Des structures distinctes** (`PosteTravail`, `Serveur`, `EquipementReseau`)
   reliees par un champ commun ou par un pointeur `void*`.

**Problemes :**

- **Securite memoire** : rien n'empeche de lire `e->specificites.serveur` alors
  que `type == POSTE` ; l'union ne conserve pas le membre actif. En pratique, tout
  depend d'une discipline humaine (`switch (type)`) que le compilateur ne
  verifie pas. Avec `void*`, on perd le typage et on multiplie les casts risqués.
- **Lisibilite** : un seul `struct` « fourre-tout », des champs qui n'ont de sens
  que pour une categorie, des fonctions qui commencent toutes par un `switch`.
- **Maintenance** : chaque nouveau type oblige a revoir toutes les unions et tous
  les `switch` ; le moindre oubli est un bug silencieux (voire un comportement
  indefini).
- **Pas d'invariants** : les champs sont publics, n'importe quel code peut
  mettre `prixAchat = -10` ou `etat = EN_SERVICE` sur un equipement reforme.

### 1.1.b) Calcul du cout de maintenance en C

```c
double cout_maintenance(const Equipement *e) {
    if (e->etat == HORS_SERVICE) return 0.0;
    switch (e->type) {
        case POSTE:  return 0.05 * e->prixAchat + (e->spec.poste.ramGo > 32 ? 25 : 0);
        case SERVEUR:return 0.10 * e->prixAchat + 15 * max(0, e->spec.serveur.nbCoeurs - 16);
        case RESEAU: return 0.07 * e->prixAchat + (e->spec.reseau.debitGbps >= 10 ? 5 * e->spec.reseau.nbPorts : 0);
    }
}
```

**Ajout d'un quatrieme type (Onduleur)** : il faut modifier la structure (union),
l'enumeration **et** la fonction de calcul (nouveau `case`), donc recompiler tout
le code qui depend de ces fichiers. Toutes les autres fonctions aiguillees
(`afficher`, `serialiser`, `sauvegarder`...) doivent aussi etre modifiees. C'est
l'inverse du principe Ouvert/Ferme : le code ferme a l'extension. Et si un
`switch` n'a pas de `default`, l'oubli d'un cas renvoie une valeur indefinie
sans aucun avertissement garanti.

### 1.1.c) Apport de l'encapsulation C++ pour la regle « HORS_SERVICE definitif »

En C, `e->etat = EN_SERVICE;` est legal partout : la regle metier n'existe que
dans la documentation et la bonne volonte des programmeurs.

En C++ :

- `etat` est **prive** : il n'est plus accessible en dehors de la classe ;
- le seul moyen de le modifier est `changerEtat(...)`, **point unique** de la
  regle metier, qui leve `std::logic_error` si l'equipement est deja
  `HORS_SERVICE` ;
- l'invariant est garanti par construction pour tout code client, y compris le
  code ecrit dans 5 ans par quelqu'un d'autre ;
- les accesseurs `getEtat()` etant `const`, ils ne peuvent pas modifier l'objet
  par accident.

### 1.2. Identification des classes et responsabilites

| Classe | Role | Attributs specifiques | Methodes principales |
|---|---|---|---|
| `Equipement` (abstraite) | Facteur commun a tout le parc : identite, cout d'achat, etat, cycle de vie | `id`, `numeroSerie`, `marque`, `modele`, `anneeAcquisition`, `prixAchat`, `etat`, `prochainId` (static), `nbEquipementsActifs` (static) | accesseurs/mutateurs, `changerEtat`, `afficherInfos` (virtual), `calculerCoutMaintenance` (pure), `getCategorie` (pure), destructeur virtuel |
| `PosteTravail` | Ordinateur fixe/portable affecte a un utilisateur | `os`, `ramGo`, `utilisateur` | `affecterUtilisateur`, `calculerCoutMaintenance`, `afficherInfos`, `getCategorie` |
| `Serveur` | Machine d'hebergement / calcul | `nbCoeurs`, `stockageTo`, `estVirtualise` | idem |
| `EquipementReseau` | Commutateur, routeur, borne... | `nbPorts`, `debitGbps`, `adresseIP` | idem |
| `ParcInformatique` | Gestionnaire central, proprietaire des equipements | `std::vector<std::unique_ptr<Equipement>>` | ajout, recherches, suppression, inventaire, filtres, totaux |
| `EtatEquipement` (enum class) | Etats possibles | - | `etatToString()` |

Attributs **communs** : tout ce qui est dans `Equipement`.
Attributs **specifiques** : ceux des classes derivees.

### 1.3. Schema d'architecture

Le diagramme de classes ASCII est fourni dans `conception.txt` (hierarchie
d'heritage public `Equipement` -> trois categories, et composition
`ParcInformatique` -> `vector<unique_ptr<Equipement>>`).

---

<a id="partie-2"></a>
## Partie 2 - Classes, attributs, methodes et encapsulation

### 2.1. `EtatEquipement` et `etatToString`

`enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };`
puis une fonction `etatToString` qui renvoie `"En service"`, `"En maintenance"`
ou `"Hors service"`.

### 2.2. Choix d'implementation

- **Attributs prives** dans `Equipement` (voir 4.4 pour la justification), avec
  des accesseurs **tous `const`** : un getter ne modifie pas l'objet, il doit donc
  etre `const` pour pouvoir etre appele sur un objet constant et pour documenter
  son contrat.
- **Mutateurs valides** : `setPrixAchat` (`std::invalid_argument` si <= 0),
  `setNumeroSerie` (refus d'une chaine vide), `setAnneeAcquisition` (>= 1990).
- **`changerEtat`** : si l'etat courant est `HORS_SERVICE`, toute tentative leve
  `std::logic_error` (documente dans le code). Un changement vers le meme etat
  est sans effet.
- **`afficherInfos() const`** affiche la fiche commune et le cout de maintenance
  (appel virtuel), chaque classe derivee ajoutant ses details.

### 2.3. Pourquoi pas de `setId(int)` public ?

L'`id` fait partie de l'**invariant de classe** : il est unique, genere
automatiquement, et jamais reutilise. Un mutateur public permettrait de creer
deux equipements avec le meme identifiant (ou un identifiant negatif), ce qui
casserait les recherches par id et la coherence de `prochainId`. L'identite d'un
objet ne doit pas etre modifiable : on la protege en la rendant non modifiable de
l'exterieur.

---

<a id="partie-3"></a>
## Partie 3 - Constructeurs, destructeurs et gestion des objets

### 3.1 - 3.3. Mise en oeuvre

- `prochainId` commence a 1 : chaque construction (parametree ou copie) fait
  `id(prochainId++)`. Un id consomme par un objet detruit n'est jamais reutilise.
- `nbEquipementsActifs` est incremente dans les deux constructeurs et decremente
  dans le destructeur virtuel `~Equipement()`.
- Le constructeur parametre utilise **une liste d'initialisation** et valide :
  numero de serie non vide, prix > 0, annee >= 1990.
- Le **constructeur de copie** attribue un nouvel id a la copie : deux objets
  distincts ne partagent jamais le meme id (verifie dans la trace :
  `id original=8, id copie=9`).
- Le destructeur decremente le compteur ; aucune trace n'est imprimee par le
  destructeur lui-meme, c'est `main` qui affiche le compteur avant, pendant et
  apres le bloc (`Avant le bloc : 5`, `Dans le bloc : 8`, `Apres le bloc : 5`).

### 3.4. Liste d'initialisation vs affectation dans le corps

Dans la liste d'initialisation, l'attribut est **construit directement** avec sa
valeur. Dans le corps `{ ... }`, l'attribut est d'abord **construit par defaut**
puis **affecte** : deux operations au lieu d'une, et un objet temporaire
eventuel.

La liste est **strictement obligatoire** dans au moins ces cas :

1. **Membre `const` ou reference** (`const int x;`, `int& r;`) : ils doivent etre
   initialises a la construction, on ne peut pas les affecter.
2. **Classe sans constructeur par defaut** (ex. `Equipement` dont le
   constructeur exige un numero de serie, ou `std::unique_ptr` - non copiable) :
   il faut appeler explicitement le bon constructeur.
3. Aussi : **initialisation de la classe de base** et ordre d'initialisation
   maitrise (la liste impose l'ordre de declaration).

---

<a id="partie-4"></a>
## Partie 4 - Relations entre classes et heritage

### 4.1 - 4.3. Mise en oeuvre

- Trois classes derivees publiquement de `Equipement`, chacune dans ses fichiers
  `.h`/`.cpp`, avec validation de leurs attributs (RAM > 0, coeurs > 0,
  stockage > 0, ports > 0, debit > 0).
- Chaque constructeur derive appelle explicitement `Equipement(...)` dans sa
  liste d'initialisation.
- `afficherInfos()` est redefinie avec `override` et commence par
  `Equipement::afficherInfos()`.
- `calculerCoutMaintenance()` applique exactement les formules du cahier des
  charges :
  - Poste : 5 % du prix + 25 si RAM > 32 Go ;
  - Serveur : 10 % + 15 par coeur au-dela de 16 ;
  - Reseau : 7 % + 5 par port si debit >= 10 Gbps ;
  - et **0 si l'etat est `HORS_SERVICE`** (teste en premier, donc aucune
    majoration n'est ajoutee).

### 4.4. Role de `protected` et preference pour `private`

`protected` rend un membre accessible a la classe **et** a toutes ses classes
derivees (mais pas a l'exterieur). C'est utile pour des methodes/attributs
conçus comme un contrat d'extension.

Cependant, un attribut `protected` est directement modifiable par n'importe
quelle classe derivee, presente ou future : elle peut contourner les validations
(ex. mettre `etat = EN_SERVICE` sans passer par `changerEtat`). Garder les
attributs `private` et exposer des accesseurs (`const` publics, ou `protected`
si seules les classes derivees en ont besoin) :
- preserve les invariants (un seul point de modification validee) ;
- decouple les classes derivees de la representation interne (on peut changer
  un type de stockage sans casser les derivees) ;
- laisse la classe mere maitriser son etat, ce qui est exactement le but de
  l'encapsulation.

---

<a id="partie-5"></a>
## Partie 5 - Polymorphisme, classes abstraites et gestionnaire

### 5.1. Transformation en classe abstraite

`calculerCoutMaintenance()` et `getCategorie()` sont virtuelles pures ;
`afficherInfos()` est `virtual` ; `override` est utilise dans les trois classes
derivees ; le destructeur est `virtual Equipement();`.

### 5.2. Que se passe-t-il sans destructeur virtuel ?

Si `~Equipement()` n'est pas virtuel et que l'on fait `delete basePtr;` sur un
`Serveur` alloue dynamiquement via `Equipement*`, seul le destructeur
`~Equipement()` est appele : la partie `Serveur` (ses `std::string`, etc.)
n'est **jamais detruite**, ce qui fuit la memoire. Pire, c'est un
**comportement indefini** (UB) en C++ : le programme peut planter, corrompre la
memoire du gestionnaire d'allocation, ou sembler fonctionner. Le destructeur
virtuel garantit que c'est bien `~Serveur()` puis `~Equipement()` qui sont
executes.

### 5.3. `ParcInformatique`

Conteneur `std::vector<std::unique_ptr<Equipement>>` : le parc est **proprietaire**
de ses equipements, la copie est impossible (`unique_ptr` n'est pas copiable), la
liberation est automatique. Toutes les methodes demandees sont implementees :
`ajouterEquipement` (refus des doublons de numero de serie et des `nullptr`),
`rechercherParId`, `rechercherParNumeroSerie` (pointeurs bruts non proprietaires,
`nullptr` si absent), `supprimerEquipement`, `afficherInventaire`,
`afficherParEtat`, `calculerCoutTotalAcquisition`, `calculerCoutTotalMaintenance`.

### 5.4. Extensibilite : ajout d'Imprimantes Reseau

**Aucune modification de `ParcInformatique` n'est necessaire.** Il suffit de :

1. creer `ImprimanteReseau.h/.cpp` heritant de `Equipement` ;
2. l'enregistrer avec `parc.ajouterEquipement(std::make_unique<ImprimanteReseau>(...))`.

Le parc manipule uniquement des `unique_ptr<Equipement>` et appelle des methodes
virtuelles : le nouveau type est pris en charge automatiquement par
l'inventaire, les totaux et les filtres. C'est l'application du **principe
Ouvert/Ferme** : ouvert a l'extension, ferme a la modification.

---

<a id="partie-6"></a>
## Partie 6 - Tests, complexite et synthese

### 6.1. Scenario de test

`main.cpp` execute un scenario complet : 6 equipements varies, rejet d'un
doublon, affectation d'utilisateur apres recherche par id, passage d'un serveur
en maintenance, mise hors service d'un equipement reseau (maintenance = 0),
tentative refusee de remise en service, inventaire complet, inventaire filtre
`EN_SERVICE`, recapitulatif financier, suppression et verification des
statistiques, demonstration du cycle de vie et du constructeur de copie. La
trace complete est dans `trace_execution.txt`.

### 6.2.a) Complexites avec `std::vector` (pire cas, n equipements)

| Operation | Complexite | Explication |
|---|---|---|
| `ajouterEquipement` | **O(n)** | verification d'unicite du numero de serie (parcours) + `push_back` amorti O(1) |
| `rechercherParId` | **O(n)** | parcours lineaire |
| `supprimerEquipement` | **O(n)** | recherche O(n) + `erase` qui decale les elements suivants O(n) |
| `calculerCoutTotalMaintenance` | **O(n)** | un appel virtuel O(1) par equipement |

### 6.2.b) n = 500 000 et recherche tres frequente

Avec `std::vector`, chaque recherche coute O(n) (~500 000 comparaisons). Je
recommande `std::unordered_map<int, std::unique_ptr<Equipement>>` (table de
hachage) : la recherche par id devient **O(1) en moyenne** (O(n) dans le pire
cas theorique avec de mauvaises collisions). `std::map<int, ...>` (arbre binaire
equilibre) donnerait O(log n) garanti (~19 comparaisons pour 500 000), ce qui est
aussi acceptable ; `unordered_map` est prefere pour la recherche pure, `map`
si l'on veut un parcours ordonne par id.

### 6.2.c) Appel virtuel vs parcours

Deux natures differentes :

- Un **appel de methode virtuelle** a un cout mecanique constant : lecture du
  pointeur de vtable puis saut indirect, soit **O(1)** quel que soit n. C'est un
  surcout fixe (quelques nanosecondes) lie a la resolution dynamique.
- Le **parcours du parc** est algorithmique : il depend du nombre d'objets,
  **O(n)**. Meme avec des appels O(1), n appels coutent O(n).

En resume : le cout unitaire d'un appel polymorphe ne depend pas de la taille du
parc, mais la boucle qui l'appelle n fois est lineaire.

### 6.3. Synthese comparative C modulaire vs C++ oriente objet

En C modulaire, les donnees sont passives et les traitements separes : tout
repose sur des `struct`, des fonctions libres et une discipline humaine pour
savoir quel champ est valide. En C++, donnees et comportements forment un tout
coherent : l'encapsulation empeche de violer les invariants, et l'heritage
factorise ce qui est commun. Sur la securite des donnees, le C++ est nettement
meilleur : les etats invalides deviennent difficiles a produire, alors qu'en C
un simple `e->etat = ...` les casse. Sur la lisibilite, le C++ regroupe la
logique par entite (`PosteTravail::calculerCoutMaintenance`) au lieu de
disperser des `switch` sur un type ; le code se lit comme le domaine metier.
Sur la gestion memoire, le C impose `malloc/free` et des destructeurs manuels
(risques de fuites et de doubles liberations) ; le C++ avec `unique_ptr`, le RAII
et les destructeurs virtuels rend la liberation automatique et correcte, meme en
cas d'exception. Sur l'evolution enfin, ajouter une ImprimanteReseau ne demande
en C++ qu'une nouvelle classe fille, sans toucher au gestionnaire (Ouvert/Ferme),
alors qu'en C il faut modifier la structure, l'enumeration et toutes les
fonctions aiguillees. Le C garde l'avantage de la simplicite et de la
predicibilite (pas de vtable, pas d'exceptions), mais des que le systeme grandit
en types et en regles metier, l'architecture objet en C++ s'avere plus sure,
plus lisible et beaucoup plus facile a faire evoluer.

---

<a id="compilation"></a>
## Compilation et execution

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o gestion_parc
./gestion_parc
# ou : mingw32-make && ./gestion_parc.exe
```

Compile **sans erreur ni avertissement** avec `-Wall -Wextra -Wpedantic`
(verifie sur ce poste avec g++ / MinGW-W64).
