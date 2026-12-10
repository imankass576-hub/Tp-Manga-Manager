// =====================================================
// 1. INCLUSION DES BIBLIOTHEQUES
// =====================================================
#include <iostream>	 // Gestion des entrees et sorties.
#include <iomanip>	 // Mise en forme de l'affichage.
#include <string>	 // Manipulation des chaines de caracteres.
#include <vector>	 // Stockage des mangas dans un tableau dynamique.
#include <fstream>	 // Lecture et ecriture dans les fichiers.
#include <sstream>	 // Manipulation des flux de texte en memoire.
#include <cctype>	 // Detection des espaces avec isspace().
#include <utility>	 // Echange des elements avec swap().
#include <stdexcept> // Gestion des exceptions.

// Utilisation de la bibliotheque standard sans std::.
using namespace std;

// Structure regroupant les informations d'un manga.
struct Manga
{
	int id;		   // Identifiant du manga.
	string titre;  // Titre du manga.
	int chapitres; // Nombre de chapitres.
	double score;  // Note moyenne du manga.
};

// Extraction d'une valeur JSON a partir de sa cle.
string valeur(const string &obj, const string &cle)
{

	// Construction et recherche de la cle dans l'objet JSON.
	string motif = "\"" + cle + "\":";
	size_t p = obj.find(motif);

	// Retourne une chaine vide si la cle est introuvable.
	if (p == string::npos)
		return "";

	// Deplacement vers le debut de la valeur.
	p += motif.size();

	// Ignore les espaces avant la valeur.
	while (p < obj.size() && isspace(
								 static_cast<unsigned char>(obj[p])))
	{
		p++;
	}

	// Verification des limites de la chaine.
	if (p >= obj.size())
		return "";

	// Extraction d'une chaine de caracteres sans guillemets.
	if (obj[p] == '"')
	{
		size_t fin = obj.find('"', p + 1);

		if (fin == string::npos)
			return "";

		return obj.substr(p + 1, fin - p - 1);
	}

	// Extraction d'un nombre ou d'une valeur null.
	size_t fin = obj.find_first_of(",}", p);

	if (fin == string::npos)
		return "";

	// Suppression des espaces a la fin de la valeur.
	string resultat = obj.substr(p, fin - p);

	while (!resultat.empty() && isspace(
									static_cast<unsigned char>(resultat.back())))
	{
		resultat.pop_back();
	}

	return resultat;
}

// Fonction principale du programme.
int main()
{

	// Creation d'un vecteur pour stocker les mangas.
	vector<Manga> liste;

	// Ouverture du fichier JSON en mode lecture.
	ifstream fichier("mangas.json");

	// Verification de l'ouverture du fichier.
	if (!fichier.is_open())
	{
		cerr << "Erreur : impossible d'ouvrir mangas.json"
			 << endl;
		return 1;
	}

	// Lecture complete du contenu du fichier JSON.
	stringstream buffer;
	buffer << fichier.rdbuf();

	// Conversion du contenu en chaine de caracteres.
	string REPONSE = buffer.str();

	fichier.close();

	// Recherche du tableau data contenant les mangas.
	size_t pos = REPONSE.find("\"data\"");

	if (pos == string::npos)
	{
		cerr << "Erreur : tableau data introuvable."
			 << endl;
		return 1;
	}

	// Recherche du crochet ouvrant du tableau JSON.
	pos = REPONSE.find('[', pos);

	if (pos == string::npos)
	{
		cerr << "Erreur : tableau JSON invalide."
			 << endl;
		return 1;
	}

	// Parcours des objets JSON contenant les mangas.
	while ((pos = REPONSE.find('{', pos)) != string::npos)
	{

		// Recherche de la fin de chaque objet.
		size_t fin = REPONSE.find('}', pos);

		if (fin == string::npos)
		{
			cerr << "Erreur : objet JSON invalide."
				 << endl;
			return 1;
		}

		// Extraction de l'objet JSON complet.
		string obj = REPONSE.substr(pos, fin - pos + 1);

		// Extraction et conversion des informations du manga.
		try
		{
			Manga m;

			// Verification de la validite de l'identifiant.
			string id = valeur(obj, "mal_id");

			size_t position;
			m.id = stoi(id, &position);

			if (position != id.size() || m.id <= 0)
			{
				throw invalid_argument("Identifiant invalide");
			}
			m.titre = valeur(obj, "title");
			// Verification de la validite du titre.
			if (m.titre.empty() || m.titre == "null")
			{
				throw invalid_argument("Titre invalide");
			}

			string ch = valeur(obj, "chapters");

			// Verification du nombre de chapitres.
			if (ch == "null" || ch.empty())
			{
				m.chapitres = -1;
			}
			else
			{
				size_t positionCh;
				m.chapitres = stoi(ch, &positionCh);

				if (positionCh != ch.size() || m.chapitres < 0)
				{
					throw invalid_argument("Nombre de chapitres invalide");
				}
			}
			// Verification de la validite du score.
			string sc = valeur(obj, "score");

			size_t positionScore;
			m.score = stod(sc, &positionScore);

			if (positionScore != sc.size() || !(m.score >= 0 && m.score <= 10))
			{
				throw invalid_argument("Score invalide");
			}
			// Ajout du manga dans le vecteur.
			liste.push_back(m);
		}

		// Gestion des erreurs sans interrompre la lecture.
		catch (const exception &e)
		{
			cerr << "Erreur de lecture d'un manga : "
				 << e.what() << endl;
		}

		// Passage au manga suivant.
		pos = fin + 1;
	}

	// Tri des mangas par identifiant dans l'ordre croissant.
	for (int i = 0; i < liste.size(); i++)
	{
		for (int j = i + 1; j < liste.size(); j++)
		{
			if (liste[i].id > liste[j].id)
			{
				swap(liste[i], liste[j]);
			}
		}
	}

	// Affichage de l'en-tete du tableau avec des colonnes alignees.
	cout << left
		 << setw(8) << "ID"
		 << setw(38) << "Titre"
		 << setw(10) << "Chap."
		 << "Score\n";

	cout << string(66, '-') << "\n";

	// Parcours et affichage des mangas du vecteur.
	for (const auto &m : liste)
	{

		// Reduction des titres trop longs.
		string titreAffiche = (m.titre.size() > 35)
								  ? m.titre.substr(0, 32) + "..."
								  : m.titre;

		// Affichage des informations avec ? pour les chapitres inconnus.
		cout << left
			 << setw(8) << m.id
			 << setw(38) << titreAffiche
			 << setw(10) << (m.chapitres < 0 ? string("?") : to_string(m.chapitres))
			 << fixed << setprecision(2)
			 << m.score << "\n";
	}

	// Affichage du nombre total de mangas charges.
	cout << "\nTotal charge : "
		 << liste.size()
		 << " mangas.\n";

	// Fin normale du programme.
	return 0;
}
