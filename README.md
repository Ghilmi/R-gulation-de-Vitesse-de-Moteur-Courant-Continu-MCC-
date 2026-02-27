# 🏎️ Régulation de Vitesse de Moteur à Courant Continu (MCC)

## 📝 Description
[cite_start]Ce projet porte sur la conception et la réalisation d'un système de contrôle en boucle fermée pour maintenir la vitesse d'un moteur à courant continu (MCC) stable, même face à des variations de charge[cite: 60, 78]. [cite_start]Le système utilise un algorithme **PID** implémenté sur **Arduino** pour piloter un **hacheur Buck**[cite: 89, 92].

## 🛠️ Architecture du Système
Le projet s'articule autour de trois axes principaux :
* [cite_start]**Contrôle** : Utilisation d'une carte Arduino Uno pour traiter l'erreur et générer un signal PWM régulé[cite: 89, 173].
* [cite_start]**Puissance** : Conception d'un convertisseur Buck (interrupteur MOSFET IRFBG20, diode de roue libre) pour moduler la tension d'alimentation du moteur[cite: 133, 147, 181].
* [cite_start]**Sécurité & Isolation** : Intégration d'un optocoupleur pour isoler la partie commande de la partie puissance et d'un driver de grille pour l'amplification du signal[cite: 152, 154].


## 📊 Modélisation et Simulation
Avant la réalisation, une étude théorique complète a été menée :
* [cite_start]**Équations Mathématiques** : Modélisation des équations électriques ($U = R \cdot I + L \frac{dI}{dt} + E_c$) et mécaniques ($J \frac{d\omega}{dt} + f\omega = T_m - T_r$)[cite: 125, 126].
* [cite_start]**Fonction de Transfert** : Détermination du modèle $G(s)$ via la transformation de Laplace[cite: 128].
* [cite_start]**Simulation Simulink** : Validation du comportement dynamique et réglage des gains PID (Kp, Ki, Kd)[cite: 192, 193].

## 🚀 Performances Atteintes (Cahier des charges)
* [cite_start]**Précision** : Erreur statique finale quasi nulle[cite: 219].
* [cite_start]**Rapidité** : Temps de réponse stabilisé en moins de 2 secondes[cite: 100, 203].
* [cite_start]**Stabilité** : Dépassement maîtrisé (inférieur à 5%) et élimination des oscillations[cite: 102, 203].

## 🧰 Outils utilisés
* [cite_start]**Logiciels** : MATLAB/Simulink (Simulation), Proteus (Schéma de montage), Arduino IDE[cite: 181, 192, 209].
* [cite_start]**Hardware** : Moteur CC, Arduino Uno, Alimentation stabilisée, MOSFET, Capteurs[cite: 181, 211].

## 🧑🏻 Auteur
[cite_start]**Anass GHILMI** [cite: 53]
* [cite_start]Étudiant en 1ère année cycle ingénieur en Génie Électrique[cite: 40, 41].
* [cite_start]Option : Systèmes Embarqués et Informatique Industrielle[cite: 41].
* [cite_start]FST Béni Mellal[cite: 41].

---
[cite_start]*Projet de Fin d'Études de Licence (Ingénierie Informatique, Électronique et Automatique).* [cite: 49, 51]
