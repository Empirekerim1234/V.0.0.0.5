#pragma once
#include <iostream>
#include "Veriler.h"
#include "Varlikler.h"
#include "YardimciFonksiyonlar.h"

using namespace std;

void HaritaniKoseleriniYerlestir(OyunHaritaVeri& oyunHaritaVerisi)
{
	for (int y = 0; y < oyunHaritaVerisi.yukseklik; y++) {
		oyunHaritaVerisi.tamHarita[y][0] = '#';
		oyunHaritaVerisi.tamHarita[y][oyunHaritaVerisi.genislik - 1] = '#';
	}
	for (int x = 0; x < oyunHaritaVerisi.genislik; x++) {
		oyunHaritaVerisi.tamHarita[0][x] = '#';
		oyunHaritaVerisi.tamHarita[oyunHaritaVerisi.yukseklik - 1][x] = '#';
	}
}
void Spawner(Player& player, const int playerSpawnKonum[], const int dusmanSayisi, vector<Dusman>& dusmanListesi) {
	player.SetKonum(playerSpawnKonum);
	for (int i = 0; i < dusmanSayisi; i++) {
		dusmanListesi[i].SetKonum(1 + i, 50);
		dusmanListesi[i].DusmanSayaciSiniriAyarla();
	}
}
void OyunOncesiAyar(Varliklar& varliklar, OyunHaritaVeri& oyunVerisi) {
	const int playerSpawnKonum[2] = { oyunVerisi.yuksekliginOrtasi, oyunVerisi.genisliginOrtasi };
	CinCoutHizlandir();
	ImleciGorunurluk(false);
	LoadingEkrani(0, 0, 800);
	HaritaniKoseleriniYerlestir(oyunVerisi);
	Spawner(varliklar.player, playerSpawnKonum, varliklar.dusmanListesi.size(), varliklar.dusmanListesi);
}