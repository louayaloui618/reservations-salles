#include <stdio.h>
#include <string.h>

/* Une salle : nom, capacite, tarif par heure et equipements */
typedef struct
{
    char nom[30];
    int capacite;
    float tarif;
    char equip[50];
} Salle;

/* Une reservation : client, salle, date, horaires, prix et statut (0 = confirmee, 1 = annulee) */
typedef struct
{
    int id;
    char client[30];
    char salle[30];
    int jour, mois, annee;
    int debut, fin;
    int nb;
    float prix;
    int statut;
} Reservation;

Salle salles[10];
int nbSalles = 0;
Reservation res[99];
int nbRes = 0;

/* Lit data/prix_salles.txt et remplit le tableau des salles au demarrage */
void lireFichierSalles()
{
    FILE *f = fopen("data/prix_salles.txt", "r");
    if (f == NULL)
        return;
    while (nbSalles < 10)
    {
        Salle *s = &salles[nbSalles];
        if (fscanf(f, "%s %d %f %s", s->nom, &s->capacite, &s->tarif, s->equip) != 4)
            break;
        nbSalles++;
    }
    fclose(f);
}

/* Ecrit toutes les salles avec leurs tarifs dans data/prix_salles.txt */
void ecrireFichierSalles()
{
    int i;
    FILE *f = fopen("data/prix_salles.txt", "w");
    if (f == NULL)
    {
        printf("Erreur : fichier tarifs\n");
        return;
    }
    for (i = 0; i < nbSalles; i++)
        fprintf(f, "%s %d %.2f %s\n", salles[i].nom, salles[i].capacite, salles[i].tarif, salles[i].equip);
    fclose(f);
}

/* Lit data/reservations.txt et remplit le tableau des reservations au demarrage */
void lireFichierReservations()

{
    FILE *f = fopen("data/reservations.txt", "r");
    if (f == NULL)
        return;
    while (nbRes < 99)
    {
        Reservation *r = &res[nbRes];
        if (fscanf(f, "%d %s %s %d %d %d %d %d %d %f %d", &r->id, r->client, r->salle,
                   &r->jour, &r->mois, &r->annee, &r->debut, &r->fin, &r->nb, &r->prix, &r->statut) != 11)
            break;
        nbRes++;
    }
    fclose(f);
}

/* Ecrit toutes les reservations dans data/reservations.txt (appelee apres chaque modification) */
void ecrireFichierReservations()

{
    int i;
    FILE *f = fopen("data/reservations.txt", "w");
    if (f == NULL)
    {
        printf("Erreur : fichier reservations\n");
        return;
    }
    for (i = 0; i < nbRes; i++)
        fprintf(f, "%d %s %s %d %d %d %d %d %d %.2f %d\n", res[i].id, res[i].client, res[i].salle,
                res[i].jour, res[i].mois, res[i].annee, res[i].debut, res[i].fin, res[i].nb, res[i].prix, res[i].statut);
    fclose(f);
}

/* Affiche la liste numerotee des salles : capacite, tarif et equipements */
void listerSalles()

{
    int i;
    for (i = 0; i < nbSalles; i++)
        printf("%d. %s | %d personnes | %.2f TND/h | %s\n", i + 1, salles[i].nom,
               salles[i].capacite, salles[i].tarif, salles[i].equip);
}

/* Affiche toutes les reservations avec leur statut (confirmee ou annulee) */
void listerReservations()

{
    int i;
    if (nbRes == 0)
        printf("Aucune reservation\n");
    for (i = 0; i < nbRes; i++)
    {
        printf("#%d | %s | %s | %02d/%02d/%d | %dh-%dh | %d pers. | %.2f TND | ", res[i].id, res[i].client,
               res[i].salle, res[i].jour, res[i].mois, res[i].annee, res[i].debut, res[i].fin, res[i].nb, res[i].prix);
        if (res[i].statut == 0)
            printf("confirmee\n");
        else
            printf("annulee\n");
    }
}

/* Cree une reservation : demande les informations, verifie la disponibilite puis la capacite, calcule le prix et sauvegarde */
void creerReservation()

{
    Reservation r;
    int i, n;
    if (nbRes >= 99)
    {
        printf("Trop de reservations\n");
        return;
    }
    listerSalles();
    printf("Numero de la salle : ");
    scanf("%d", &n);
    if (n < 1 || n > nbSalles)
    {
        printf("Salle inconnue\n");
        return;
    }
    printf("Nom du client (sans espace) : ");
    scanf("%s", r.client);
    printf("Date (jour mois annee, ex : 1 12 2026) : ");
    scanf("%d %d %d", &r.jour, &r.mois, &r.annee);
    printf("Heure de debut et de fin (ex : 9 11) : ");
    scanf("%d %d", &r.debut, &r.fin);
    printf("Nombre de personnes : ");
    scanf("%d", &r.nb);

    if (r.jour < 1 || r.jour > 31 || r.mois < 1 || r.mois > 12)
    {
        printf("Date invalide\n");
        return;
    }
    if (r.debut < 0 || r.fin > 24 || r.debut >= r.fin)
    {
        printf("Horaire invalide\n");
        return;
    }

    /* 1) disponibilite : pas de chevauchement avec une reservation confirmee */
    for (i = 0; i < nbRes; i++)
        if (res[i].statut == 0 && strcmp(res[i].salle, salles[n - 1].nom) == 0 && res[i].jour == r.jour && res[i].mois == r.mois && res[i].annee == r.annee && r.debut < res[i].fin && res[i].debut < r.fin)
        {
            printf("Salle deja reservee sur ce creneau\n");
            return;
        }
    /* 2) capacite */
    if (r.nb < 1 || r.nb > salles[n - 1].capacite)
    {
        printf("Capacite insuffisante\n");
        return;
    }

    r.id = nbRes + 1;
    strcpy(r.salle, salles[n - 1].nom);
    r.prix = salles[n - 1].tarif * (r.fin - r.debut); /* tarif horaire x duree */
    r.statut = 0;
    res[nbRes] = r;
    nbRes++;
    ecrireFichierReservations();
    printf("Reservation %d enregistree. Prix : %.2f TND\n", r.id, r.prix);
}

