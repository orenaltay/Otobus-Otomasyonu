#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <conio.h>
#include <stdio.h>
#include <cstring>
#include <iomanip>
#include <locale.h>
#include <time.h>


using namespace std;

// Sefer bilgilerini tutan yapý
struct Sefer{
	
	int seferno;
	char kalkis[30];
	char varis[30];
	char tarih[20];
	char saat[20];
	char plaka[20];
	int fiyat;
	int koltuks;
	
};

// Yolcu ve bilet bilgilerini tutan yapý
struct Bilet{
	
	int ucret;
	int seferno;
	int biletno;
	int koltukno;
	char ad[30];
	char soyad[30];
	char TC[30];
	char e_posta[30];
	char telefon[30];
	char cinsiyet;

};

Sefer sefer;
Bilet bilet;

void BiletAlma();
void BiletIptal();
void BiletSorgulama();
void BiletListeleme();
void SeferEkleme();
void SeferListeleme();
void SeferSorgulama();
void SeferSilme();

int main(){
	setlocale(LC_ALL, "Turkish");
	
	char eylem;
	char secim;
	srand(time(0));
	
	do
	{
			system("cls");
			cout<<  "X----------------------------------X"<<endl;
			cout << "|           Hoþgeldiniz            |" << endl;
			cout << "|       Lütfen Secim Yapiniz       |" << endl;
			cout << "|----------------------------------|" <<endl;
			cout << "|          1-Bilet Alma            |" <<endl;
			cout << "|          2-Bilet Iptal           |" <<endl;
			cout << "|        3-Bilet Sorgulama         |" <<endl;
			cout << "|        4-Bilet Listeleme         |" <<endl;
			cout << "|----------------------------------|" <<endl;
			cout << "|        5-Sefer Ekleme            |" <<endl;
			cout << "|        6-Sefer Sorgulama         |" <<endl;
			cout << "|        7-Sefer Silme             |" <<endl;
			cout << "|        8-Sefer Listeleme         |" <<endl;
			cout<<	"X----------------------------------X" << endl;
			
			cout << "Yapmak istediðiniz eylemi seçiniz" <<endl;
			secim=getche();
			system("cls");
			
			cout <<endl;
			cout <<"-----------------------------"<<endl;
	
			
			switch(secim)
			{
				case '1':
				{
					BiletAlma();
					break;
				}
				case '2':
				{
				    BiletIptal();
					break;
				}
				case '3':
				{
					BiletSorgulama();
					break;
				}
				case '4':
				{
				    BiletListeleme();
					break;
				}
				case '5':
				{
					SeferEkleme();
					break;
				}
				case '6':
				{
					SeferSorgulama();
					break;
				}
				case '7':
				{
					SeferSilme();
					break;
				}
				case '8':
				{
					SeferListeleme();
					break;
				}
				
			}
			cout << "Ana menüye dönmek ister misiniz?" <<endl;
			eylem=getche();
		
	}while(eylem == 'e' || eylem =='E');

	return 0;
}

