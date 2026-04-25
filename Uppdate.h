#pragma once
#include "Veriler.h"
#include "Varlikler.h"
#include "Input.h"

void PlayerKonumGuncellemeyiKontrolEt(Varliklar& varliklar) {
	bool kabulEdildi = true;
	for (int i = 0; i < varliklar.dusmanListesi.size(); i++) {
		if (varliklar.player.GetNewKonumX() == varliklar.dusmanListesi[i].GetKonumX() && varliklar.player.GetNewKonumY() == varliklar.dusmanListesi[i].GetKonumY())
		{
			kabulEdildi = false;
			break;
		}
	}
	if (kabulEdildi) varliklar.player.SetKonum(varliklar.player.GetNewKonumY(), varliklar.player.GetNewKonumX());
}
void PlayerKonumGuncelleVeUygula(Varliklar& varliklar, const int InputSistemKarar) {
	varliklar.player.SetNewKonum(varliklar.player.GetKonumY(), varliklar.player.GetKonumX());
	varliklar.player.PlayerMoveYonetici(InputSistemKarar);
	PlayerKonumGuncellemeyiKontrolEt(varliklar);
}
void DusmanKunumGuncellemeyiDogrula(Varliklar& varliklar, int index)
{
	bool kabulEdildi = true;
	for (int i = 0; i < varliklar.dusmanListesi.size(); i++)
	{
		if (index != i && varliklar.dusmanListesi[i].GetKonumX() == varliklar.dusmanListesi[index].GetNewKonumX() && varliklar.dusmanListesi[i].GetKonumY() == varliklar.dusmanListesi[index].GetNewKonumY())
		{
			kabulEdildi = false;
			break;
		}
	}
	if (varliklar.player.GetKonumX() == varliklar.dusmanListesi[index].GetNewKonumX() && varliklar.player.GetKonumY() == varliklar.dusmanListesi[index].GetNewKonumY())
		kabulEdildi = false;
	if (kabulEdildi) varliklar.dusmanListesi[index].SetKonum(varliklar.dusmanListesi[index].GetNewKonumY(), varliklar.dusmanListesi[index].GetNewKonumX());
}
void DusmanKonumGuncelleVeUygula(Varliklar& varliklar)//sonrasında sınıfa al ve iki işi ayır
{
	for (int i = 0; i < varliklar.dusmanListesi.size(); i++) {
		varliklar.dusmanListesi[i].SetNewKonum(varliklar.dusmanListesi[i].GetKonumY(), varliklar.dusmanListesi[i].GetKonumX());
		varliklar.dusmanListesi[i].DusmanMoveYonetici(varliklar.player.GetKonumX(), varliklar.player.GetKonumY());
		DusmanKunumGuncellemeyiDogrula(varliklar, i);
	}
}
void PlayerKonumGuncellemeKarari(const int InputSistemKarar, Varliklar& varliklar)
{
	if (InputSistemKarar >= 1 && InputSistemKarar <= 4)	PlayerKonumGuncelleVeUygula(varliklar, InputSistemKarar);
}
void Update(Varliklar& varliklar, OyunDurumlari& oyunDurum) {
	int InputSistemKarar = OyunDurumunaGoreInputOku(oyunDurum);
	if (oyunDurum == devamet) {
		PlayerKonumGuncellemeKarari(InputSistemKarar, varliklar);
		DusmanKonumGuncelleVeUygula(varliklar);//sonrasında sınıfa al ve iki işi ayır
	}
}