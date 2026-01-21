---

# 📘 README — Projet : **Système anti-incendie sécurisé (Jeu de mémoire)**

---

## 🎮 1. Présentation du projet

Ce projet est un jeu de mémoire inspiré du jeu **“Simon”**, dans lequel le joueur doit valider **3 niveaux d’authentification** afin d’activer un système anti-incendie.
Le système est verrouillé pour des raisons de sécurité et doit être déverrouillé via des séquences lumineuses.

Le jeu utilise :

* **4 LEDs colorées** (codes d’authentification)
* **Joystick** (saisie utilisateur)
* **Écran LCD I2C** (affichage des informations)
* **Mini moteur ventilo / servo** (verrou de sécurité)
* **LED blanche** (système prêt / authentification validée)

---

## 🎯 2. Objectif

L’objectif est de valider **3 niveaux d’authentification** successifs en reproduisant des séquences lumineuses.
Si les 3 niveaux sont validés, le système anti-incendie s’active et le verrou s’ouvre (moteur ventilo/servo).

---

## 🔥 3. Histoire du jeu

Tu es un chercheur dans un laboratoire.
Un appareil expérimental a déclenché un début d’incendie.
Pour des raisons de sécurité, le système anti-incendie est verrouillé.
Tu dois valider **trois authentifications** successives afin d’activer le système et éteindre le feu.

---

## 🧩 4. Composants utilisés

| Composant                           | Rôle                                |
| ----------------------------------- | ----------------------------------- |
| 4 LEDs (vert, jaune, orange, rouge) | Codes d’authentification            |
| LED blanche                         | Indicateur de réussite              |
| Joystick                            | Saisie des codes                    |
| LCD I2C                             | Affichage du niveau, temps, erreurs |
| Mini moteur ventilo / Servo         | Verrou mécanique                    |
| Arduino Uno                         | Contrôle du système                 |

---

## ⚙️ 5. Fonctionnement du jeu

### 🔸 Phase 1 — Démarrage

Le jeu démarre automatiquement et affiche sur l’écran LCD :

* Niveau actuel
* Temps restant
* Nombre d’erreurs
* État du système (LOCK / UNLOCK)

### 🔸 Phase 2 — Sélection du niveau

Le joueur choisit la difficulté :

* **Joystick à gauche** → Niveau **FACILE**
* **Joystick à droite** → Niveau **DIFFICILE**

📌 En mode difficile :

* Le temps de validation est réduit
* La séquence s’affiche plus vite

### 🔸 Phase 3 — Authentification (jeu)

Le système affiche une séquence de LED (ex : Vert → Rouge → Jaune).
Le joueur doit reproduire cette séquence avec le joystick :

* **Haut** = LED verte
* **Bas** = LED jaune
* **Gauche** = LED orange
* **Droite** = LED rouge

Une fois la séquence entrée, le joueur appuie sur le bouton du joystick pour valider.

---

## ✔️ 6. Résultat

### 🔹 Si l’authentification est correcte

* Le niveau est validé
* Le jeu passe au niveau suivant
* Le LCD affiche le nouveau niveau

### 🔹 Si le niveau 3 est validé

* La LED blanche s’allume
* Le mini moteur ventilo / servo s’active
* Le LCD affiche :

```
Système anti-incendie activé
Feu maîtrisé
```

### ❌ Si l’authentification échoue

* Le système reste verrouillé
* Le LCD affiche :

```
Authentification échouée
Réessayez
```

Le joueur dispose de **3 tentatives maximum** au total.
Si les 3 tentatives sont utilisées, le système se verrouille définitivement (LOCK).

---

## 🧠 7. Règles de jeu (résumé)

* 3 niveaux d’authentification
* 3 tentatives au total
* Choix du niveau (facile/difficile)
* Séquence à reproduire via joystick
* Validation avec le bouton du joystick
* Victoire = LED blanche + ouverture du verrou

---

## 📌 8. Schéma de câblage (résumé)

* LED verte → pin 3
* LED jaune → pin 4
* LED orange → pin 5
* LED rouge → pin 6
* LED blanche → pin 7
* Joystick X → A0
* Joystick Y → A1
* Joystick bouton → pin 8
* LCD I2C → SDA (A4) / SCL (A5)
* Servo (verrou) → pin 9

---

## 🧾 9. Conclusion

Ce projet permet de mettre en œuvre plusieurs composants et concepts vus en cours :

* Entrées analogiques (joystick)
* Sorties numériques (LEDs)
* Affichage via I2C (LCD)
* Contrôle d’un moteur (servo)
* Logique de jeu (séquences, validation, timer)

Le système est à la fois **ludique** et **réaliste**, car il simule une procédure de sécurité.

---