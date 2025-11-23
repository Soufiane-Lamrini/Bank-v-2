#include <string>  
#include <iostream>  
#include <fstream>  
#include <vector>
#include <iomanip>
using namespace std;

struct sClient
{
    string numeroCompte;
    string codePin;
    string nomClient;
    string numeroTele;
    double solde = 0.0;
    bool MarkClient = false;
};
const string nomFichier = "Clients.txt";

void StartProgramme();

int LirePositiveNombre(string message)
{
    int Nombre;
    cout << message;
    cin >> Nombre;
    return Nombre;
}

vector<string> decouperChaine(const string& chaine, const string& separateur)
{
    vector<string> vMots;
    string temp = chaine;
    short pos = 0; 
    string mot;

    while ((pos = temp.find(separateur)) != string::npos)
    {
        mot = temp.substr(0, pos);
        if (!mot.empty())
        {
            vMots.push_back(mot);
        }
        temp.erase(0, pos + separateur.length());
    }

    if (!temp.empty())
    {
        vMots.push_back(temp);
    }

    return vMots;
}

sClient convertirLigneEnClient(const string& ligne, const string& separateur)
{
    sClient client;
    vector<string> donnees = decouperChaine(ligne, separateur);

    if (donnees.size() < 5)
    {
        cerr << "Ligne invalide detectee : " << ligne << endl;
        return client;
    }

    client.numeroCompte = donnees[0];
    client.codePin = donnees[1];
    client.nomClient = donnees[2];
    client.numeroTele = donnees[3];
    client.solde = stod(donnees[4]);

    return client;
}

string TransfereInfoALigne(sClient Client, string separateur = "#//#")
{
    string S1 = "";
    S1 += Client.numeroCompte + separateur;
    S1 += Client.codePin + separateur;
    S1 += Client.nomClient + separateur;
    S1 += Client.numeroTele + separateur;
    S1 += to_string(Client.solde);
    return S1;
}

vector<sClient> chargerClientsDepuisFichier(string nomFichier)
{
    vector<sClient> vClients;
    fstream MonFichier;
    MonFichier.open(nomFichier, ios::in);
    if (MonFichier.is_open())
    {
        string ligne;
        while (getline(MonFichier, ligne))
        {
            sClient client = convertirLigneEnClient(ligne, "#//#");
            vClients.push_back(client);
        }
        MonFichier.close();
    }

    return vClients;
}

bool chercherClientParNumero(string& numeroCompte, vector<sClient> vClients, sClient& client)
{
    for (const sClient& c : vClients)
    {
        if (numeroCompte == c.numeroCompte)
        {
            client = c;
            return true;
        }
    }
    return false;
}

bool MarkClientParNombreCompte(string NombreCompte, vector <sClient>& vClient)
{
    for (sClient& C : vClient)
    {
        if (C.numeroCompte == NombreCompte)
        {
            C.MarkClient = true;
            return true;
        }
    }
    return false;
}

vector <sClient> EnregistrerDonnesClient(string nomFichier, vector <sClient> vClient)
{
    fstream MonFichier;
    MonFichier.open(nomFichier, ios::out);
    string LigneDonnes;
    if (MonFichier.is_open())
    {
        for (sClient C : vClient)
        {
            if (C.MarkClient == false)
            {
                LigneDonnes = TransfereInfoALigne(C);
                MonFichier << LigneDonnes << endl;
            }
        }
        MonFichier.close();
    }
    return vClient;
}

sClient ChangerLesInformationClient(string NumeroCompte)
{
    sClient Client;
    Client.numeroCompte = NumeroCompte;
    cout << "Saisir le nouveau code pin: ";
    getline(cin >> ws, Client.codePin);
    cout << "Saisir le nouveau nom client: ";
    getline(cin >> ws, Client.nomClient);
    cout << "Saisir le nouveau numero tele: ";
    getline(cin >> ws, Client.numeroTele);
    cout << "Saisir le nouveau solde: ";
    cin >> Client.solde;

    return Client;
}