/* Annule une reservation a partir de son numero (statut = annulee) et sauvegarde */
void annulerReservation()

{
    int i, id;
    printf("Numero de la reservation a annuler : ");
    scanf("%d", &id);
    for (i = 0; i < nbRes; i++)
        if (res[i].id == id)
        {
            res[i].statut = 1;
            ecrireFichierReservations();
            printf("Reservation %d annulee\n", id);
            return;
        }
    printf("Reservation introuvable\n");
}

/* Change le tarif horaire d'une salle et sauvegarde dans data/prix_salles.txt */
void changerTarif()

{
    int n;
    float t;
    listerSalles();
    printf("Numero de la salle : ");
    scanf("%d", &n);
    if (n < 1 || n > nbSalles)
    {
        printf("Salle inconnue\n");
        return;
    }
    printf("Nouveau tarif horaire : ");
    scanf("%f", &t);
    salles[n - 1].tarif = t;
    ecrireFichierSalles();
    printf("Tarif modifie\n");
}

/* Cree un fichier facture (data/facture_XX.txt) pour une reservation confirmee */
void creerFacture()

{
    int i, id;
    char nom[] = "data/facture_00.txt";
    printf("Numero de la reservation : ");
    scanf("%d", &id);
    for (i = 0; i < nbRes; i++)
        if (res[i].id == id && res[i].statut == 0)
        {
            nom[13] = '0' + id / 10;
            nom[14] = '0' + id % 10;
            FILE *f = fopen(nom, "w");
            if (f == NULL)
            {
                printf("Erreur fichier\n");
                return;
            }
            fprintf(f, "FACTURE %d\nClient  : %s\nSalle   : %s\nDate    : %02d/%02d/%d\n",
                    id, res[i].client, res[i].salle, res[i].jour, res[i].mois, res[i].annee);
            fprintf(f, "Duree   : %d h\nMontant : %.2f TND\n", res[i].fin - res[i].debut, res[i].prix);
            fclose(f);
            printf("Facture enregistree dans %s\n", nom);
            return;
        }
    printf("Reservation introuvable ou annulee\n");
}

/* Affiche le chiffre d'affaires par salle, les reservations par mois et le classement des salles */
void afficherStatistiques()

{
    int i, j, t, nbPar[10], ordre[10], parMois[13] = {0};
    float ca;

    printf("\n--- Chiffre d'affaires par salle ---\n");
    for (i = 0; i < nbSalles; i++)
    {
        ca = 0;
        nbPar[i] = 0;
        ordre[i] = i;
        for (j = 0; j < nbRes; j++)
            if (res[j].statut == 0 && strcmp(res[j].salle, salles[i].nom) == 0)
            {
                ca = ca + res[j].prix;
                nbPar[i]++;
            }
        printf("%s : %.2f TND\n", salles[i].nom, ca);
    }

    printf("\n--- Reservations par mois ---\n");
    for (j = 0; j < nbRes; j++)
        if (res[j].statut == 0)
            parMois[res[j].mois]++;
    for (i = 1; i <= 12; i++)
        if (parMois[i] > 0)
            printf("Mois %d : %d reservation(s)\n", i, parMois[i]);
    for (i = 0; i < nbSalles - 1; i++)
        for (j = 0; j < nbSalles - 1 - i; j++)
            if (nbPar[ordre[j]] < nbPar[ordre[j + 1]])
            {
                t = ordre[j];
                ordre[j] = ordre[j + 1];
                ordre[j + 1] = t;
            }
    printf("\n--- Salles les plus populaires ---\n");
    for (i = 0; i < nbSalles; i++)
        printf("%d. %s (%d reservation(s))\n", i + 1, salles[ordre[i]].nom, nbPar[ordre[i]]);
}

/* Charge les donnees, puis affiche le menu en boucle jusqu'a ce que l'utilisateur tape 0 */
int main()

{
    int choix;
    lireFichierSalles();
    lireFichierReservations();
    if (nbSalles == 0)
    {
        printf("Erreur : data/prix_salles.txt introuvable (lancer depuis le dossier du projet)\n");
        return 1;
    }
    do
    {
        printf("\n****** GESTION DES RESERVATIONS *****\n");
        printf("1- Voir les salles\n2- Nouvelle reservation\n3- Voir les reservations\n");
        printf("4- Annuler une reservation\n5- Generer une facture\n6- Statistiques\n");
        printf("7- Modifier le tarif d'une salle\n0- Quitter\nChoix : ");
        if (scanf("%d", &choix) != 1)
            return 0;
        switch (choix)
        {
        case 1:
            listerSalles();
            break;
        case 2:
            creerReservation();
            break;
        case 3:
            listerReservations();
            break;
        case 4:
            annulerReservation();
            break;
        case 5:
            creerFacture();
            break;
        case 6:
            afficherStatistiques();
            break;
        case 7:
            changerTarif();
            break;
        case 0:
            break;
        default:
            printf("Choix invalide\n");
        }
    } while (choix != 0);
    return 0;
}
