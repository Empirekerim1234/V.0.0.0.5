#pragma once

struct OyunTamKonumlar
{
	const int minOyunEkraniSinirKonum[2] = { 1, 1 };
	const int maxOyunHaritasiSinirKonum[2] = { 500,500 };
};
struct BaseStat
{
	int MaxCan;
	int Can;
	int Hasar;
};
class HareketEdebilenler
{
private:
	int konumY = 0, konumX = 0;
	int newKonumY = 0, newKonumX = 0;
	int exKonumX = 2, exKonumY = 2;
	OyunTamKonumlar SinirKonumlar;
public:
	int GetKonumY()
	{
		return konumY;
	}
	int GetKonumX()
	{
		return konumX;
	}
	int GetExKonumY()
	{
		return exKonumY;
	}
	int GetExKonumX()
	{
		return exKonumX;
	}
	void SetKonum(const int y, const int x)
	{
		konumY = y; konumX = x;
	}
	void SetKonum(const int konum[])
	{
		konumY = konum[0];	konumX = konum[1];
	}
	void SetExKonum(const int y, const int x)
	{
		exKonumY = y; exKonumX = x;
	}
	void YukariyaGitDene()
	{
		if (konumY != SinirKonumlar.minOyunEkraniSinirKonum[0])	newKonumY--;
	}
	void AsagiyaGitDene()
	{
		if (konumY != (SinirKonumlar.maxOyunHaritasiSinirKonum[0] - 2))	newKonumY++;
	}
	void SolaGitDene()
	{
		if (konumX != SinirKonumlar.minOyunEkraniSinirKonum[1])	newKonumX--;
	}
	void SagaGitDene()
	{
		if (konumX != SinirKonumlar.maxOyunHaritasiSinirKonum[1] - 2) newKonumX++;
	}
	int GetNewKonumX()
	{
		return newKonumX;
	}
	int GetNewKonumY()
	{
		return newKonumY;
	}
	void SetNewKonum(int y, int x)
	{
		newKonumX = x;
		newKonumY = y;
	}
};
class Dusman : public HareketEdebilenler {
private:
	int dusmanSayacSiniri, sayac = 0;
	bool playereYeterinceYakin = false;
	const char sembol = '@';
public:
	char DusmanGetChar()
	{
		return sembol;
	}
	void DusmanSayaciSiniriAyarla()
	{
		dusmanSayacSiniri = 1 + (rand() % 10);
	}
	void RandomDusmanHaraketYonetici(int& hareketYonu)
	{
		hareketYonu = rand() % 4;
	}
	void PlayereGit(int playerX, int playerY) {
		int newX = GetKonumX();
		int newY = GetKonumY();
		if (GetKonumX() < playerX) SagaGitDene();
		else if (GetKonumX() > playerX) SolaGitDene();
		if (GetKonumY() < playerY) AsagiyaGitDene();
		else if (GetKonumY() > playerY) YukariyaGitDene();
	}
	void DusmanMoveYonetici(int playerX, int playerY) {
		if (sayac >= dusmanSayacSiniri) {
			int hareketYonu;
			int playereMesafeX;
			int playerMesafeY;
			int playerMesafeHesaplamaX;
			int playerMesafeHespalamaY;
			double playerMesafe;
			playereMesafeX = playerX - GetKonumX();
			playerMesafeY = playerY - GetKonumY();
			if (playereMesafeX < 0)
				playereMesafeX *= -1;
			if (playerMesafeY < 0)
				playerMesafeY *= -1;
			playerMesafeHesaplamaX = playereMesafeX * playereMesafeX;
			playerMesafeHespalamaY = playerMesafeY * playerMesafeY;
			playerMesafe = playerMesafeHesaplamaX + playerMesafeHespalamaY;
			playerMesafe = sqrt(playerMesafe);
			if (playerMesafe > 10)
			{
				RandomDusmanHaraketYonetici(hareketYonu);
				if (hareketYonu == 0)YukariyaGitDene();
				else if (hareketYonu == 1)AsagiyaGitDene();
				else if (hareketYonu == 2)SolaGitDene();
				else if (hareketYonu == 3)SagaGitDene();
			}
			else
				PlayereGit(playerX, playerY);

			sayac = 0;
			DusmanSayaciSiniriAyarla();
		}
		else sayac++;
	}
};
class Player : public HareketEdebilenler {
private:
	const char sembol = '&';
public:
	char PlayerGetChar()
	{
		return sembol;
	}

	void PlayerMoveYonetici(const int hareketYonu) {
		if (hareketYonu == 1)YukariyaGitDene();
		else if (hareketYonu == 2)AsagiyaGitDene();
		else if (hareketYonu == 3)SolaGitDene();
		else if (hareketYonu == 4)SagaGitDene();
	}
};