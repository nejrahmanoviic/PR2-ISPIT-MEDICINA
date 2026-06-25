#include <iostream>
#include<string>
#include<iomanip>
#include<sstream>
#include<vector>
#include<regex>
#include <fstream>
using namespace std;
const char* PORUKA = "\n-------------------------------------------------------------------------------\n"
"0. PROVJERITE DA LI PREUZETI ZADACI PRIPADAJU VASOJ GRUPI (G1/G2)\n"
"1. SVE KLASE TREBAJU POSJEDOVATI ADEKVATAN DESTRUKTOR\n"
"2. NAMJERNO IZOSTAVLJANJE KOMPLETNIH I/ILI POJEDINIH DIJELOVA DESTRUKTORA CE BITI OZNACENO KAO TM\n"
"3. SPASAVAJTE PROJEKAT KAKO BI SE SPRIJECILO GUBLJENJE URADJENOG ZADATKA\n"
"4. ATRIBUTI, NAZIVI METODA (SVE ISTO VAZI I ZA FUNKCIJE), TE BROJ I TIP PARAMETARA MORAJU BITI IDENTICNI "
"ONIMA KOJI SU KORISTENI U TESTNOM CODE - U, OSIM U SLUCAJU DA POSTOJI ADEKVATAN RAZLOG ZA NJIHOVU MODIFIKACIJU. "
"OSTALE POMOCNE METODE MOZETE IMENOVATI I DODAVATI PO ZELJI.\n"
"5. IZUZETAK BACITE SAMO U METODAMA U KOJIMA JE TO NAZNACENO.\n"
"6. SVE METODE POZVANE U MAIN-U ZADATKA TREBAJU POSTOJATI. UKOLIKO NISTE ZADOVOLJNI IMPLEMENTACIJOM "
"POTREBNO JE DA IMPLEMENTIRATE BAREM TIJELO TIH METODA (METODA MOZE BITI PRAZNA), "
"A AKO METODA TREBA VRATITI NEKI PODATAK ONDA MOZETE VRATITI BILO KOJU TJ.ZELJENU VRIJEDNOST ZAHTIJEVANOG TIPA.!\n"
"7. NA KRAJU ISPITA SVOJE RJESENJE KOPIRAJTE U .DOCX FAJL (IMENOVAN BROJEM INDEKSA npr.IB150051.docx)!\n"
"8. RJESENJA ZADATKA POSTAVITE NA FTP SERVER U ODGOVARAJUCI FOLDER!\n"
"9. NEMOJTE POSTAVLJATI VISUAL STUDIO PROJEKTE, VEC SAMO .DOCX FAJL SA VASIM RJESENJEM!\n"
"10.SVE NEDOZVOLJENE RADNJE TOKOM ISPITA CE BITI SANKCIONISANE!\n"
"11.ZA POTREBE TESTIRANJA, U MAIN-U, BUDITE SLOBODNI DODATI TESTNIH PODATAKA(POZIVA METODA) KOLIKO GOD SMATRATE DA JE POTREBNO!\n"
"12.ZA IZRADU ISPITNOG RJESENJA KORISTITI VISUAL STUDIO 2022 I RJESENJE TESTIRAJTE U OBA MODA(F5 i Ctrl + F5)!\n"
"13.NA KRAJU ISPITA PROVJERITE DA LI STE RJEŠENJE KOPIRALI U ADEKVATAN FOLDER NA FTP SERVERU\n"
"-------------------------------------------------------------------------------\n";

enum Specializacija {
	KARDIOLOGIJA, ORTOPEDIJA, DERMATOLOGIJA, PEDIJATRIJA, OPSTA_MEDICINA
};