void BiletAlma()// Kayýtlý seferlerden seçilen sefere yeni bilet keser
{
	SeferListeleme();
	
	int aranan_Sefer;
	bool bulundu=false;
		
		cout << "Lütfen almak istediðiniz sefer numarasýný girin" <<endl;
		cin >> aranan_Sefer;
		
	ifstream oku("seferler.dat",ios::binary | ios::app);
	oku.seekg(0,ios::end);
		
	int kayits = oku.tellg()/ sizeof(sefer);
			
	for(int i=0;i<kayits;i++)
	{
		oku.seekg(i* sizeof(sefer));
		oku.read((char*)&sefer,sizeof(sefer));
		
		if(sefer.seferno == aranan_Sefer)
		{
			bulundu=true;
			bilet.seferno=sefer.seferno;
			bilet.ucret=sefer.fiyat;
			break;
		}
		
	}
	oku.close();
	
	if(bulundu==true)
	{
		
		int doluSayisi=0;// Dolu koltuk sayýsýný sayar; sefer tamamen doluysa sonsuz döngüye girmeden çýkar bunu kontrol eden yapý
		
		ifstream k_oku("biletler.dat",ios::binary | ios::app);
		k_oku.seekg(0,ios::end);	
		int kayit1 = k_oku.tellg()/sizeof(bilet);
		
		Bilet gecici;
		
		for(int i =0;i<kayit1;i++)
		{
			k_oku.seekg(i*sizeof(gecici));
			k_oku.read((char*)&gecici,sizeof(gecici));
			
			if(gecici.seferno== aranan_Sefer)
			{
				doluSayisi++;
			}
		}
		k_oku.close();
		
		if(doluSayisi >= sefer.koltuks)	
		{
			cout << "Maalesef tüm koltuklar dolu." <<endl;
			return;
		}
		
		
		
		ofstream yaz("biletler.dat",ios::binary | ios::app);
		char Onay;
		bool Koltuk;

		cout << endl;
		cout << "Seçilen sefer: " << sefer.kalkis << "----->" <<sefer.varis <<endl;
		cout << "Bilet Ücreti: " << bilet.ucret << "TL" << endl;
		cout <<"-----------------------------"<<endl;
			
		do// Seçilen koltuk numarasýnýn geçerli ve boþ olup olmadýðýný kontrol eder
		{
			Koltuk=false;
			cout << "Seçmek istediðiniz Koltuk Numarasýný girin (1- " << sefer.koltuks << "):" << endl;
			cin >> bilet.koltukno;
			cin.ignore();
				
				if(bilet.koltukno<1 || sefer.koltuks<bilet.koltukno ) 
				{
					cout << "Geçersiz Eylem Yaptýnýz. Lütfen 1-" << sefer.koltuks << " arasi girin." << endl;            
					Koltuk=true;
					continue;	
				}
				ifstream oku("biletler.dat",ios::binary | ios::app);
				oku.seekg(0,ios::end);
				
				int kayit2 = oku.tellg() / sizeof(bilet);
				
				Bilet b_yedek;
					
					for(int i=0;i<kayit2;i++)
					{
						oku.seekg(i* sizeof(b_yedek));
						oku.read((char*)&b_yedek,sizeof(b_yedek));
							
							if(b_yedek.seferno == aranan_Sefer && b_yedek.koltukno == bilet.koltukno)
							{
								cout << "Maalesef seçtiðiniz koltuk dolu. Lütfen baþka bir koltuk seçiniz "<< endl;
								Koltuk=true;
								break;
							}
						
					}
					oku.close();
				
		}while(Koltuk==true);
		
		cout << "Yolcu Adý: "<<endl;
			cin.getline(bilet.ad,30);
		cout << "Yolcu Soyadý: "<<endl;
			cin.getline(bilet.soyad,30);
		cout << "TC Kimlik No: "<<endl;
			cin.getline(bilet.TC,30);
		cout << "E-posta: "<<endl;
			cin.getline(bilet.e_posta,30);
		cout << "Telefon Numarasý: "<<endl;
			cin.getline(bilet.telefon,30);
		cout << "Cinsiyet (E/K): "<<endl;
			bilet.cinsiyet = getche();
	
		
		cout <<endl;
		cout <<"-----------------------------"<<endl;
		cout << "Ödenecek Tutar: " << bilet.ucret <<endl;
		cout << "Ödemeyi Onaylýyor musunuz?	(e/h)"<< endl;
		Onay=getche();
		
			if(Onay== 'e' || Onay=='E')
			{
				
				bilet.biletno = (rand() * (RAND_MAX + 1) + rand()) % (99999999 - 10000000 + 1) + 10000000;// 8 haneli rastgele PNR numarasý üretip bileti dosyaya kaydeder
				yaz.write((char*)&bilet,sizeof(bilet));	
				
				cout <<"-----------------------------"<<endl;
				cout << "Biletiniz Baþarýyla Oluþturuldu. " <<endl;
				cout << "Bilet Numaranýz (PNR) : "<< bilet.biletno <<endl;
				
			}
			else 
			{
				cout <<endl;
				cout << "Ödeme iptal edildi" <<endl;
				
			}
			yaz.close();
	}
	else
	{
		cout << "Böyle bir sefer bulunamadý." <<endl;
	}		
}
void BiletIptal()// PNR ile bulunan bileti yedek dosya yöntemiyle siler
{
	remove("B_yedek.dat");
	int aranan;
	bool var=false;
	bool vazgecildi = false;
	char eylem;
		
		ifstream oku("biletler.dat",ios::binary | ios::app);
		oku.seekg(0,ios::end);
		
		int kayits = oku.tellg() / sizeof(bilet);
		
		cout << "Ýptal etmek istediðiniz bilet numarasýný (PNR) giriniz " <<endl;
			cin>>aranan;
		
		if(kayits>0)
		{
			for(int i=0;i<kayits;i++)
			{
				oku.seekg(i*sizeof(bilet));
				oku.read((char*)&bilet,sizeof(bilet));
				
				if(bilet.biletno==aranan)
				{
					ifstream s_oku("seferler.dat",ios::binary | ios::app);
					s_oku.seekg(0,ios::end);
					
					int s_kayits = s_oku.tellg()/sizeof(sefer);	
					
					for(int j=0;j<s_kayits;j++)
					{
						s_oku.seekg(j*sizeof(sefer));
						s_oku.read((char*)&sefer,sizeof(sefer));
						
						if(sefer.seferno==bilet.seferno)
						{
							break;
						}
					}
					s_oku.close();
						
						cout << endl;
						cout << "     ARANAN KAYIT BULUNDU     " << endl;
						cout << "------------------------------" << endl;
						cout << "Aranan Bilet Numarasý: " << bilet.biletno << endl;
						cout << "------------------------------" << endl;
						cout << endl;
						cout << "|      SEFER BÝLGÝLERÝ       |" << endl;
						cout << "------------------------------" << endl;
						cout << "Seferin Kalkýþ Noktasý: " << sefer.kalkis << endl;
						cout << "Seferin Varýþ Noktasý: " << sefer.varis << endl;
						cout << "Seferin Tarihi: " << sefer.tarih << endl;
						cout << "Seferin Saati: " << sefer.saat << endl;
						cout << "Aracýn Plakasý: " << sefer.plaka << endl;
						cout << "------------------------------" << endl;
						cout << endl;
						cout << "|      YOLCU BÝLGÝLERÝ       |" << endl;
						cout << "------------------------------" << endl;
						cout << "Yolcu Adý : " << bilet.ad << endl; 
						cout << "Yolcu Soyadý: "<< bilet.soyad <<endl;
						cout << "Koltuk Numarasý: " << bilet.koltukno << endl;
						cout << "Ücret: " << bilet.ucret << " TL" << endl;
						cout << "------------------------------" << endl;
						cout << endl;
						
						cout << "Bileti iptal etmek istiyor musunuz? (e/h): ";
						eylem = getche();
						cout << endl;
						
						if(eylem == 'h' || eylem == 'H')
						{
							vazgecildi = true;
							ofstream yaz("B_yedek.dat",ios::binary | ios::app);
							yaz.write((char*)&bilet,sizeof(bilet));
							yaz.close();
							
						}
						else if(eylem == 'e' || eylem == 'E')
						{
							var=true;
						}
					
				}
				
				 else
				{
			 	    ofstream yaz("B_yedek.dat",ios::binary | ios::app);
					yaz.write((char*)&bilet,sizeof(bilet));
					yaz.close();
				}
			}
		}oku.close();
		
		if(var==true)
		{
			remove("biletler.dat");
			rename("B_yedek.dat","biletler.dat");
			cout <<endl;
			cout <<"Bilet baþarýyla iptal edildi."<<endl;		
		}
		else if(vazgecildi == true)
		{
		    remove("B_yedek.dat");
		    cout << "Bilet iptal edilmedi." << endl;
		}
		else
		{
			remove("B_yedek.dat");
			cout << "Kayýt Bulunamadý"<<endl;
		}
		 
		
}
void BiletSorgulama()// PNR numarasýna göre bileti ve baðlý olduðu seferin bilgilerini ekrana getirir
{
	
	ifstream oku("biletler.dat",ios::binary | ios::app);
	oku.seekg(0,ios::end);
	
	bool bulundu=false;
	int kayits=oku.tellg()/sizeof(bilet);
	int arama;
	
	cout << endl;
	cout << "Sorgulanacak Bilet Numarasýný girin"<<endl;
		cin>>arama;
		
	if(kayits>0)
	{
		for(int i=0;i<kayits;i++)
		{
			oku.seekg(i*sizeof(bilet));
			oku.read((char*)&bilet,sizeof(bilet));
			
			if(arama == bilet.biletno)
			{
				bulundu=true;
				
				ifstream s_oku("seferler.dat",ios::binary | ios::app);
				s_oku.seekg(0,ios::end);
				
				int kayit2 = s_oku.tellg() / sizeof(sefer);
				
				for(int j=0;j<kayit2;j++)
				{
					s_oku.seekg(j*sizeof(sefer));
					s_oku.read((char*)&sefer,sizeof(sefer));	
					
					if(sefer.seferno == bilet.seferno)
					{
						break;
					}
				}s_oku.close();
				
				cout << endl;
				cout <<"     ARANAN KAYIT BULUNDU     " <<endl;
				cout <<"------------------------------"<<endl;
				cout << "|      SEFER BÝLGÝLERÝ       |" << endl;
				cout << "------------------------------" << endl;
				cout << "Sefer Numarasý: " << bilet.seferno << endl;
				cout << "Seferin Kalkýþ Noktasý: " << sefer.kalkis << endl;
				cout << "Seferin Varýþ Noktasý: " << sefer.varis << endl;
				cout << "Seferin Tarihi: " << sefer.tarih << endl;
				cout << "Seferin Saati: " << sefer.saat << endl;
				cout << "Aracýn Plakasý: " << sefer.plaka << endl;
				cout << "------------------------------" << endl;
				cout << endl;
				cout << "|      YOLCU BÝLGÝLERÝ       |" << endl;
				cout << "------------------------------" << endl;
				cout << "Yolcu Adý: " << bilet.ad << endl;
				cout << "Yolcu Soyadý: " << bilet.soyad << endl;
				cout << "TC Kimlik No: " << bilet.TC << endl;
				cout << "E-posta: " << bilet.e_posta << endl;
				cout << "Telefon Numarasý: " << bilet.telefon << endl;
				cout << "Cinsiyet: " << bilet.cinsiyet << endl;
				cout << "Koltuk Numarasý: " << bilet.koltukno << endl;
				cout << "Ücret: " << bilet.ucret << " TL" << endl;
				cout << "------------------------------" << endl;
			}
		}
		if(bulundu!=true)
		cout << "Kayýt Bulunamadý "<<endl;
		
	}
	else
		cout << "Kayýt Bulunmadý"<<endl;
		oku.close();
}
void BiletListeleme()// Kayýtlý tüm biletleri sýrayla listeler
{
	ifstream oku("biletler.dat",ios::binary | ios::app);
	
	oku.seekg(0,ios::end);
	int kayits = oku.tellg()/ sizeof(bilet);
	
	cout <<endl;
	cout <<"Toplam Kayýtlý Bilet Sayýsý: " <<kayits <<endl;
	cout <<endl;
	cout << "|      BÝLET BÝLGÝLERÝ       |" << endl;
	cout << "------------------------------" << endl;			
	
	if(kayits>0)
	{
		for(int i=0;i<kayits;i++)
		{
			oku.seekg(i*sizeof(bilet));
			oku.read((char*)&bilet,sizeof(bilet));
			
				cout <<endl;
				cout << endl;
				cout << i + 1 << ". Biletin PNR Numarasý: " << bilet.biletno << endl;
				cout << "------------------------------" << endl;
				cout << "Sefer Numarasý: " << bilet.seferno << endl;
				cout << "Yolcu Adý: " << bilet.ad << endl;
				cout << "Yolcu Soyadý: " << bilet.soyad << endl;
				cout << "TC Kimlik No: " << bilet.TC << endl;
				cout << "Telefon Numarasý: " << bilet.telefon << endl;
				cout << "Koltuk Numarasý: " << bilet.koltukno << endl;
				cout << "Ücret: " << bilet.ucret << " TL" << endl;
				cout << "------------------------------" << endl;
		}
	}
	else
	 cout<< "Sistemde Kayýt bulunamadý." <<endl;
	 oku.close();
}