string lireNumeroCompte()
{
    string numeroCompte;
    cout << "Saisir le numero de compte : ";
    cin >> ws;
    getline(cin, numeroCompte);
    return numeroCompte;
}

void afficherClient(sClient& client)
{
    cout << "\nVoici les informations du client :\n" << endl;
    cout << "*********************************" << endl;
    cout << "Numero de compte        : " << client.numeroCompte << endl;
    cout << "Code PIN                : " << client.codePin << endl;
    cout << "Nom du client           : " << client.nomClient << endl;
    cout << "Numero de telephone     : " << client.numeroTele << endl;
    cout << "Solde du compte         : " << client.solde << endl;
    cout << "*********************************" << endl;
}

void afficherLesClient(sClient& client)
{
    cout << left << setw(15) << client.numeroCompte;
    cout << left << setw(10) << client.codePin;
    cout << left << setw(40) << client.nomClient;
    cout << left << setw(12) << client.numeroTele;
    cout << left << setw(12) << client.solde;
}

void PrintAllClientsData(vector <sClient> vClients)
{
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")  Client(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Nombre de compte";
    cout << "| " << left << setw(10) << "Code pin";
    cout << "| " << left << setw(40) << "Client nom";
    cout << "| " << left << setw(12) << "Numero de tele";
    cout << "| " << left << setw(12) << "Solde";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    for (sClient Client : vClients)
    {
        afficherLesClient(Client);
        cout << endl;
    }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
}

sClient LireInfo()
{
    sClient Client;
    cout << "Saisir client data: \n" << endl;
    cout << "\nSaisir le nombre de compte: ";
    getline(cin >> ws, Client.numeroCompte);
    cout << "\nSaisir le code pin: ";
    getline(cin, Client.codePin);
    cout << "\nSaisir le nom de client: ";
    getline(cin, Client.nomClient);
    cout << "\nSaisir le nombre de tele: ";
    getline(cin, Client.numeroTele);

    cout << "\nSaisir balance de compte: ";
    cin >> Client.solde;
    return Client;
}

void AjouterNouveauClient(vector <sClient>& vClient)
{
    sClient Client;
    Client = LireInfo();
    vClient.push_back(Client);
    EnregistrerDonnesClient(nomFichier, vClient);
}

void AjouterClient(vector <sClient>& vClient)
{
    char AjouterNouveau = 'Y';
    do
    {
        system("cls");
        cout << "Ajouter Nouveau Client:\n\n";
        AjouterNouveauClient(vClient);
        cout << "\nClient Ajouter, tu veux ajouter nouveau client ? Y / N ? ";
        cin >> AjouterNouveau;
    } while (toupper(AjouterNouveau) == 'Y');
}

bool UppdateClient(string numeroCompte, vector <sClient>& vClient)
{
    sClient client;
    char reponse = 'n';

    if (chercherClientParNumero(numeroCompte, vClient, client))
    {
        afficherClient(client);

        cout << "\nVoulez-vous changer les informations de ce client ? (y/n) : ";
        cin >> reponse;

        if (toupper(reponse) == 'Y')
        {
            for (sClient& C : vClient)
            {
                if (C.numeroCompte == numeroCompte)
                {
                    C = ChangerLesInformationClient(numeroCompte);
                    break;
                }
            }

            EnregistrerDonnesClient(nomFichier, vClient);

            cout << "\nLes informations changees avec succes.\n"; 
            return true;
        }
        else
        {
            cout << " Update annulee.\n"; 
            return false;
        }
    }
    else
    {
        cout << "\nLe client avec le numero de compte (" << numeroCompte << ") est introuvable !" << endl;
        return false;
    }
}

