#pragma once
#include <iostream>
#include <string>
#include "Veriler.h"
#include "Varlikler.h"
#include "YardimciFonksiyonlar.h"


using namespace std;

void EkranaBas(const int y, const int x, const string& txt) {
	gotoxy(y, x);
	cout << txt;
}
void oyunEkranaPlayerVeDusmanEkle(vector<vector<char>>& harita, Varliklar& varliklar) {
	for (int i = 0; i < varliklar.dusmanListesi.size(); i++)
	{
		harita[varliklar.dusmanListesi[i].GetKonumY()][varliklar.dusmanListesi[i].GetKonumX()] = varliklar.dusmanListesi[i].DusmanGetChar();
	}
	harita[varliklar.player.GetKonumY()][varliklar.player.GetKonumX()] = varliklar.player.PlayerGetChar();
}
void ConsolEkraninaPlayerXYbilgiEkle(Varliklar& varliklar, EkranVerisi& ekranVerisi) {
	string playerXYString = "|X:" + to_string(varliklar.player.GetKonumX());
	playerXYString += "|Y:" + to_string(varliklar.player.GetKonumY()) + '|';
	int playerXYStringSize = playerXYString.length();
	const int playerXYtemizlemeSize = 13;//EkranVerisi
	for (int i = 0; i < playerXYStringSize; i++)ekranVerisi.consolGoruntu[0][i] = playerXYString[i];
	for (int i = 0; i < playerXYtemizlemeSize - playerXYStringSize; i++)ekranVerisi.consolGoruntu[0][i + playerXYStringSize] = ' ';
}
void ConsolEkraninaSaatiBas(EkranVerisi& ekranVerisi, const OyunTamKonumlar& ekranSinirleri) {
	string oyunZamaniString = "|Gunduz||Saati|00:00|| Gun: Pazartesi || Ay: 00 || Yil: 0000|";
	int oyunZamaniSize = oyunZamaniString.length();
	const int oyunZamaniBaslangicKonum = 45;//EkranVerisi
	for (int i = 0; i < oyunZamaniSize; i++)ekranVerisi.consolGoruntu[0][i + 45] = oyunZamaniString[i];
}
void ConsolEkraninaFpsEkle(EkranVerisi& ekranVerisi, const OyunTamKonumlar& ekranSinirleri, int fps) {
	const int FpsBaslangic = 148;//EkranVErisi
	string FpsString = "FPS: " + to_string(fps);
	int FpsStringSize = FpsString.length();
	for (int i = 0; i < FpsStringSize; i++)	ekranVerisi.consolGoruntu[0][FpsBaslangic + i] = FpsString[i];
}
void ConsolEkraninaOyunEkraniEkle(Player& player, vector<vector<char>>& copyTamHatira, const OyunHaritaVeri& oyunHaritaVerisi, EkranVerisi& ekranVerisi) {
	const int oyunEkraniBaslaangicKonumuY = 2;//EkranVErisi
	const int oyunEkraniBaslaangicKonumuX = 1;//EkranVerisi
	OyunGozukenHaritaVerisi gHarita;//154 30 //154/2=77
	gHarita.harita = vector<vector<char>>(gHarita.yukseklik, vector<char>(gHarita.genislik, ' '));
	const int kameraMinSolKoseMesafe = gHarita.genislik / 2;
	const int kameraMinSagKoseMesafe = oyunHaritaVerisi.genislik - kameraMinSolKoseMesafe;
	const int kameraMinUstKoseMesafe = gHarita.yukseklik / 2;
	const int kameraMinAltKoseMesafe = oyunHaritaVerisi.yukseklik - kameraMinUstKoseMesafe;
	static int kameraKonumX = player.GetKonumX();
	static int kameraKonumY = player.GetKonumY();
	kameraKonumX = player.GetKonumX();
	kameraKonumY = player.GetKonumY();
	int ekranSolUstX = kameraKonumX - kameraMinSolKoseMesafe, ekranSolUstY = kameraKonumY - kameraMinUstKoseMesafe;
	if (ekranSolUstX < 0)ekranSolUstX = 0;
	if (ekranSolUstY < 0)ekranSolUstY = 0;
	if (ekranSolUstX > oyunHaritaVerisi.genislik - gHarita.genislik)ekranSolUstX = oyunHaritaVerisi.genislik - gHarita.genislik;
	if (ekranSolUstY > oyunHaritaVerisi.yukseklik - gHarita.yukseklik)ekranSolUstY = oyunHaritaVerisi.yukseklik - gHarita.yukseklik;
	for (int y = 0; y < gHarita.yukseklik; y++)
	{
		for (int x = 0; x < gHarita.genislik; x++)gHarita.harita[y][x] = copyTamHatira[ekranSolUstY + y][ekranSolUstX + x];
	}
	for (int y = 0; y < gHarita.yukseklik; y++)
	{
		for (int x = 0; x < gHarita.genislik; x++)
			ekranVerisi.consolGoruntu[2 + y][1 + x] = gHarita.harita[y][x];
	}
}
void ConsolEkranEklenecekOyunEkranAyiraci(EkranVerisi& ekranVerisi) {
	const int genislik = 156;
	const int yukseklik = 32;
	const int ekranAyiraciBaslangicY = 2;//EkranVerisi
	const int ekranAyiraciBaslangicX = 0;//EkranVerisi
	const char yanKose = 186, ustKose = '=', bosluk = ' ';//EkranVerisi
	for (int i = 0; i < genislik; i++) {
		ekranVerisi.consolGoruntu[1][i + ekranAyiraciBaslangicX] = ustKose;
		ekranVerisi.consolGoruntu[yukseklik][i + ekranAyiraciBaslangicX] = ustKose;
	}
	for (int i = 0; i < yukseklik - 2; i++) {
		ekranVerisi.consolGoruntu[i + ekranAyiraciBaslangicY][0] = yanKose;
		ekranVerisi.consolGoruntu[i + ekranAyiraciBaslangicY][genislik - 1] = yanKose;
	}
}
void ConsolEkraninaEnvanterAlaniEkle(EkranVerisi& ekranVerisi) {
	const char kose = '#';
	const int envanterBaslangicKonumuY = 34;//EkranVerisi
	const int envanterBaslangicKonumuX = 0;//EkranVerisi
	const int envanterGesnislik = 52;
	const int envanterYukseklik = 5;
	const int envanterSlotYukseklik = envanterYukseklik - 2;
	for (int i = 0; i < envanterGesnislik; i++) {
		ekranVerisi.consolGoruntu[envanterBaslangicKonumuY][envanterBaslangicKonumuX + i] = kose;
		ekranVerisi.consolGoruntu[envanterBaslangicKonumuY + 3][envanterBaslangicKonumuX + i] = kose;
		ekranVerisi.consolGoruntu[envanterBaslangicKonumuY + 6][envanterBaslangicKonumuX + i] = kose;
	}
	for (int y = 0; y < envanterYukseklik; y++) {
		for (int x = 0; x < envanterGesnislik; x++)
		{
			if (x % envanterSlotYukseklik == 0)ekranVerisi.consolGoruntu[envanterBaslangicKonumuY + 1 + y][envanterBaslangicKonumuX + x] = kose;
		}
	}
}
void ConsolEkraninaHotBarEkle(EkranVerisi& ekranVerisi) {
	const char hotBarCizgi = 176;
	const int hotBarBaslangicKonumuY = 33;//EkranVerisi
	const int hotBarBaslangicKonumuX = 55;//EkranVerisi
	const int hotBarYukseklik = 4;
	const int hotBarGenislik = (hotBarYukseklik * 11) + 2;
	const int hotBarSlotGenislik = hotBarYukseklik + 1;
	const int hotBarSlotItemAdIndex = 1;
	const int hotBarSlotItemAdetIndex = hotBarSlotItemAdIndex + 1;
	for (int y = 0; y < hotBarYukseklik; y++) {
		for (int x = 0; x < hotBarGenislik; x++) {
			if (y == 0)	ekranVerisi.consolGoruntu[hotBarBaslangicKonumuY + y][hotBarBaslangicKonumuX + x] = hotBarCizgi;
			else if (y == hotBarSlotItemAdIndex || y == hotBarSlotItemAdetIndex) {
				if (x % hotBarSlotGenislik == 0)	ekranVerisi.consolGoruntu[hotBarBaslangicKonumuY + y][hotBarBaslangicKonumuX + x] = hotBarCizgi;
				else ekranVerisi.consolGoruntu[hotBarBaslangicKonumuY + y][hotBarBaslangicKonumuX + x] = ' ';
			}
			else ekranVerisi.consolGoruntu[hotBarBaslangicKonumuY + y][hotBarBaslangicKonumuX + x] = hotBarCizgi;
		}
	}
}
void ConsolEkraninaAciklamaKismiEkle(EkranVerisi& ekranVerisi) {
	string AciklamaString = "|Ornek Aciklama..............................|";
	int AciklamaStringSize = AciklamaString.length();
	const int AciklamaBaslangicKonumY = 37;//EkranVerisi
	const int AciklamaBaslangicKonumX = 55;//EkranVerisi
	const int aciklamaYukseklik = 4;
	for (int y = 0; y < aciklamaYukseklik; y++)
	{
		for (int x = 0; x < AciklamaStringSize; x++)ekranVerisi.consolGoruntu[AciklamaBaslangicKonumY + y][AciklamaBaslangicKonumX + x] = AciklamaString[x];
	}
}
void ConsolEkraninaPlayerStateEkle(EkranVerisi& ekranVerisi) {
	const int playerSatetBaslangicY = 33;//EkranVerisi
	const int playerSatetBaslangicX = 136;//EkranVerisi
	const string playerstatBaslik = "Player Stat";//EkranVerisi
	string playerStateleri = "Level:100/100";
	int playerStatBaslikSize = playerstatBaslik.length();
	int playerStateleriSize = playerStateleri.length();
	const int playerStatYukseklik = 7;
	for (int i = 0; i < playerStatBaslikSize; i++)	ekranVerisi.consolGoruntu[playerSatetBaslangicY][playerSatetBaslangicX + i] = playerstatBaslik[i];
	for (int y = 0; y < playerStatYukseklik; y++) {
		for (int x = 0; x < playerStateleriSize; x++)ekranVerisi.consolGoruntu[playerSatetBaslangicY + 1 + y][playerSatetBaslangicX + x] = playerStateleri[x];
	}
}
void ConsolEkraninaListeVeStatAyiracEkle(EkranVerisi& ekranVerisi) {
	const int ayiracBaslangicY = 33;//EkranVerisi
	const int ayiracBaslangicX = 135;//EkranVrisi
	const char karakter = 186;//EkranVerisi
	const int ayiracYukseklik = 8;
	for (int y = 0; y < ayiracYukseklik; y++)	ekranVerisi.consolGoruntu[ayiracBaslangicY + y][ayiracBaslangicX] = karakter;
}
void ConsolEkraninaGorevListesiEkle(EkranVerisi& ekranVerisi) {//1.örenk görev yapmalısın
	string gorevListesi = ".Orenk Yapmalisin Gorev Metni";
	string gorevListesiBaslik = "Gorev Listesi";
	string gorevListesiSatirDahil;
	int gorevListesiSize = gorevListesi.length();
	int gorevListesiBaslikSize = gorevListesiBaslik.length();
	const int gorevListesiBaslangicY = 33;
	const int gorevListesiBaslangicX = 102;
	const int gorevListesiYukseklik = 7;
	for (int i = 0; i < gorevListesiBaslikSize; i++)ekranVerisi.consolGoruntu[gorevListesiBaslangicY][gorevListesiBaslangicX + i] = gorevListesiBaslik[i];
	for (int y = 0; y < gorevListesiYukseklik; y++) {
		int satirIndex = y + 1;
		gorevListesiSatirDahil = to_string(satirIndex) + gorevListesi;
		int gorevListesiSatirDahilSize = gorevListesiSatirDahil.length();
		for (int x = 0; x < gorevListesiSatirDahilSize; x++)ekranVerisi.consolGoruntu[gorevListesiBaslangicY + 1 + y][gorevListesiBaslangicX + x] = gorevListesiSatirDahil[x];
	}
}
void ConsolUstBilgileriEkle(Varliklar& varliklar, EkranVerisi& ekranVerisi, OyunTamKonumlar ekranSinirleri, int fps) {
	ConsolEkraninaPlayerXYbilgiEkle(varliklar, ekranVerisi);
	ConsolEkraninaSaatiBas(ekranVerisi, ekranSinirleri);
	ConsolEkraninaFpsEkle(ekranVerisi, ekranSinirleri, fps);
}
void ConsolOyunEkraniKismiEkle(OyunHaritaVeri& oyunHaritaVerisi, Varliklar& varliklar, EkranVerisi& ekranVerisi) {
	vector<vector<char>>copyTamHatira = oyunHaritaVerisi.tamHarita;
	oyunEkranaPlayerVeDusmanEkle(copyTamHatira, varliklar);
	ConsolEkraninaOyunEkraniEkle(varliklar.player, copyTamHatira, oyunHaritaVerisi, ekranVerisi);
}
void ConsolAltBilgileriEkle(EkranVerisi& ekranVerisi) {
	ConsolEkranEklenecekOyunEkranAyiraci(ekranVerisi);
	ConsolEkraninaEnvanterAlaniEkle(ekranVerisi);
	ConsolEkraninaHotBarEkle(ekranVerisi);
	ConsolEkraninaAciklamaKismiEkle(ekranVerisi);
	ConsolEkraninaGorevListesiEkle(ekranVerisi);
	ConsolEkraninaListeVeStatAyiracEkle(ekranVerisi);
	ConsolEkraninaPlayerStateEkle(ekranVerisi);
}
void UpdateConsolEkran(OyunTamKonumlar ekranSinirleri, Varliklar& varliklar, int fps, EkranVerisi& ekranVerisi, OyunHaritaVeri& oyunVerisi) {
	ConsolUstBilgileriEkle(varliklar, ekranVerisi, ekranSinirleri, fps);
	ConsolOyunEkraniKismiEkle(oyunVerisi, varliklar, ekranVerisi);
	ConsolAltBilgileriEkle(ekranVerisi);
}
void ConsolEkranRender(EkranVerisi& ekranVerisi) {
	string consolGuruntuString = "";
	gotoxy(0, 0);
	for (int y = 0; y < ekranVerisi.konsolEkraniBitisY; y++) {
		for (int x = 0; x < ekranVerisi.KonsolEkraniBitisX; x++) {
			consolGuruntuString += ekranVerisi.consolGoruntu[y][x];
			ekranVerisi.consolGoruntu[y][x] = ' ';
		}
	}
	EkranaBas(0, 0, consolGuruntuString);
}