#pragma once
#include <iostream>
#include "Veriler.h"
#include <conio.h>

void OyunDurmuskenInput(OyunDurumlari& oyunDurum, const char tus) {
	const char kapatmaTus = ' ', devamEttirmeTus = '"';
	if (tus == kapatmaTus)oyunDurum = kapant;
	else if (tus == devamEttirmeTus)oyunDurum = devamet;
}
int OyunDevamEderkenInput(OyunDurumlari& oyunDurum, const char tus) {
	//27 = esc
	const int algilanmayanTusKod = 0, yukariGitTusKod = 1, asagiGirTusKod = 2, solaGitTusKod = 3, sagaGitTusKod = 4;
	const char durdurTus = 27, yukariGitTus = 'w', asagiGitTus = 's', solaGitTus = 'a', sagaGitTus = 'd';
	if (tus == durdurTus)oyunDurum = durdur;
	if (tus == yukariGitTus)return yukariGitTusKod;
	if (tus == asagiGitTus)	return asagiGirTusKod;
	if (tus == solaGitTus)return solaGitTusKod;
	if (tus == sagaGitTus)return sagaGitTusKod;
	return algilanmayanTusKod;
}
int OyunDurumunaGoreInputOku(OyunDurumlari& oyunDurum) {
	int InputTusKod = 0;
	const char esc = 27;
	if (_kbhit()) {
		char tus = _getch();
		if (oyunDurum == devamet)InputTusKod = OyunDevamEderkenInput(oyunDurum, tus);
		else if (oyunDurum == durdur)OyunDurmuskenInput(oyunDurum, tus);
	}
	return InputTusKod;
}