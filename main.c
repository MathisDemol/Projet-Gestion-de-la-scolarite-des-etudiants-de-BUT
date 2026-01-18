
#include < assert.h >
#include < stdio.h >
#include < math.h >
#pragma warning ( disable : 4996 6031 6262 4013)
//---------------------------------------------------Constante globale---------------------------------------------------
enum {
	MAX_ETUDIANTS = 100,
	NB_UE = 6,
	NB_SEMESTRES = 6,
	MAX_NOM = 31
};
//               limite des note - quand il y a pas de note - moyen de validation - note minimal a avoir
const float NOTE_MIN = 0.f, NOTE_MAX = 20.f, PAS_NOTE = -1.f, MOY_NOTE =10.f, SEUIL_PASSAGE = 8.f;

//---------------------------------------------------Structure---------------------------------------------------
//Structure d'un semestre avec 6 notes
typedef struct {
	float note[NB_UE];	
} Semestre;
//Structure d'un étudiant
typedef struct {
	char prenom[MAX_NOM];
	char nom[MAX_NOM];
	Semestre bulletin[NB_SEMESTRES]; //tableau de semestre
	int semestre_en_cours;	//permet de savoir à quel semestre l'etudiant est
	int statu;				// Statut : 0=en cours, 1=démission, 2=défaillance, 3=ajourné, 4=diplômé
} Etudiant;
//Structure de la promotion
typedef struct {
	int nbEtudiants;					//nombre d'etudiant inscrit dans la promo
	Etudiant etudiants[MAX_ETUDIANTS]; //tableau etudiant
} Promotion;
//---------------------------------------------------Fonction---------------------------------------------------
//initialise les valeur d'un etudiant. Prend en paramètre une promotion, un Nom et un Prenom
void initialisation(Etudiant *Etu,char Nom[],char Prenom[]) {
	strcpy(Etu->nom, Nom);
	strcpy(Etu->prenom, Prenom);
	Etu->semestre_en_cours = 1; //les etuiants commence obligatoirement au premier semestre
	Etu->statu = 0; //0 = en cours
	for (int i = 0; i < NB_SEMESTRES; ++i) {
		for (int y = 0; y < NB_UE; ++y) {
			Etu->bulletin[i].note[y] = PAS_NOTE;
		}
	}
}
//crée un etudiant avec un Prenom Nom unique et l'ajoute à la promo. Prend la promo en paramètre
void inscription(Promotion *promo) {
	char prenom[MAX_NOM];
	char nom[MAX_NOM];
	scanf("%s", prenom);
	scanf("%s", nom);
	//Vérification pour savoir s'il y a aucun etudiant avec les même prenom nom
	for (int i = 0; i < promo->nbEtudiants; ++i) {
		if (strcmp(promo->etudiants[i].prenom, prenom) == 0 && strcmp(promo->etudiants[i].nom, nom) == 0){
			printf("Nom incorrect\n");
			return;
		}
	}
	Etudiant Etu;//création de l'etudiant
	initialisation(&Etu,nom,prenom);
	promo->etudiants[promo->nbEtudiants] = Etu;//ajout de l'etudiant à la promo
	printf("Inscription enregistree (%d)\n", ++promo->nbEtudiants); //incrémentation du nombre d'étudiant de la promo
}
//affichage du statut de l'etudiant : statut compris entre 0 et 4
void etat(const int *nb) {
	assert(*nb >= 0 && *nb <= 4);
	switch (*nb)
	{
	case 0:
		printf(" en cours\n");
		break;
	case 1:
		printf(" demission\n");
		break;
	case 2:
		printf(" defaillance\n");
		break;
	case 3:
		printf(" ajourne\n");
		break;
	default:
		printf(" diplome\n");
		break;
	}
}
//affiche les moyen pour chaque année : numero etudiant valide et semestre entre 0 et 5
void affiche_annee(const Promotion* promo, const int no_etu, const int semestre) {
	assert(semestre >= 0 && semestre <= 5);
	assert(no_etu < promo->nbEtudiants);
	//condition pour enlever les semestre qui ne sont pas juste avant une fin d'année ou les semestre qui ont pas passer l'année
	if (semestre % 2 == 0 || (semestre % 2 == 1 && semestre+1 == promo->etudiants[no_etu].semestre_en_cours && promo->etudiants[no_etu].statu != 4 && promo->etudiants[no_etu].statu != 3))
		return;
	else
	{
		printf("\nB%d - ", (semestre+1)/2);
		for (int y = 0; y < NB_UE; ++y) {
			float moy= (promo->etudiants[no_etu].bulletin[semestre].note[y] + promo->etudiants[no_etu].bulletin[semestre-1].note[y]) /2;
			//condition qui garde les année qui n'ont pas d'année validé après
			if (promo->etudiants[no_etu].semestre_en_cours < 5 && promo->etudiants[no_etu].statu!=3 || (promo->etudiants[no_etu].semestre_en_cours == 6 && semestre == 5 || promo->etudiants[no_etu].semestre_en_cours >= 5 && semestre > 1 && promo->etudiants[no_etu].statu == 1 || promo->etudiants[no_etu].semestre_en_cours >= 5 && semestre > 1 && promo->etudiants[no_etu].statu == 2)|| promo->etudiants[no_etu].semestre_en_cours ==6 && semestre == 3 && promo->etudiants[no_etu].statu == 0)
				printf("%.1f (%s) -", floorf(moy * 10.f) / 10.f, moy >= MOY_NOTE ? "ADM" : moy >= SEUIL_PASSAGE ? "AJ": "AJB");
			else {
				//que des année qui ont au moins une année validé après
				float moy2 = (promo->etudiants[no_etu].bulletin[semestre + 2].note[y] + promo->etudiants[no_etu].bulletin[semestre + 1].note[y]) / 2;
				printf("%.1f (%s) -", floorf(moy * 10.f) / 10.f, moy >= MOY_NOTE ? "ADM" : moy2 >= MOY_NOTE ? "ADS" : moy >= SEUIL_PASSAGE ? "AJ" : "AJB");
			}
			//permet d'enlever l'espace en fin de ligne
			if (y != NB_UE - 1)
				printf(" ");
		}
	}
}
//renvoie le type de la note. Prend en paramètre une promo, un numéro d'etudiant, un semestre et une ue : numero etudiant valide, semestre entre 0 et 5 et ue entre 0 et 5
char* affiche_type(const Promotion* promo, const int no_etu, const int semestre, const int ue) {
	assert(semestre >= 0 && semestre <= 5 );
	assert(no_etu < promo->nbEtudiants);
	assert(ue >=0 && ue <= 5);
	if (promo->etudiants[no_etu].bulletin[semestre].note[ue] >= MOY_NOTE) //si note >= 10 forcément admis
		return "ADM";
	float moy;
	//codition qui permet de garder les semestre peuvent par etre compensé
	if (( promo->etudiants[no_etu].semestre_en_cours <= 2 && promo->etudiants[no_etu].statu != 3) || (((semestre + 1) / 2 + (semestre + 1) % 2 == promo->etudiants[no_etu].semestre_en_cours / 2 + promo->etudiants[no_etu].semestre_en_cours % 2) && promo->etudiants[no_etu].statu != 4 && promo->etudiants[no_etu].statu != 3))
		return "AJ";
	//calcule de moyenne de l'année pour chaque semestre de départ
	else if (semestre % 2 == 0)
		moy = (promo->etudiants[no_etu].bulletin[semestre].note[ue] + promo->etudiants[no_etu].bulletin[semestre + 1].note[ue]) / 2;
	else
		moy = (promo->etudiants[no_etu].bulletin[semestre].note[ue] + promo->etudiants[no_etu].bulletin[semestre - 1].note[ue]) / 2;
	if (moy >= MOY_NOTE)
		return "ADC";
	//premette de gerer les cas ou le semestre peut etre validé grace à la validation de l'année d'après
	else if ((promo->etudiants[no_etu].semestre_en_cours == 6 && semestre < 2) ||(promo->etudiants[no_etu].semestre_en_cours == 6 && semestre < 4 && (promo->etudiants[no_etu].statu == 4 || promo->etudiants[no_etu].statu == 3)) || (semestre < 2 && (promo->etudiants[no_etu].semestre_en_cours == 5 || (promo->etudiants[no_etu].semestre_en_cours == 4 && promo->etudiants[no_etu].statu == 3)))) {
		if (semestre == 0 || semestre == 2)
			moy = (promo->etudiants[no_etu].bulletin[semestre+2].note[ue] + promo->etudiants[no_etu].bulletin[semestre + 3].note[ue]) / 2;
		else
			moy = (promo->etudiants[no_etu].bulletin[semestre+2].note[ue] + promo->etudiants[no_etu].bulletin[semestre + 1].note[ue]) / 2;
		return moy >= MOY_NOTE ?"ADS": "AJ";
	}
	return "AJ";

}
//affiche les notes pour chaque semestre : numéro étudiant correcte
void affiche_Semestres(const Promotion *promo, const int no_etu) {
	assert(no_etu < promo->nbEtudiants);
	for (int i = 0; i < promo->etudiants[no_etu].semestre_en_cours; ++i) {
		if (i != 0)
			printf("\n");
		printf("S%d - ", i+1);
		for (int y = 0; y < NB_UE; ++y) {
			//gère le cas des notes non entrée
			if (promo->etudiants[no_etu].bulletin[i].note[y] == -1)
				printf("* (*) -");
			else
				printf("%.1f (%s) -", floorf(promo->etudiants[no_etu].bulletin[i].note[y] * 10.f) / 10.f, affiche_type(promo, no_etu, i,y));
			//permette de d'enlever l'espace en fin de ligne
			if (y != NB_UE - 1)
				printf(" ");
		}
		affiche_annee(promo, no_etu, i);
	}
	etat(&(promo->etudiants[no_etu].statu));
}
//renvoie 1 si il y a un problème sur le numéro étudiant et 0 si tout est bon. 
// Prend en paramètre la promotion, numéro étudiant et le choix qui est soit 0 pour faire une verification de l'identifiant et 1 pour faire en plus une verification du statut
int verif_etu(const Promotion *promo,const int no_etu, const int choix) {
	assert(choix == 0 || choix == 1);
	if (no_etu > promo->nbEtudiants || no_etu == 0) {
		printf("Identifiant incorrect\n");
		return 1;
	}
	else if (promo->etudiants[no_etu - 1].statu != 0 && choix == 1) {
		printf("Etudiant hors formation\n");
		return 1;
	}
	return 0;
}
//affiche les note obtenue par un etudiant
void cursus(Promotion *promo) {
	int no_etu;
	scanf("%d", &no_etu);
	if (verif_etu(promo,no_etu, 0) == 1) { //verification du numéro etudiant
		return;
	}
	printf("%d %s %s\n", no_etu--, promo->etudiants[no_etu].prenom, promo->etudiants[no_etu].nom);
	affiche_Semestres(promo,no_etu);
			
}
//ajout de note pour un etudiant
void note(Promotion *promo) {
	int no_etu;
	scanf("%d", &no_etu);
	if (verif_etu(promo, no_etu, 1) == 1) { //verification du numéro d'étudiant
		return;
	}
	int ue;
	scanf("%d", &ue);
	if (ue > NB_UE) {                      //verification de l'ue
		printf("UE incorrecte\n");
		return;
	}
	float note;
	scanf("%f", &note);
	if (note > 20 || note < 0) {           //verification de la note
		printf("Note incorrecte\n");
		return;
	}
	promo->etudiants[no_etu - 1].bulletin[promo->etudiants[no_etu - 1].semestre_en_cours-1].note[ue-1] = note;
	printf("Note enregistree\n");
}
//fait demissionner un etudiant
void demission(Promotion *promo) {
	int no_etu;
	scanf("%d", &no_etu);
	if (verif_etu(promo, no_etu, 1) == 1) //verification du numéro d'étudiant
		return;
	promo->etudiants[no_etu - 1].statu = 1; //changement du statut pour 1 = demision
	printf("Demission enregistree\n");
}
//fait mettre un etudiant en defaillance
void defaillance(Promotion *promo) {
	int no_etu;
	scanf("%d", &no_etu);
	if (verif_etu(promo, no_etu, 1) == 1) //verification du numéro d'étudiant
		return;
	promo->etudiants[no_etu - 1].statu = 2;  //changement du statut pour 2 = défaillance 
	printf("Defaillance enregistree\n");
}
//affiche le numero, le prenom, nom et le satut pour chaque etudiant de la promo
void etudiant(Promotion *promo) {
	for (int i = 0; i < promo->nbEtudiants; ++i) {
		printf("%d - %s %s - S%d -", i + 1, promo->etudiants[i].prenom, promo->etudiants[i].nom, promo->etudiants[i].semestre_en_cours);
		etat(&(promo->etudiants[i].statu));
	}
}
//affiche le bilan d'une annnée
void bilan(Promotion *promo) {
	int annee;
	scanf("%d", &annee);
	if (annee > 3 || annee < 1) {
		printf("Annee incorrecte\n");
		return;
	}
	int dem = 0, def = 0, ec = 0, aj = 0, pa = 0;
	for (int i = 0; i < promo->nbEtudiants; ++i) {
		//condition pour garder que les etudiant qui sont dans l'année
		if (promo->etudiants[i].semestre_en_cours <= annee * 2 && promo->etudiants[i].semestre_en_cours > (annee - 1) * 2) {
			switch (promo->etudiants[i].statu)
			{
			case 0: //etudiant en cours dans l'année
				++ec; 
				break;
			case 1: //demision pendant l'année
				++dem;
				break;
			case 2: //défaillance pendant l'année
				++def;
				break;
			case 3: //ajourné pendant l'année
				++aj;
				break;
			default: //pour la dernière année permette de prendre le cas de diplômé
				++pa;
				break;
			}
		}
		else if (promo->etudiants[i].semestre_en_cours > annee * 2) //etudiant qui ont passé l'année
			++pa;
	}
	printf("%d demission(s)\n%d defaillance(s)\n%d en cours\n%d ajourne(s)\n%d passe(s)\n", dem, def, ec, aj, pa);
}
//renvoie 1 si il y a une note manquante pour un etudiant pour un semestre spécifique et 0 s'il y a pas de problème
//prend en paramètre un semestre compris entre 1 et 6
int verif(Promotion* promo, int no_semestre) {
	assert(no_semestre <= NB_SEMESTRES && no_semestre >0);
	for (int i = 0; i < promo->nbEtudiants; ++i) {
		if (promo->etudiants[i].semestre_en_cours == no_semestre && promo->etudiants[i].statu == 0) { //condition pour garder les étudiant qui sont dans le semestre 
			for (int y = 0; y < NB_UE; ++y) {
				if (promo->etudiants[i].bulletin[no_semestre-1].note[y] == -1) {
					printf("Des notes sont manquantes\n");
					return 1;
				}
			}
		}
	}
	return 0;
}
//gère le passage ou ajourement des etudiant pour un semestre spécifique
void jury(Promotion *promo) {
	int no_semestre;
	int etu = 0;
	scanf("%d", &no_semestre);
	if (no_semestre > 6 || no_semestre < 1) { //verification  du semestre
		printf("Semestre incorrect\n");
		return;
	}
	//vérification que chaque étudiant du smestre a toute les notes
	if (verif(promo, no_semestre) == 0) {
		for (int i = 0; i < promo->nbEtudiants; ++i) {
			if (promo->etudiants[i].semestre_en_cours == no_semestre && promo->etudiants[i].statu == 0) { //prend que les étuidant qui sont en cour pour ce semestre
				++etu;
				if (no_semestre % 2 == 0) { //gère le cas de passage d'année
					int ueval = 0;
					for (int y = 0; y < NB_UE && promo->etudiants[i].statu == 0; ++y) {
						float moy = (promo->etudiants[i].bulletin[no_semestre - 1].note[y] + promo->etudiants[i].bulletin[no_semestre - 2].note[y]) / 2;
						if (moy < SEUIL_PASSAGE) // ajournement lors d'une moyenne inférieur à 8
							promo->etudiants[i].statu = 3;
						if (no_semestre == 2) {//						passage de la première année
							if (moy >= MOY_NOTE)
								++ueval;
						}
						else if (no_semestre == 4) {//					passage de la deuxième année
							float moy2 = (promo->etudiants[i].bulletin[no_semestre - 3].note[y] + promo->etudiants[i].bulletin[no_semestre - 4].note[y]) / 2;
							if ( moy2 < MOY_NOTE && moy < MOY_NOTE)
								promo->etudiants[i].statu = 3;
							else if (moy >= MOY_NOTE)
								++ueval;
						}
						else{//											passage de la troisième année
							float moy2 = (promo->etudiants[i].bulletin[no_semestre - 3].note[y] + promo->etudiants[i].bulletin[no_semestre - 4].note[y]) / 2;
							if (moy < MOY_NOTE)
								promo->etudiants[i].statu = 3;
							else if (moy >= MOY_NOTE)
								++ueval;
						}
					}
					if (promo->etudiants[i].statu == 0 && no_semestre == 6)
						promo->etudiants[i].statu = 4; // diplomé
					else if (ueval > NB_UE / 2 && promo->etudiants[i].statu == 0)
						++(promo->etudiants[i].semestre_en_cours); // passe le semestre
					else
						promo->etudiants[i].statu = 3; // ajourné
				}
				else
					++(promo->etudiants[i].semestre_en_cours); //pas de passage d'année donc passage obligatoire
			}
		}
		printf("Semestre termine pour %d etudiant(s)\n",etu);
	}
}
//---------------------------------------------------Fonction suplémentaire---------------------------------------------------
//permet de supprimer un etudiant
void supprime(Promotion *promo) {
	int no_etu;
	scanf("%d", &no_etu);
	if (verif_etu(promo, no_etu, 0) == 1) //verification du numéro d'étudiant
		return;
	for (int i = no_etu - 1; i < promo->nbEtudiants-1; ++i) 
		promo->etudiants[i] = promo->etudiants[i + 1]; //décalage des étudiant, permet d'ecraser l'étudiant a supprimer
	--promo->nbEtudiants;
	printf("Etudiant supprimer\n");
}
//recherche d'un prenom nom dans la promo
void recherche(Promotion* promo) {
	char prenom[MAX_NOM];
	char nom[MAX_NOM];
	scanf("%s", prenom);
	scanf("%s", nom);
	for (int i = 0; i < promo->nbEtudiants; ++i)
		if (strcmp(promo->etudiants[i].prenom, prenom) == 0 && strcmp(promo->etudiants[i].nom, nom) == 0) { //condition pour trouver la personne
			printf("%d - %s %s - S%d -", i + 1, promo->etudiants[i].prenom, promo->etudiants[i].nom, promo->etudiants[i].semestre_en_cours);
			etat(&(promo->etudiants[i].statu));
			return; //arret de la boucle
		}
	printf("Etudiant n'existe pas\n"); //etudiant non trouvé
}
//affiche toute les commandes disponible
void help() {
	printf("Voici les commandes possibles :\n");
	printf("\033[3;32mINSCRIRE\033[0m - premet d'inscrire un etudiant a la promotion - il est attendu de rentrer un prenom et nom\n");//\ 003 permette de transformer en hexadécimal
	printf("\033[3;32mNOTE\033[0m - ajoute une note a un etudiant - il est attendu de rentrer le numero de l'etudiant, l'ue vise et la note\n");//3 permet de mettre en italique 
	printf("\033[3;32mCURSUS\033[0m - affiche toute les note d'un etudiant - il est attendu de rentrer le numero de l'etudiant\n");//32m permet de mettre le texte en vert
	printf("\033[3;32mETUDIANTS\033[0m - affiche tous les etudiants de la promo - \n");
	printf("\033[3;32mDEMISSION\033[0m - fait demissionner un etudiant - il est attendu de rentrer le numero de l'etudiant\n");
	printf("\033[3;32mDEFAILLANCE\033[0m - met en defaillance un etudiant - il est attendu de rentrer le numero de l'etudiant\n");
	printf("\033[3;32mJURY\033[0m - decision de passage aux eleves qui sont dans le semestre - il est attendu de rentrer le numero de semestre\n");
	printf("\033[3;32mBILAN\033[0m - affiche le bilan d'une année - il est attendu de rentrer une année de BUT\n");
	printf("\033[3;32mSUPPRIME\033[0m - supprime un etudiant de la promo - il est attendu de rentrer le numero de l'etudiant\n");
	printf("\033[3;32mRECHERCHE\033[0m - recherche un etudiant a partir de son prenom, nom - il est attendu de rentrer son prenom et nom\n");
}
//---------------------------------------------------Programme principal---------------------------------------------------
int main() {
	Promotion promo;
	promo.nbEtudiants = 0;
	char cde[32] = "";
	do {
		scanf("%s", cde);
		if (strcmp(cde, "INSCRIRE") == 0)
			inscription(&promo);
		else if (strcmp(cde, "NOTE") == 0)
			note(&promo);
		else if (strcmp(cde, "CURSUS") == 0)
			cursus(&promo);
		else if (strcmp(cde, "ETUDIANTS") == 0)
			etudiant(&promo);
		else if (strcmp(cde, "DEMISSION") == 0)
			demission(&promo);
		else if (strcmp(cde, "DEFAILLANCE") == 0)
			defaillance(&promo);
		else if (strcmp(cde, "JURY") == 0)
			jury(&promo);
		else if (strcmp(cde, "BILAN") == 0)
			bilan(&promo);
// fonctionnalité supplémentaire
		else if (strcmp(cde, "SUPPRIME") == 0)
			supprime(&promo);
		else if (strcmp(cde, "RECHERCHE") == 0)
			recherche(&promo);
		else if (strcmp(cde, "HELP") == 0)
			help();
	} while (strcmp(cde, "EXIT") != 0);
}