void SeferEkleme()// Yeni sefer ekler; ayný sefer numarasýnýn tekrar girilmesini engeller bunu kontrol eder
{
	char eylem;
	int sayac=0;
	
	ofstream yaz("seferler.dat",ios::binary | ios::app);
	
	do
	{
		cout <<endl;
		cout <<"------------------------------"<<endl;
		
		cout <<"Sefer numarasýný girin" <<endl;
			cin>>sefer.seferno;
			cin.ignore();
			
			bool ayni=false;// Girilen sefer numarasýnýn dosyada daha önce kayýtlý olup olmadýðýný kontrol eder
			int no2=sefer.seferno;
			
			ifstream k_oku("seferler.dat",ios::binary | ios::app);
			k_oku.seekg(0,ios::end);
			
			int	kayits =k_oku.tellg()/sizeof(sefer);
			
			Sefer gecici;
			
			for(int i =0;i<kayits;i++)
			{
				k_oku.seekg(i*sizeof(gecici));
				k_oku.read((char*)&gecici,sizeof(gecici));
				
				if(gecici.seferno == no2)
				{
					ayni=true;
					break;
				}
			}
			k_oku.close();
			
			if(ayni == true)
			{
				cout << "Bu sefer numarasý zaten sistemde kayýtlý. Lütfen baþka bir numara girin "<<endl;
				cout << "Devam etmek için lütfen ilerleyin (e)" <<endl;
				eylem = 'e';
				continue;
			}
			sefer.seferno = no2;
			
						
		cout <<"Seferin Kalkýþ noktasýný girin" <<endl;
			cin.getline(sefer.kalkis,30);
		cout << "Seferin Varis noktasýný girin" <<endl;
			cin.getline(sefer.varis,30);
		cout << "Seferin tarihini girin" <<endl;
			cin.getline(sefer.tarih,20);
		cout << "Seferin saatinin girin" <<endl;
			cin.getline(sefer.saat,20);
		cout << "Aracýn plakasýný girin" <<endl;
			cin.getline(sefer.plaka,20);
		cout << "Alýnacak olan Bilet fiyatýný girin"<<endl;
			cin>>sefer.fiyat;
		cout << "Seferin Satýþa çýkarýlacak Koltuk sayýsýný girin" <<endl;
			cin>>sefer.koltuks;
		cout <<"------------------------------"<<endl;
		cout << endl;
		
		yaz.write((char*)&sefer,sizeof(sefer));
		yaz.flush();// Tampondaki veriyi hemen diske yazar çünkü ayný turda eklenen sefer numarasý da kontrol edilebilsin.
		sayac++;
		
		cout <<"Sisteme Baþka sefer eklemek ister misiniz ?" <<endl;
		eylem=getche();

		
	}while(eylem == 'e' || eylem == 'E');
		cout <<endl;
		cout << sayac << " tane sefer sisteme baþarýyla kayedildi." <<endl;

	yaz.close();
	
	
}

