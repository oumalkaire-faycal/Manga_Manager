/**
 * 
 *  Travail à faire :
 *    1- affichage par ID
 *    2- affichage par Chap
 *    3- affichage par Score
 *    4- Créer un ménu d'affichage pour les 3 premiers cas
 *    5- Passer d'un programme procédurale à un programme OOP
 * 
 * 
 * */



#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
using namespace std;


    //class Manga
class Manga {
    private:

        int id;
	    string titre;
	    int chapitres;
	    double score;
    public:

          //constructeur

        Manga (int i,string t,int c,double s){
            id = i;
            titre = t;
            chapitres = c;
            score = s; 
        };

           //getters

        int getId() const{
            return id;
        }
        string getTitre() const {
            return titre;
        }
        int getChapitres() const{
            return chapitres;
        }
        double getScore() const{
            return score;
        }
};


class Bibliotheque {

private:
    vector<Manga> mangas;

public:
    Bibliotheque(const vector<Manga>& liste) {
        mangas = liste;
    };

    void trierParId(){

        for (int i = 0; i < mangas.size(); i++) {
            for (int j = i + 1; j < mangas.size(); j++) {
                if (mangas[i].getId() > mangas[j].getId()) {
                    swap(mangas[i], mangas[j]);
                }
            }
        }
    };

    void trierParChapitres(){

        for (int i = 0; i < mangas.size(); i++) {
            for (int j = i + 1; j < mangas.size(); j++) {
                int chapI = mangas[i].getChapitres();
                int chapJ = mangas[j].getChapitres();

                if ((chapI == -1 && chapJ != -1) ||
                    (chapI != -1 && chapJ != -1 && chapI > chapJ)) {
                    swap(mangas[i], mangas[j]);
                }
            }
        }
    };
    void trierParScore(){

        for (int i = 0; i < mangas.size(); i++) {
            for (int j = i + 1; j < mangas.size(); j++) {
                if (mangas[i].getScore() > mangas[j].getScore()) {
                    swap(mangas[i], mangas[j]);
                }
            }
        }
    };

    void affichageTableau(){

        cout << left
             << setw(10) << "ID"
             << setw(50) << "TITRE"
             << setw(15) << "CHAPITRES"
             << setw(10) << "SCORE" << endl;

        cout << string(85, '-') << endl;

        for (const auto& m : mangas) {
            string titre = m.getTitre();

            if (titre.length() > 47) {
                titre = titre.substr(0, 47) + "...";
            }

            cout << left
                 << setw(10) << m.getId()
                 << setw(50) << titre
                 << setw(15);

            if (m.getChapitres() == -1) {
                cout << "Inconnu";
            } else {
                cout << m.getChapitres();
            }

            cout << setw(10) << fixed << setprecision(2)
                 << m.getScore() << endl;
        }

        cout << "\nNombre total de mangas : " << mangas.size() << endl;
    }
};


void affichageTableau(const vector <Manga>& liste){
    
    cout << left
	     << setw(8) << "ID"
	     << setw(38) << "Titre"
	     << setw(10) << "Chap."
	     << "Score\n";

	cout << string(66, '-') << "\n";

	for (const auto& m : liste) {

		string titreAffiche = (m.getTitre().size() > 35)
		                      ? m.getTitre().substr(0, 32) + "..."
		                      : m.getTitre();

		cout << left
		     << setw(8) << m.getId()
		     << setw(38) << titreAffiche
		     << setw(10) << (m.getChapitres() < 0
		                     ? string("?")
		                     : to_string(m.getChapitres()))
		     << fixed << setprecision(2)
		     << m.getScore() << "\n";
	}

	cout << "\nTotal charge : "
	     << liste.size()
	     << " mangas.\n";
}




int main() {

	vector<Manga> liste;

	// Ouverture du fichier JSON
	ifstream fichier("mangas.json");

	if (!fichier.is_open()) {
		cerr << "Erreur : impossible d'ouvrir mangas.json"
		     << endl;
		return 1;
	}

    json data = json::parse(fichier);

    // Lecture des mangas
for (const auto& item : data["data"]) {

    int id = item["mal_id"].get<int>();
    string titre = item["title"].get<string>();
    int chapitres;

    if (item["chapters"].is_null()) {
        chapitres = -1;
    }
    else {
        chapitres = item["chapters"].get<int>();
    }

    double score = item["score"].get<double>();
    Manga m(id, titre, chapitres, score);

    liste.push_back(m);
}

fichier.close();
    
    Bibliotheque bibliotheque(liste);

                           //menu de triage
                           
    int choix;                       
    do{
        cout << "----------MENU----------" << endl;
        cout << "1- Trier par id" << endl;
        cout << "2- Trier par chapitres" << endl;
        cout << "3- Trier par score" << endl;
        cout << "4- Quitter" << endl;
        
        cout << "Entrer votre choix(1-4):" << endl;
        cin >> choix;
        
        switch(choix){
            case 1 :
                     //triage par id
                bibliotheque.trierParId();
	            bibliotheque.affichageTableau();
	            break;
	        
	        case 2 :
	               //triage par chapitre
	            bibliotheque.trierParChapitres();
                bibliotheque.affichageTableau();
	            break;
	        
	        case 3 :
	              //triage par Score
                bibliotheque.trierParScore();
                bibliotheque.affichageTableau();
                break;
	        
	        case 4 :
	        
	        cout << "You successfully quitted!" << endl;
	        break;
	        
	        default :
	        
	        cout << "Invalid choice!!" << endl;
	      
        }
    }while(choix != 4);
    

	return 0;
}