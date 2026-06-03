#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// ==================== Classe abstraite Courrier ====================
class Courrier
{
protected:
    double poids;
    string modeExpedition;
    string adresseDestination;

public:
    Courrier(double p, string mode, string adresse)
        : poids(p), modeExpedition(mode), adresseDestination(adresse)
    {
    }

    virtual double calculerAffranchissement() = 0;

    virtual void toString()
    {
        cout << "Poids : " << poids << " g" << endl;
        cout << "Mode : " << modeExpedition << endl;
        cout << "Destination : " << adresseDestination << endl;
    }

    virtual ~Courrier() {}
};

// ==================== Lettre ====================
class Lettre : public Courrier
{
private:
    string format;

public:
    Lettre(double p, string mode, string adresse, string f)
        : Courrier(p, mode, adresse), format(f)
    {
    }

    double calculerAffranchissement() override
    {
        double tarifBase = (format == "A4") ? 2.5 : 3.5;

        double tarif =
            tarifBase + ceil(poids / 100.0) * 1.0;

        if (modeExpedition == "express")
            tarif *= 2;

        return tarif;
    }

    void toString() override
    {
        cout << "===== Lettre =====" << endl;
        Courrier::toString();
        cout << "Format : " << format << endl;
        cout << "Affranchissement : "
             << calculerAffranchissement()
             << " €" << endl;
    }
};

// ==================== Colis ====================
class Colis : public Courrier
{
private:
    double volume;

public:
    Colis(double p, string mode, string adresse, double v)
        : Courrier(p, mode, adresse), volume(v)
    {
    }

    double calculerAffranchissement() override
    {
        double tarif =
            0.25 * volume +
            1.50 * (poids / 100);

        if (modeExpedition == "express")
            tarif *= 2;

        return tarif;
    }

    void toString() override
    {
        cout << "===== Colis =====" << endl;
        Courrier::toString();
        cout << "Volume : " << volume << " litres" << endl;
        cout << "Affranchissement : "
             << calculerAffranchissement()
             << " €" << endl;
    }
};

// ==================== BoiteAuxLettres ====================
class BoiteAuxLettres
{
private:
    vector<Courrier *> courriers;

public:
    void ajouterCourrier(Courrier *c)
    {
        courriers.push_back(c);
    }

    void afficherTout()
    {
        for (auto c : courriers)
        {
            c->toString();
            cout << endl;
        }
    }

    double calculerAffranchissementTotal()
    {
        double total = 0;

        for (auto c : courriers)
        {
            total += c->calculerAffranchissement();
        }

        return total;
    }
};

// ==================== Main ====================
int main()
{
    BoiteAuxLettres boite;

    Lettre *l1 =
        new Lettre(80, "normal",
                   "Lome", "A4");

    Lettre *l2 =
        new Lettre(250, "express",
                   "Kara", "A3");

    Colis *c1 =
        new Colis(1500, "normal",
                  "Sokode", 12);

    boite.ajouterCourrier(l1);
    boite.ajouterCourrier(l2);
    boite.ajouterCourrier(c1);

    cout << "===== CONTENU DE LA BOITE =====\n"
         << endl;

    boite.afficherTout();

    cout << "Montant total : "
         << boite.calculerAffranchissementTotal()
         << " €" << endl;

    delete l1;
    delete l2;
    delete c1;

    return 0;
}