const char* SpecializacijaNazivi[] = {
	"KARDIOLOGIJA", "ORTOPEDIJA", "DERMATOLOGIJA", "PEDIJATRIJA", "OPSTA MEDICINA"
};
string GenerisiSifru(const char* imePrezime, int broj) {
	time_t vrijeme = time(0);
	tm now;
	localtime_s(&now, &vrijeme);
	int trenutnaGodina = 1900 + now.tm_year;
	string godina = to_string(trenutnaGodina).substr(2, 2);

	char inicijalIme = imePrezime[0];
	const char* prezime = strchr(imePrezime, ' ');
	char inicijalPrezime = prezime[1];

	if (islower(inicijalIme))
		inicijalIme = toupper(inicijalIme);
	if (islower(inicijalPrezime))
		inicijalPrezime = toupper(inicijalPrezime);
	//25 - DM - 003
	char brojStr[4];

	sprintf_s(brojStr, "%03d", broj);
	string sifra = "";
	sifra += godina;
	sifra += "-";
	sifra += inicijalIme;
	sifra += inicijalPrezime;
	sifra += "-";
	sifra += brojStr;
	return sifra;
}
bool ValidirajSifru(const string& sifra) {
	return regex_match(sifra, regex("[0-9]{2}[- ][A-Z]{2}[- ][0-9]{3}"));
}
const char* crt = "\n-------------------------------------------\n";
char* AlocirajNiz(const char* sadrzaj, bool dealociraj = false) {
	if (sadrzaj == nullptr)return nullptr;
	int vel = strlen(sadrzaj) + 1;
	char* temp = new char[vel];
	strcpy_s(temp, vel, sadrzaj);
	if (dealociraj)
		delete[]sadrzaj;
	return temp;
}

