#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;

// niz težina vrhova grafa
vector<int> tezine;

// niz stupnja vrha tako da je n-ti element niza stupanj vrha koji ima oznaku n
vector<int> stupanj_vrha;

// globalna funkcija za sortiranje niza
bool usporedi(int a, int b){
    
    double omjer_a, omjer_b;

    omjer_a = (double)tezine[a]/(stupanj_vrha[a] + 1);
    omjer_b = (double)tezine[b]/(stupanj_vrha[b] + 1);

    return omjer_a > omjer_b;
}

int main(){


    // učitavanje dokumenta koji sadrži podatke o grafu, susjedstva i težine, to jest sljedećeg formata:
    // broj_vrhova broj_bridova broj_grafova
    // e 0 5
    // e 0 10
    // ...
    // 12 45 17 10 50 ...

    ifstream datoteka_graf("v300e20000s10_1.txt");
    if(!datoteka_graf){
        cout << "Greška pri otvaranju datoteke!" << endl;
        return 1;
    }

    int broj_vrhova;
    int broj_bridova;
    int broj_instanci;

    // prvi redak datoteke:
    datoteka_graf >> broj_vrhova >> broj_bridova >> broj_instanci;
    
    // jedan dokument sadrži broj_instanci grafova, svaki put biramo jedan graf za koji želimo naći MTNS
    int instanca;

    cout << "Odaberi instancu / redni broj grafa (0-" << broj_instanci - 1 << "): ";
    cin >> instanca;

    if(instanca < 0 || instanca >= broj_instanci){
        cout << "Neispravan broj instance!" << endl;
        return 1;
    }

    // niz oznaka/imena vrhova, imaju oznake 0,1,2,3,4,...
    vector<int> vrhovi;
    for(int i = 0; i < broj_vrhova; i++){
        vrhovi.push_back(i);
    }

    // niz duljine broj_vrhova koji za svaki vrh ima niz njegovih susjeda
    vector<vector<int>> susjedi(broj_vrhova);

    // punjenje matrice učitanim podacima, u dokumentu informacije o susjedima su obika: slovo(e) oznaka_vrha1 oznaka_vrha2, gdje su oznaka_vrha1/2 susjedni vrhovi
    char slovo;
    int a, b;
    for(int i = 0; i < broj_bridova; i++){
        datoteka_graf >> slovo >> a >> b;

        susjedi[a].push_back(b);
        susjedi[b].push_back(a);
    }

    int pom_var; // pomoćna varijabla za učitavanje odabranog grafa 

    // preskakanje prethodnih instanci
    for(int i = 0; i < instanca * broj_vrhova; i++){
        datoteka_graf >> pom_var;
    }

    // učitavanje težina odabrane instance
    for(int i = 0; i < broj_vrhova; i++){
        datoteka_graf >> pom_var;
        tezine.push_back(pom_var);
    }

    stupanj_vrha.resize(broj_vrhova);

    for(int i = 0; i < broj_vrhova; i++){
        stupanj_vrha[i] = susjedi[i].size();
    }

    // ALGORITAM MTNS

    // sortiranje vrhova padajuće po težini uz pomoć globalne funkcije usporedi
    sort(vrhovi.begin(), vrhovi.end(), usporedi);

    // KREIRANJE SKUPA S

    // 1. Pomoćni niz u kojem pratimo koji su vrhovi blokirani
    // Na početku niti jedan vrh nije susjedan odabranima, pa su svi na 'false'
    vector<bool> blokiran(broj_vrhova, false); 
    
    // inicijalizacija nezavisnog skupa i njegove ukupne težine
    vector<int> S;
    int ukupna_tezina_S = 0;
    
    // prolazimo linearno kroz sve vrhove iz prethodno sortiranog niza 'vrhovi'
    for(int v : vrhovi){
        
        if(!blokiran[v]){
            
            // vrh v je slobodan, dodajemo ga u naš nezavisni skup S
            S.push_back(v);
	    blokiran[v] = true;
            ukupna_tezina_S += tezine[v];
            
            // Budući da je vrh v ušao u skup, moramo odmah blokirati sve njegove susjede.
            // prolazimo kroz unutarnji vektor susjeda vrha v i označavamo ih s 'true'
            for(int j = 0; j < susjedi[v].size(); j++){
                int trenutni_susjed = susjedi[v][j];
                blokiran[trenutni_susjed] = true;
            }
        }
    }

    for(int x : S){
        cout << x << endl;
    }

    cout << "Ukupna težina: " << ukupna_tezina_S << endl; 

    return 0;
}