void SeferListeleme()// Kayýtlý tüm seferleri ekrana listeler
{
	ifstream oku("seferler.dat",ios::binary | ios::app);
	
	oku.seekg(0,ios::end);
	int kayits = oku.tellg()/sizeof(sefer);
	
	cout <<endl;
	cout << "Toplam Kayýtlý Sefer sayýsý: " << kayits <<endl;
	cout << endl;
	cout << "|      SEFER BÝLGÝLERÝ       |" << endl;
	cout << "------------------------------" << endl;
	
	if(kayits>0)
	{
		for(int i=0;i<kayits;i++)
		{
			oku.seekg(i* sizeof(sefer));
			oku.read((char*)&sefer,sizeof(sefer));
				
				cout<<endl;
				cout <<i+1 << " . Seferin Sefer Numarasý: " << sefer.seferno <<endl;
				cout <<"------------------------------"<<endl;
				cout <<"Seferin Kalkýþ Noktasý: " <<sefer.kalkis <<endl;
				cout <<"Seferin Varýþ Noktasý: " <<sefer.varis <<endl;
				cout <<"Seferin Tarihi: " <<sefer.tarih <<endl;
				cout <<"Seferin Saati: " <<sefer.saat <<endl;
				cout <<"Aracýn Plakasý: " <<sefer.plaka <<endl;
				cout <<"Seferin Ücreti: " <<sefer.fiyat <<endl;
				cout <<"Toplam Koltuk Sayýsý: " <<sefer.koltuks <<endl;
				cout <<"------------------------------"<<endl;
				cout <<endl;
				
		}
	}
	else 
		cout << "Sistemde Kayýt Bulunamadý." <<endl;
			
	oku.close();
}
void SeferSorgulama()// Sefer numarasýna göre ilgili seferin detaylarýný bulup gösterir
{
	ifstream oku("seferler.dat",ios::binary | ios::app);
	oku.seekg(0,ios::end);
	
	bool bulundu=false;
	int kayits = oku.tellg()/sizeof(sefer);
	int arama;
	cout <<endl;
	cout <<"Aranacak Sefer Numarasýný girin: " <<endl;
	cin>>arama;
	
	if(kayits>0)
	{
		for(int i=0;i<kayits;i++)
		{
			oku.seekg(i*sizeof(sefer));
			oku.read((char*)&sefer,sizeof(sefer));
			
			if(sefer.seferno == arama)
			{
				bulundu=true;
				cout<<endl;
				cout << "     ARANAN KAYIT BULUNDU     " << endl;
				cout <<"------------------------------"<<endl;
				cout << "Aranan Seferin Numarasý: " << sefer.seferno <<endl;
				cout <<"------------------------------"<<endl;
				cout <<"Seferin Kalkýþ Noktasý: " <<sefer.kalkis <<endl;
				cout <<"Seferin Varýþ Noktasý: " <<sefer.varis <<endl;
				cout <<"Seferin Tarihi: " <<sefer.tarih <<endl;
				cout <<"Seferin Saati: " <<sefer.saat <<endl;
				cout <<"Aracýn Plakasý: " <<sefer.plaka <<endl;
				cout <<"Seferin Ücreti: " <<sefer.fiyat <<endl;
				cout <<"Toplam Koltuk Sayýsý: " <<sefer.koltuks <<endl;
				cout <<"------------------------------"<<endl;
				cout <<endl;
			}
		}
		if(bulundu!=true)
			cout <<"Kayýt Bulunumadý" <<endl;
	}
	else 
		cout <<"Kayýt Bulunamadý"<<endl;
	oku.close();
}	
void SeferSilme()// Seferi yedek dosya yöntemiyle siler; satýlmýþ bileti olan seferin silinmesini engeller
{
	remove("Yedek.dat");
	char secim;
	int arama;
	bool var=false;
	bool engel = false;//Bilet olduðu için silme engellendiðinde "Kayýt Bulunamadý" yazmasýný önler
	
	ifstream oku("seferler.dat",ios::binary | ios::app);
	oku.seekg(0,ios::end);
	
	int kayits=oku.tellg()/sizeof(sefer);
	
	cout <<endl;
	cout <<"Silinecek Sefer Numarasýný girin"<<endl;
		cin >> arama;
			
	if(kayits>0)
	{
		for(int i=0;i<kayits;i++)
		{
			oku.seekg(i*sizeof(sefer));
			oku.read((char*)&sefer,sizeof(sefer));
			
			if(sefer.seferno == arama)
			{
					bool b_var=false;// Silinecek sefere ait aktif bilet var mý diye biletler.dat dosyasýný tarar
					
					ifstream b_oku("biletler.dat",ios::binary | ios::app);
					b_oku.seekg(0,ios::end);
					int kayit2 = b_oku.tellg()/sizeof(bilet);
						
					for(int j=0;j<kayit2;j++)
					{
						b_oku.seekg(j*sizeof(bilet));
						b_oku.read((char*)&bilet,sizeof(bilet));
						
						if(bilet.seferno == arama)
						{
							b_var=true;
							break;
						}
					}
					b_oku.close();
					
					if(b_var==true)
					{
						engel=true;
						cout <<endl;
						cout <<	"Bu sefere ait sistemde satýlan biletler var.Lütfen önce biletleri iptal edin. "<<endl;
						
						ofstream yedek_yaz("Yedek.dat",ios::binary | ios::app);
						yedek_yaz.write((char*)&sefer,sizeof(sefer));
						yedek_yaz.close();
						
			
					}
					else
					{
					
						cout << endl;
						cout << "     ARANAN KAYIT BULUNDU     " << endl;
						cout << "------------------------------" << endl;
						cout << "Aranan Seferin Numarasý: " << sefer.seferno << endl;
						cout << "------------------------------" << endl;
						cout << endl;
						cout << "|      SEFER BÝLGÝLERÝ       |" << endl;
						cout << "------------------------------" << endl;
						cout << "Seferin Kalkýþ Noktasý: " << sefer.kalkis << endl;
						cout << "Seferin Varýþ Noktasý: " << sefer.varis << endl;
						cout << "Seferin Tarihi: " << sefer.tarih << endl;
						cout << "Seferin Saati: " << sefer.saat << endl;
						cout << "Aracýn Plakasý: " << sefer.plaka << endl;
						cout << "Seferin Ücreti: " << sefer.fiyat << " TL" << endl;
						cout << "Toplam Koltuk Sayýsý: " << sefer.koltuks << endl;
						cout << "------------------------------" << endl;
						cout << endl;
						
						cout << "Silinecek Kayýt Bu mu? (e/h): ";
						secim = getche();
						cout << endl;
					
							if(secim == 'h' || secim =='H')
							{
								engel = true; // Vazgeçildiði için altta "Kayýt Bulunamadý" yazmasýný engeller
							    
								cout << "Silme iþlemi iptal edildi." << endl;
							    
								ofstream yedek_yaz("Yedek.dat",ios::binary | ios::app);
								yedek_yaz.write((char*)&sefer,sizeof(sefer));
								yedek_yaz.close();
	
							
							}
							else if(secim == 'e' || secim == 'E')
							{
								var=true;
							}
					}  	
			}
			else //SÝLÝNMEYECEK KAYTTLAR
			{
				ofstream yedek_yaz("Yedek.dat",ios::binary | ios::app);
				yedek_yaz.write((char*)&sefer,sizeof(sefer));
				yedek_yaz.close();	
			}	
		}
	}
	oku.close();
	
		if(var==true)
		{
			remove("seferler.dat");
			rename("Yedek.dat","seferler.dat");
			cout <<endl;
			cout <<"Kayýt baþarýyla silindi"<<endl;
			
		}
		else if(engel == false)
		{
		    remove("Yedek.dat");
		    cout << "Kayýt Bulunamadý" << endl;
		}
		else
		{
		    remove("Yedek.dat");
		}
}

 