bool SupClient(string numeroCompte, vector <sClient>& vClient)
{
    sClient client;
    char reponse;

    if (chercherClientParNumero(numeroCompte, vClient, client))
    {
        afficherClient(client);

        cout << "\nVoulez-vous supprimer ce client ? (y/n) : ";
        cin >> reponse;

        if (toupper(reponse) == 'Y')
        {
            MarkClientParNombreCompte(numeroCompte, vClient);
            EnregistrerDonnesClient(nomFichier, vClient);

            vClient = chargerClientsDepuisFichier(nomFichier);
            cout << "\nLe client a ete supprime avec succes.\n";
            return true;
        }
        else
        {
            cout << "\nSuppression annulee.\n";
            return false;
        }
    }
    else
    {
        cout << "\nLe client avec le numero de compte (" << numeroCompte << ") est introuvable !" << endl;
        return false;
    }
}

void ChercheClient(string numeroCompte, vector <sClient>& vClient)
{
    sClient client;
    if (chercherClientParNumero(numeroCompte, vClient, client))
    {
        afficherClient(client);
    }
    else
    {
        cout << "\nLe client avec le numero de compte (" << numeroCompte << ") est introuvable !" << endl;
    }
}

bool Deposer(string NombreCompte, vector <sClient>& vClient)
{
    sClient client;
    char reponse = 'n';
    double valeurDeposer = 0; 
    if (chercherClientParNumero(NombreCompte, vClient, client))
    {
        afficherClient(client);

        cout << "\nVoulez-vous Deposer sur ce compte ? (y/n) : ";
        cin >> reponse;

        if (toupper(reponse) == 'Y')
        {
            cout << "Combien tu veux deposer sur ce compte : ";
            cin >> valeurDeposer;
            for (sClient& C : vClient)
            {
                if (C.numeroCompte == NombreCompte)
                {
                    C.solde = C.solde + valeurDeposer;
                    break; 
                }
            }

            EnregistrerDonnesClient(nomFichier, vClient);
            return true;
        }
        else
        {
            cout << " Update annulee.\n"; 
            return false;
        }
    }
    else
    {
        return false;
    }
}

void DeposerArgent(string NombreCompte, vector <sClient>& vClient)
{
    if (Deposer(NombreCompte, vClient))
    {
        cout << "\nLe solde est verse avec succes.\n"; 
    }
    else
    {
        cout << "\nLe client avec le numero de compte (" << NombreCompte << ") est introuvable !" << endl;
        NombreCompte = lireNumeroCompte();
        DeposerArgent(NombreCompte, vClient);
    }
}

bool Retirer(string NombreCompte, vector <sClient>& vClient) 
{
    sClient client;
    char reponse = 'n';
    double valeurRetirer = 0; 
    if (chercherClientParNumero(NombreCompte, vClient, client))
    {
        afficherClient(client);

        cout << "\nVoulez-vous Retirer sur ce compte ? (y/n) : "; 
        cin >> reponse;

        if (toupper(reponse) == 'Y')
        {
            cout << "Combien tu veux retirer de ce compte : ";
            cin >> valeurRetirer;
            for (sClient& C : vClient)
            {
                if (C.numeroCompte == NombreCompte)
                {
                    if (C.solde >= valeurRetirer)
                    {
                        C.solde = C.solde - valeurRetirer;
                    }
                    else
                    {
                        while (valeurRetirer > C.solde)
                        {
                            cout << "Erreur : solde insuffisant. Veuillez entrer une valeur inferieure ou egale a " << C.solde << " : ";
                            cin >> valeurRetirer;
                        }
                        C.solde -= valeurRetirer;
                    }
                    break; 
                }
            }

            EnregistrerDonnesClient(nomFichier, vClient);
            return true;
        }
        else
        {
            cout << " Update annulee.\n"; 
            return false;
        }
    }
    else
    {
        return false;
    }
}

void RetirerArgent(string NombreCompte, vector <sClient>& vClient) 
{
    if (Retirer(NombreCompte, vClient)) 
    {
        cout << "\nLe solde est retire avec succes.\n"; 
    }
    else
    {
        cout << "\nLe client avec le numero de compte (" << NombreCompte << ") est introuvable !" << endl;
        NombreCompte = lireNumeroCompte();
        RetirerArgent(NombreCompte, vClient); 
    }
}