template<class T1, class T2, int max>
class KolekcijaG1 {
	T1* _elementi1[max];
	T2* _elementi2[max];
	int _trenutno;
public:
	KolekcijaG1() {
		_trenutno = 0;
		for (int i = 0; i < max; i++)
		{
			_elementi1[i] = nullptr;
			_elementi2[i] = nullptr;
		}
	}
	KolekcijaG1(const KolekcijaG1& obj) {
		_trenutno = obj._trenutno;
		for (int i = 0; i < _trenutno; i++)
		{
			_elementi1[i] = new T1(*obj._elementi1[i]);
			_elementi2[i] = new T2(*obj._elementi2[i]);
		}
	}
	KolekcijaG1& operator=(const KolekcijaG1& obj) {
		if (this != &obj) {
			for (int i = 0; i < _trenutno; i++)
			{
				delete _elementi1[i]; _elementi1[i] = nullptr;
				delete _elementi2[i]; _elementi2[i] = nullptr;

			}
			_trenutno = obj._trenutno;
			for (int i = 0; i < _trenutno; i++)
			{
				_elementi1[i] = new T1(*obj._elementi1[i]);
				_elementi2[i] = new T2(*obj._elementi2[i]);
			}
		}
		return *this;
	}
	~KolekcijaG1() {
		for (int i = 0; i < _trenutno; i++)
		{
			delete _elementi1[i]; _elementi1[i] = nullptr;
			delete _elementi2[i]; _elementi2[i] = nullptr;

		}
	}
	void AddElement(const T1& el1, const T2& el2) {
		if (_trenutno >= max)
			return;
		_elementi1[_trenutno] = new T1(el1);
		_elementi2[_trenutno] = new T2(el2);
		_trenutno++;
	}
	KolekcijaG1& InsertAt(int lokacija, const T1& el1, const T2& el2) {
		if (lokacija<0 || lokacija>_trenutno || _trenutno >= max)
			return *this;
		for (int i = _trenutno; i > lokacija; i--)
		{
			_elementi1[i] = _elementi1[i - 1];
			_elementi2[i] = _elementi2[i - 1];
		}
		_elementi1[lokacija] = new T1(el1);
		_elementi2[lokacija] = new T2(el2);
		_trenutno++;
		return *this;
	}
	KolekcijaG1* RemoveRange(int pocetak, int brojZaUkloniti) {
		if (pocetak<0 || pocetak>_trenutno || pocetak + brojZaUkloniti > _trenutno)
			throw exception("Opseg nije validan!");
		KolekcijaG1* nova = new KolekcijaG1();
		for (int i = pocetak; i < pocetak + brojZaUkloniti; i++)
		{
			nova->AddElement(*_elementi1[i], *_elementi2[i]);
		}
		for (int i = pocetak; i < pocetak + brojZaUkloniti; i++)
		{
			delete _elementi1[i]; _elementi1[i] = nullptr;
			delete _elementi2[i]; _elementi2[i] = nullptr;
		}
		for (int i = pocetak; i < _trenutno - brojZaUkloniti; i++)
		{
			_elementi1[i] = _elementi1[i + brojZaUkloniti];
			_elementi2[i] = _elementi2[i + brojZaUkloniti];
		}
		for (int i = _trenutno - brojZaUkloniti; i < _trenutno; i++)
		{
			_elementi1[i] = nullptr;
			_elementi2[i] = nullptr;
		}
		_trenutno -= brojZaUkloniti;
		return nova;
	}
	T1& getElement1(int lokacija) const { return *_elementi1[lokacija]; }
	T2& getElement2(int lokacija) const { return *_elementi2[lokacija]; }
	int getTrenutno() const { return _trenutno; }
	friend ostream& operator<< (ostream& COUT, const KolekcijaG1& obj) {
		for (size_t i = 0; i < obj._trenutno; i++)
			COUT << obj.getElement1(i) << " " << obj.getElement2(i) <<
			endl;
		return COUT;
	}
};
class Termin {
	int* _sati; int* _minute; int* _sekunde;
public:
	Termin(int s = 0, int m = 0, int k = 0) {
		_sati = new int(s);
		_minute = new int(m);
		_sekunde = new int(k);
	}
	Termin(const Termin& obj) {
		_sati = new int(*obj._sati);
		_minute = new int(*obj._minute);
		_sekunde = new int(*obj._sekunde);
	}
	Termin& operator=(const Termin& obj) {
		if (this != &obj) {
			*_sati = *obj._sati;
			*_minute = *obj._minute;
			*_sekunde = *obj._sekunde;
		}
		return *this;
	}
	~Termin() {
		delete _sati; delete _minute; delete _sekunde;
	}
	int getSati() const { return *_sati; }
	int getMinute() const { return *_minute; }
	int getSekunde() const { return *_sekunde; }
	friend ostream& operator<<(ostream& COUT, const Termin& t) {
		COUT << setfill('0') << setw(2) << *t._sati << ":" << setw(2) << *t._minute << ":" << setw(2) << *t._sekunde;
		return COUT;
	}
};
class Dogadjaj {
protected:
	Termin _termin;
public:
	Dogadjaj(Termin termin) : _termin(termin) {}
	virtual ~Dogadjaj() {}
	virtual string Info() const = 0;
	virtual Dogadjaj* clone() const = 0;
	const Termin& getTermin() const { return _termin; }
};
class Predavanje :public Dogadjaj {
	char* _tema;
	Specializacija _specijalizacija;
public:
	Predavanje(Termin termin, const char* tema, Specializacija specijalizacija) :Dogadjaj(termin) {
		_tema = AlocirajNiz(tema);
		_specijalizacija = specijalizacija;
	}
	Predavanje(const Predavanje& obj) :Dogadjaj(obj) {
		_tema = AlocirajNiz(obj._tema);
		_specijalizacija = obj._specijalizacija;
		_termin = obj._termin;
	}
	Predavanje& operator=(const Predavanje& obj) {
		if (this != &obj) {
			delete[] _tema;
			_tema = AlocirajNiz(obj._tema);
			_specijalizacija = obj._specijalizacija;
			_termin = obj._termin;
		}
		return *this;
	}
	virtual ~Predavanje() {
		delete[] _tema;
	}
	virtual string Info()const override {
		stringstream ss;
		ss << _termin << " " << _tema << " " << SpecializacijaNazivi[_specijalizacija];
		return ss.str();
	}
	Dogadjaj* clone() const override {
		return new Predavanje(*this);
	}
	const char* GetTema() const { return _tema; }
	Specializacija GetSpecijalizacija() const {
		return _specijalizacija;
	}
};
class Ucesnik {
	static int _id; //iskoristiti za praæenje rednog broja ucesnika i generisanje jedinstvene sifre
	char* _sifra; //sifra u formatu GG-IN-BBB, pojasnjena u main funkciji, generisati prilikom kreiranja objekta
	char* _imePrezime;
	vector<Dogadjaj*> _prijavljeni;
public:
	Ucesnik(const char* imePrezime) {
		_imePrezime = AlocirajNiz(imePrezime);
		_sifra = AlocirajNiz(GenerisiSifru(imePrezime, _id).c_str());
		_id++;
	}
	Ucesnik(const Ucesnik& obj) {
		_imePrezime = AlocirajNiz(obj._imePrezime);
		_sifra = AlocirajNiz(obj._sifra);
		for (size_t i = 0; i < obj._prijavljeni.size(); i++)
		{
			_prijavljeni.push_back(obj._prijavljeni[i]->clone());
		}
	}
	Ucesnik& operator=(const Ucesnik& obj) {
		if (this != &obj) {
			delete[] _imePrezime;
			delete[] _sifra;
			for (auto prijava : _prijavljeni)
				delete prijava;
			_prijavljeni.clear();
			_imePrezime = AlocirajNiz(obj._imePrezime);
			_sifra = AlocirajNiz(obj._sifra);
			for (size_t i = 0; i < obj._prijavljeni.size(); i++)
			{
				_prijavljeni.push_back(obj._prijavljeni[i]->clone());
			}
		}
		return *this;
	}
	~Ucesnik() {
		delete[] _imePrezime;
		delete[] _sifra;
		for (auto prijava : _prijavljeni)
			delete prijava;
		_prijavljeni.clear();
	}
	bool PrijaviSe(const Dogadjaj& predavanje) {
		for (size_t i = 0; i < _prijavljeni.size(); i++)
		{
			if (_prijavljeni[i]->Info() == predavanje.Info())
				return false;
		}
		_prijavljeni.push_back(predavanje.clone());
		return true;
	}
	const char* getSifra() const { return _sifra; }
	const char* getImePrezime() const { return _imePrezime; }
	const vector<Dogadjaj*>& getDogadjaji() const { return _prijavljeni; }
	vector<Dogadjaj*>& getDogadjaji() { return _prijavljeni; }
	friend ostream& operator<<(ostream& COUT, const Ucesnik& obj) {
		COUT << obj._sifra << " " << obj._imePrezime << endl;
		return COUT;
	}
};
int Ucesnik::_id = 1;
class Tim {
	char* _naziv;
	vector<Ucesnik> _clanovi;
public:
	Tim(const char* naziv) {
		_naziv = AlocirajNiz(naziv);
	}
	Tim(const Tim& obj) {
		_naziv = AlocirajNiz(obj._naziv);
		_clanovi = obj._clanovi;
	}
	Tim& operator=(const Tim& obj) {
		if (this != &obj) {
			delete[] _naziv;
			_naziv = AlocirajNiz(obj._naziv);
			_clanovi = obj._clanovi;
		}
		return *this;
	}
	~Tim() {
		delete[] _naziv;
	}
	void DodajUcesnika(const Ucesnik& ucesnik) {
		for (size_t i = 0; i < _clanovi.size(); i++)
		{
			if (strcmp(_clanovi[i].getSifra(), ucesnik.getSifra()) == 0) {
				throw runtime_error(string(ucesnik.getImePrezime()) + " je vec clan tima " + _naziv);
			}

		}
		_clanovi.push_back(ucesnik);
	}
	const char* GetNaziv() const { return _naziv; }
	vector<Ucesnik>& GetClanovi() { return _clanovi; }
	const vector<Ucesnik>& GetClanovi() const { return _clanovi; }
	friend ostream& operator<<(ostream& COUT, const Tim& obj) {
		COUT << "TIM -> " << obj._naziv << endl;
		for (size_t i = 0; i < obj._clanovi.size(); i++)
		{
			COUT << obj._clanovi[i].getSifra() << " " << obj._clanovi[i].getImePrezime() << endl;
		}
		return COUT;
	}
};
///*
//Klasa Konferencija omogucava organizaciju i pracenje koji timovi i
//ucesnici prisustvuju kojim predavanjima,
//ali sama ne sadrzi direktno predavanja, vec ih povezuje preko ucesnika
//i timova.
//*/
class Konferencija {
	char* _naziv;
	KolekcijaG1<Tim*, Tim*, 20> _timovi;
public:
	Konferencija(const char* naziv)
	{
		_naziv = AlocirajNiz(naziv);
	}
	Konferencija(const Konferencija& obj) {
		_naziv = AlocirajNiz(obj._naziv);
		_timovi = obj._timovi;
	}
	Konferencija& operator=(const Konferencija& obj) {
		if (this != &obj) {
			delete[] _naziv; _naziv = nullptr;
			_naziv = AlocirajNiz(obj._naziv);
			_timovi = obj._timovi;
		}
		return *this;
	}
	~Konferencija() {
		delete[] _naziv; _naziv = nullptr;
	}
	void DodajTimove(const Tim& tim1, const Tim& tim2) {
		_timovi.AddElement(new Tim(tim1), new Tim(tim2));
	}
	bool PrijaviDogadjaj(const char* nazivTima, const char* sifra, const Dogadjaj& dogadjaj) {
		Tim* timZapronaci = nullptr;
		for (int i = 0; i < _timovi.getTrenutno(); i++)
		{
			if (strcmp(_timovi.getElement1(i)->GetNaziv(), nazivTima) == 0)
			{
				timZapronaci = _timovi.getElement1(i);
				break;
			}

			if (strcmp(_timovi.getElement2(i)->GetNaziv(), nazivTima) == 0)
			{
				timZapronaci = _timovi.getElement2(i);
				break;
			}
		}
		if (timZapronaci == nullptr)
			return false;
		for (size_t i = 0; i < timZapronaci->GetClanovi().size(); i++)
		{
			if (strcmp(timZapronaci->GetClanovi()[i].getSifra(), sifra) == 0)
			{
				return timZapronaci->GetClanovi()[i].PrijaviSe(dogadjaj);
			}
		}
		return false;
	}
	vector<Ucesnik*> operator()(int brojPredavanja)const {
		vector<Ucesnik*> redovniUcesnici;
		for (int i = 0; i < _timovi.getTrenutno(); i++) {
			for (size_t j = 0; j < _timovi.getElement1(i)->GetClanovi().size(); j++)
			{
				if (_timovi.getElement1(i)->GetClanovi()[j].getDogadjaji().size() >= brojPredavanja) {
					redovniUcesnici.push_back(&_timovi.getElement1(i)->GetClanovi()[j]);

				}
			}
			for (size_t j = 0; j < _timovi.getElement2(i)->GetClanovi().size(); j++)
			{
				if (_timovi.getElement2(i)->GetClanovi()[j].getDogadjaji().size() >= brojPredavanja) {
					redovniUcesnici.push_back(&_timovi.getElement2(i)->GetClanovi()[j]);
				}
			}
		}
		return redovniUcesnici;
	}
	char* getNaziv() const { return _naziv; }
	KolekcijaG1<Tim*, Tim*, 20>& getTimovi() { return _timovi; }
	friend ostream& operator<<(ostream& COUT, const Konferencija& obj) {
		for (int i = 0; i < obj._timovi.getTrenutno(); i++)
		{
			COUT << *obj._timovi.getElement1(i) << endl;
			COUT << *obj._timovi.getElement2(i) << endl;
		}
		return COUT;
	}
};
bool UcitajUcesnike(const string& nazivFajla, vector<Tim>& timovi) {
	// 1. Otvaranje fajla za èitanje
	ifstream fajl(nazivFajla);
	if (!fajl.is_open())
		return false; // Ako fajl ne postoji, odmah prekidamo

	bool ucitanoNestoValidno = false;
	string linija;

	// 2. Èitanje fajla liniju po liniju
	while (getline(fajl, linija)) {
		// Preskoèi prazne redove ako ih ima
		if (linija.empty())
			continue;

		// 3. Pronalaženje uspravne crte '|' i sjeèenje teksta
		size_t pozicija = linija.find('|');
		if (pozicija == string::npos)
			continue; // Ako linija nema '|', preskoèi je jer je neispravna

		string imePrezime = linija.substr(0, pozicija);
		string nazivTima = linija.substr(pozicija + 1);

		// 4. Potraga za timom u proslijeðenom vektoru
		int indeksTima = -1;
		for (size_t i = 0; i < timovi.size(); i++) {
			// Koristimo strcmp jer GetNaziv() u klasi Tim vraæa const char*
			if (strcmp(timovi[i].GetNaziv(), nazivTima.c_str()) == 0) {
				indeksTima = i; // Našli smo tim, pamtimo njegov indeks
				break;
			}
		}

		// 5. Ako tim ne postoji u vektoru, kreiramo ga i dodajemo
		if (indeksTima == -1) {
			timovi.push_back(Tim(nazivTima.c_str()));
			indeksTima = timovi.size() - 1; // Indeks novoKreiranog tima na kraju vektora
		}

		// 6. Kreiranje novog uèesnika i pokušaj dodavanja u tim
		Ucesnik noviUcesnik(imePrezime.c_str());
		try {
			timovi[indeksTima].DodajUcesnika(noviUcesnik);
			ucitanoNestoValidno = true; // Uspješno smo dodali barem jednog èlana!
		}
		catch (const exception&) {
			// Pošto tvoja metoda DodajUcesnika veæ sama baca izuzetak (throw) 
			// ako uèesnik veæ postoji u tom timu, ovdje ga samo "uhvatimo".
			// Duplikat se ignoriše, a program bezbjedno ide na sljedeæi red u fajlu.
		}
	}

	// 7. Zatvaranje fajla
	fajl.close();

	// Vraæamo true samo ako je uspješno uèitan i dodan barem jedan podatak
	return ucitanoNestoValidno;
}

