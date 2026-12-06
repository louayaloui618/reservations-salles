# Système de Gestion de Réservations

Logiciel en C pour gérer les réservations de salles de réunion avec facturation automatique.

Projet ENSI — Réalisé par : Louay Aloui et Yassine Cherif

## Compilation et exécution

Depuis le dossier du projet :

```
gcc main.c -o programme
./programme
```

## Menu

```
1- Voir les salles
2- Nouvelle réservation
3- Voir les réservations
4- Annuler une réservation
5- Générer une facture
6- Statistiques
7- Modifier le tarif d'une salle
0- Quitter
```

## Tâches réalisées

| Tâche                | Réalisation                                                                                                                   |
| -------------------- | ----------------------------------------------------------------------------------------------------------------------------- |
| 1. Modèle de données | `struct Salle` et `struct Reservation`                                                                                        |
| 2. Réservation       | Vérification de la disponibilité (pas de chevauchement), puis de la capacité ; prix = tarif horaire × durée                   |
| 3. Tarifs            | Tarif propre à chaque salle, lu dans `data/prix_salles.txt` ; l'option 7 modifie un tarif et le sauvegarde                    |
| 4. Factures          | Une facture par réservation : `data/facture_01.txt`, `data/facture_02.txt`, ...                                               |
| 5. Statistiques      | Chiffre d'affaires par salle, réservations par mois, salles classées par popularité                                           |
| 6. Persistance       | Chargement de `data/reservations.txt` au démarrage ; sauvegarde automatique après chaque modification                         |
| Tâche ajoutée        | **Annulation d'une réservation** : le créneau est libéré, la réservation n'est plus comptée dans les statistiques ni facturée |

## Remarques d'utilisation

- Le nom du client s'écrit sans espace (ex. `Ali_Ben`).
- La date se saisit `jour mois année` (ex. `1 12 2026`).
- Les heures sont des heures entières, début puis fin (ex. `9 11`).
- Les statistiques par mois regroupent les réservations par numéro de mois.
- Les annulations ne suppriment rien : la réservation reste dans le fichier avec le statut « annulée ».

## Fichiers

```
main.c                 programme complet
data/prix_salles.txt        nom capacité tarif_horaire équipements
data/reservations.txt  créé automatiquement
data/facture_XX.txt    créés à la demande
```