void afficherSoldeClient(sClient& client)
{
    cout << left << setw(15) << client.numeroCompte;
    cout << left << setw(40) << client.nomClient;
    cout << left << setw(12) << client.solde;
}

void AfficherTotalSolde(vector <sClient> vClients)
{
    double TotalSolde = 0; 
    cout << "\n\t\t\t\t\tSolde Client (" << vClients.size() << ")  Client(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Nombre de compte";
    cout << "| " << left << setw(40) << "Nom Client"; 
    cout << "| " << left << setw(12) << "Solde";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    for (sClient Client : vClients)
    {
        afficherSoldeClient(Client); 
        cout << endl;
        TotalSolde = TotalSolde + Client.solde;
    }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "\t\t\t\t\t Total des soldes est: " << TotalSolde << endl;
}

void transactions()
{
    vector <sClient> vClients = chargerClientsDepuisFichier(nomFichier);
    int choix;
    string NombreCompte;

    do {
        cout << "=============================================" << endl;
        cout << "            Le menu de transactions          " << endl;
        cout << "=============================================" << endl;
        cout << "\t [1] Deposer \n";
        cout << "\t [2] Retirer \n"; 
        cout << "\t [3] Afficher total solde \n";
        cout << "\t [4] Retour au Menu Principal \n"; 
        cout << "=============================================" << endl;

        choix = LirePositiveNombre("Saisir votre choix entre 1 et 4 : ");
        switch (choix)
        {
        case 1:
            system("cls");
            NombreCompte = lireNumeroCompte();
            DeposerArgent(NombreCompte, vClients); 
            system("pause");
            break;
        case 2:
            system("cls");
            NombreCompte = lireNumeroCompte();
            RetirerArgent(NombreCompte, vClients); 
            system("pause");
            break;
        case 3:
            system("cls");
            AfficherTotalSolde(vClients);
            system("pause");
            break;
        case 4:
            StartProgramme();
        }
    } while (choix != 4);
}

void FinProgramme()
{
    cout << "=============================================" << endl;
    cout << "================Fin Programme================" << endl;
    cout << "=============================================" << endl;
}

void StartProgramme()
{
    vector <sClient> vClients = chargerClientsDepuisFichier(nomFichier);
    string NombreCompte;
    int choix;

    do {
        cout << "=============================================" << endl;
        cout << "                  Le menu                    " << endl;
        cout << "=============================================" << endl;
        cout << "\t [1] Liste des clients \n";
        cout << "\t [2] Ajouter des clients \n";
        cout << "\t [3] Supprimer un client \n";
        cout << "\t [4] Mise a jour des infos d'un client \n"; 
        cout << "\t [5] Trouver un client \n";
        cout << "\t [6] Menu des transactions \n";
        cout << "\t [7] Quitter \n";
        cout << "=============================================" << endl;

        choix = LirePositiveNombre("Saisir votre choix entre 1 et 7: "); 

        switch (choix)
        {
        case 1:
            system("cls");
            PrintAllClientsData(vClients);
            system("pause");
            break;
        case 2:
            system("cls");
            AjouterClient(vClients);
            vClients = chargerClientsDepuisFichier(nomFichier); 
            system("pause");
            break;
        case 3:
            system("cls");
            NombreCompte = lireNumeroCompte();
            SupClient(NombreCompte, vClients);
            vClients = chargerClientsDepuisFichier(nomFichier); 
            system("pause");
            break;
        case 4:
            system("cls");
            NombreCompte = lireNumeroCompte();
            UppdateClient(NombreCompte, vClients);
            vClients = chargerClientsDepuisFichier(nomFichier);
            system("pause");
            break;
        case 5:
            system("cls");
            NombreCompte = lireNumeroCompte();
            ChercheClient(NombreCompte, vClients);
            system("pause");
            break;
        case 6:
            system("cls");
            transactions();
            vClients = chargerClientsDepuisFichier(nomFichier);
            system("pause");
            break;
        case 7:
            system("cls");
            FinProgramme();
            break; 
        }
    } while (choix != 7);
}

int main()
{
    StartProgramme();
    return 0;
}