int main() {

	/* sifra korisnika treba biti u formatu GG-IN-BBB pri cemu su:
	GG - posljednje dvije cifre trenutne godine (npr.za 2025 -> 25), preuzeti vrijednost iz sistema
	IN - inicijali ucesnika, velika slova(prvo slovo imena i prezimena)
	BBB ? trocifreni redni broj ucesnika kreiran na osnovu _id-a (npr. 001, 023, 105)

	validnom sifrom treba smatrati i onu koja umjesto znaka crtica
	'-' ima znak razmak npr: 25 DM 003 ili 25 DM-003
	*/
	cout << GenerisiSifru("Denis Music", 3) << endl;//treba vratiti 25-DM-003
	cout << GenerisiSifru("Jasmin Azemovic", 14) << endl;//treba vratiti 25-JA-014
	cout << GenerisiSifru("Goran skondric", 156) << endl;//treba vratiti 25-GS-156
	cout << GenerisiSifru("emina junuz", 798) << endl;//treba vratiti 25-EJ-798
	//Za validaciju sifre koristiti funkciju ValidirajSifru koja treba, koristeci regex, osigurati postivanje osnovnih pravila
	//vezanih za format koja su definisana u prethodnom dijelu zadatka.Pored navedenih,
	if (ValidirajSifru("25-DM-003"))
		cout << "SIFRA VALIDNA" << endl;
	if (ValidirajSifru("25-JA-014") && ValidirajSifru("25-JA 014"))
		cout << "SIFRA VALIDNA" << endl;
	if (!ValidirajSifru("25-GS-15") || !ValidirajSifru("25-Gs-135") || !ValidirajSifru("25-GS-153G"))
		cout << "SIFRA NIJE VALIDNA" << endl;

	int kolekcijaTestSize = 9;
	KolekcijaG1<int, string, 10> kolekcija1;
	for (int i = 0; i < kolekcijaTestSize; i++)
		kolekcija1.AddElement(i, "Vrijednost -> " + to_string(i));
	cout << kolekcija1 << crt;

	/* metoda InsertAt treba da doda vrijednosti drugog i treceg
   parametra na lokaciju koja je definisana prvim parametrom. Povratna
   vrijednost metode
	je objekat (pozivaoc metode, u konkretnom slucaju objekat
   kolekcija1) u okviru koga su, na definisanu lokaciju, dodati
   proslijedjeni parametri.
	Nakon izvrsenja metode InsertAt, oba objekta, parovi1 i parovi2,
   bi trebali posjedovati sljedeci sadrzaj:
	0 Vrijednost -> 0
	10 Vrijednost -> 10
	1 Vrijednost -> 1
	2 Vrijednost -> 2
	* ....
	*/
	KolekcijaG1<int, string, 10> kolekcija2 = kolekcija1.InsertAt(1, 10, "Vrijednost -> 10");
	cout << kolekcija2 << crt;

	/*Metoda RemoveRange kao prvi parametar prihvata pocetnu lokaciju
   a kao drugi parametar broj elemenata koje, od pocetne lokacije uklanja
   iz kolekcije koja je pozvala
	tu metodu. U slucaju da zahtijevani broj elemenata ne postoji u
   kolekciji metoda treba baciti izuzetak.
	Na kraju, metoda treba da vrati pokazivac na novi objekat tipa
   Kolekcija koji sadrzi samo uklonjene elemente*/
	KolekcijaG1<int, string, 10>* kolekcija3 = kolekcija1.RemoveRange(1, 3);//uklanja 3 elementa pocevsi od lokacije

	cout << "Uklonjeni:\n" << *kolekcija3;
	cout << "Preostali:\n" << kolekcija1;
	try {
		kolekcija3->RemoveRange(2, 3); //pokusavaju se ukloniti nepostojeæi elementi
	}
	catch (exception& e) {
		cout << "Exception: " << e.what() << crt;
	}
	delete kolekcija3;
	kolekcija1 = kolekcija2;
	cout << kolekcija1 << crt;

	Termin termin1(19, 02, 30), termin2(10, 30, 40), termin3(14, 15, 20), termin4(16, 45, 20);

	Predavanje oboljenja_srca(termin1, "Oboljenja srca", KARDIOLOGIJA);
	Predavanje uv_zracenja(termin2, "Uloga UV zracenja u koznim oboljenjima", DERMATOLOGIJA);
	Predavanje anemije(termin3, "Anemije u svakodnevnoj praksi", OPSTA_MEDICINA);
	cout << oboljenja_srca.Info() << endl;
	Ucesnik emina("Emina Junuz"), goran("Goran Skondric"), azra("Azra Maric"), tajib("Tajib Hero");
	//metoda PrijaviSe dodaje prijavu na predavanje ucesniku, ukoliko je prijava uspjesna, vraca true, a usuprotnom false.
	//onemoguciti dupliranje prijava na isto predavanje 
	emina.PrijaviSe(oboljenja_srca);
	emina.PrijaviSe(anemije);
	goran.PrijaviSe(oboljenja_srca);
	goran.PrijaviSe(uv_zracenja);
	tajib.PrijaviSe(uv_zracenja);
	//info metoda vraca sve detalje o dogadjaju u string formatu npr.: 19:02 : 30 Oboljenja srca KARDIOLOGIJA
	if (!emina.PrijaviSe(oboljenja_srca)) {
		cout << "Ucesnik " << emina.getImePrezime() << " vec prijavljen na predavanje " << oboljenja_srca.Info() << crt;
	}
	Tim timAlpha("Tim Alpha"), timBeta("Tim Beta");
	//metoda DodajUcesnika treba da doda ucesnika u tim, ukoliko ucesnik vec nije clan tima, u suprotnom treba baciti izuzetak.

	timAlpha.DodajUcesnika(emina); timAlpha.DodajUcesnika(goran);
	timBeta.DodajUcesnika(azra); timBeta.DodajUcesnika(tajib);
	try {
		timAlpha.DodajUcesnika(emina);//emina je vec clanica tima Alpha
	}
	catch (exception& e) {
		cout << "Exception: " << e.what() << "\n";
	}

	Konferencija savremena_medicina("Umjetna inteligencija u dijagnostici i lijecenju – novo lice medicine");
	savremena_medicina.DodajTimove(timAlpha, timBeta);
	//ispisuje naziv konferencije, nazive timova i podatke o svim clanovima tima
	cout << savremena_medicina;
	//metoda PrijaviDogadjaj treba omoguciti prijavu dogadjaja / predavanja ucesniku / clanu proslijedjenog tima.na osnovu poruka
	//koje se ispisuju u nastavku, implementirati metodu PrijaviDogadjaj tako da se prijave vrse samo na osnovu ispravnih podataka.
	if (savremena_medicina.PrijaviDogadjaj(timAlpha.GetNaziv(), emina.getSifra(), uv_zracenja))
		cout << "Prijava uspjesna" << crt;
	if (!savremena_medicina.PrijaviDogadjaj("Tim Gamma", emina.getSifra(), anemije))
		cout << "Pokusaj prijave dogadjaja za nepostojeci tim" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.GetNaziv(), emina.getSifra(), uv_zracenja))
		cout << "Pokusaj dupliranja prijave predavanja" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.GetNaziv(), azra.getSifra(), uv_zracenja))
		cout << "Ucesnik nije clan proslijedjenog tima" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.GetNaziv(), "24-GX-002", anemije))
		cout << "Prijava sa nepostojecom sifrom nije uspjela." << crt;
	// metoda vraca sve ucesnike koji su se na odredjenoj konferenciji prijavili na minimalno proslijedjeni broj predavanja
	vector<Ucesnik*> vrijedniUcesnici = savremena_medicina(2);
	for (auto ucesnik : vrijedniUcesnici)
		cout << ucesnik->getImePrezime() << "\n";
	/*
	Funkcija UcitajUcesnike ima zadatak ucitati podatke o ucesnicima i
   njihovim timovima iz fajla cije ime se proslijedjuje kao parametar
	(fajl mozete pronaci zajedno sa ispitnim zadatkom). Svaka linija u
   fajlu treba biti u formatu "ime i prezime|naziv tima". Funkcija za
	svaki red u fajlu:
	- unutar vector-a, po nazivu, pronadje ranije dodati ili
   kreira novi tim,
	- kreira novog ucesnika ukoliko vec nije dio tog tima,
	- dodaje ucesnika u odgovarajuci tim (onemoguciti dupliciranje
   korisnika u istom timu).
	Na kraju, svi timovi sa svojim clanovima se nalaze u
   proslijedjenom vektoru timovi.
	Funkcija vraca true ako je ucitavanje podataka bilo ouspjesno, a
   false ako se desilo nesto neocekivano.
	Primjer sadrzaja fajla:
	Goran Skondric|Tim Alpha
	Emina Junuz|Tim Alpha
	Azra Maric|Tim Beta
	Tajib Hero|Tim Beta
	*/
	vector<Tim> timoviIzFajla;
	if (UcitajUcesnike("ucesnici.txt", timoviIzFajla))
		cout << "Ucitavanje podataka USPJESNO.\n";
	else
		cout << "Ucitavanje podataka NEUSPJESNO.\n";
	for (auto& tim : timoviIzFajla)
		cout << tim << crt;
	cin.get();
	return 0;
}