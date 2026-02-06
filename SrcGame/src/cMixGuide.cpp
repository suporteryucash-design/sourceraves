#include "sinbaram\\sinlinkheader.h"
#include "FontImage.h"

bool TextureBox = false;
int bTexture;
int WinX = 40, WinY = 70;
char szBuff[256] = { 0 };

void cMixGuide::DrawImage(int Mat, int x, int y, int w, int h)
{
	HoDrawTexImage(Mat, x, y, w, h, w, h, 255);
}


bool cMixGuide::MouseAction(int x, int y, int w, int h)
{
	if (pRealCursorPos.x > x && pRealCursorPos.x < x + w && pRealCursorPos.y > y && pRealCursorPos.y < y + h)
		return TRUE;

	return FALSE;
}

void cMixGuide::Init()
{
	cImages[0] = CreateTextureMaterial("game\\images\\mixguide\\window.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[1] = CreateTextureMaterial("game\\images\\mixguide\\btnok.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	cImages[2] = CreateTextureMaterial("game\\images\\mixguide\\combobox\\drop.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[3] = CreateTextureMaterial("game\\images\\mixguide\\combobox\\dropon.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[4] = CreateTextureMaterial("game\\images\\mixguide\\combobox\\drop_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[5] = CreateTextureMaterial("game\\images\\mixguide\\combobox\\dropdown.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[6] = CreateTextureMaterial("game\\images\\mixguide\\combobox\\dropbg.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);


	cImages[7] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Fadeo.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[8] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Raident.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[10] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Transparo.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[11] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Sparki.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[12] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Murki.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[13] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Devine.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[14] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Celesto.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[15] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Mirage.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[16] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Inferna.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[17] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Enigma.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[18] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Bellum.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[19] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Ordo.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[20] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Purus.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[21] = CreateTextureMaterial("game\\images\\mixguide\\Sheltoms\\Gemma.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	//cImages[9] = CreateTextureMaterial("game\\images\\mixguide\\Mix.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

}

void cMixGuide::Draw()
{
	if (cOpen)
	{
		DrawImage(cImages[0], WinX, WinY, 762, 553);
		DrawImage(cImages[1], WinX + 337, WinY + 511, 88, 35);
		/*DrawImage(cImages[9], WinX + 316, WinY + 10, 125, 29);*/


		SetFontTextColor(RGB(220, 220, 220));
		DescriptionsMix();


		if (bTexture == 0)
			Weapons();
		else if (bTexture == 1)
			ArmorsRobe();
		else if (bTexture == 2)
			Bracelet();
		else if (bTexture == 3)
			Gauntlet();
		else if (bTexture == 4)
			Boot();
		else if (bTexture == 5)
			ShieldOrb();
		else if (bTexture == 6)
			Ring();
		else if (bTexture == 7)
			Amulet();

		DrawComboBox();

	}
}


void cMixGuide::Button()
{
	if (cOpen)
	{
		if (MouseAction(WinX + 337, WinY + 511, 88, 35))
		{
			Close();
		}



		if (TextureBox)
		{
			TextureBox = false;
			if (MouseAction(WinX + 630, WinY + 66, 86, 24))
				bTexture = 0;
			if (MouseAction(WinX + 630, WinY + 88, 86, 24))
				bTexture = 1;
			if (MouseAction(WinX + 630, WinY + 112, 86, 24))
				bTexture = 2;
			if (MouseAction(WinX + 630, WinY + 136, 86, 25))
				bTexture = 3;
			if (MouseAction(WinX + 630, WinY + 160, 86, 25))
				bTexture = 4;
			if (MouseAction(WinX + 630, WinY + 184, 86, 25))
				bTexture = 5;
			if (MouseAction(WinX + 630, WinY + 208, 86, 25))
				bTexture = 6;
			if (MouseAction(WinX + 630, WinY + 232, 86, 25))
				bTexture = 7;

		}
		else
			if (MouseAction(WinX + 650, WinY + 40, 86, 26))
				TextureBox = true;
	}

}


void cMixGuide::DescriptionsMix()
{

	//FontType = 2;

	wsprintf(szBuff, "Mix Name");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 45, szBuff, strlen(szBuff));


	wsprintf(szBuff, "Sheltoms");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 45, szBuff, strlen(szBuff));

	wsprintf(szBuff, "Description");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 45, szBuff, strlen(szBuff));
	//FontType = 0;
}

void cMixGuide::DrawComboBox()
{
	SetFontTextColor(RGB(235, 235, 235));
	if (TextureBox)
	{

		DrawImage(cImages[4], (WinX + 630), (WinY + 40), 110, 26); // 287 = 40
		DrawImage(cImages[5], (WinX + 630), (WinY + 66), 110, 26); // 313 == 66
		DrawImage(cImages[5], (WinX + 630), (WinY + 88), 110, 26); // 337 == 88
		DrawImage(cImages[5], (WinX + 630), (WinY + 112), 110, 26); // 361 == 112
		DrawImage(cImages[5], (WinX + 630), (WinY + 136), 110, 26); // 385 == 136
		DrawImage(cImages[5], (WinX + 630), (WinY + 160), 110, 26);
		DrawImage(cImages[5], (WinX + 630), (WinY + 184), 110, 26);
		DrawImage(cImages[5], (WinX + 630), (WinY + 208), 110, 26);
		DrawImage(cImages[5], (WinX + 630), (WinY + 232), 110, 26);

		if (MouseAction(WinX + 630, WinY + 64, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 64), 110, 26);

		if (MouseAction(WinX + 630, WinY + 88, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 88), 110, 26);

		if (MouseAction(WinX + 630, WinY + 112, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 112), 110, 26);

		if (MouseAction(WinX + 630, WinY + 136, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 136), 10, 26);

		if (MouseAction(WinX + 630, WinY + 160, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 160), 10, 26);

		if (MouseAction(WinX + 630, WinY + 184, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 184), 10, 26);

		if (MouseAction(WinX + 630, WinY + 208, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 208), 10, 26);

		if (MouseAction(WinX + 630, WinY + 232, 110, 26))
			DrawImage(cImages[6], (WinX + 630), (WinY + 232), 10, 26);

		dsTextLineOut(WinX + 658, WinY + 71, "Earring", 8);//178 -> +28  // WINY = WINY +5
		dsTextLineOut(WinX + 658, WinY + 93, "Sheltom", 13);//170 -> +20 // 
		dsTextLineOut(WinX + 658, WinY + 117, "Bracelet", 9);//178 -> 28  //
		dsTextLineOut(WinX + 658, WinY + 141, "Gauntlet", 9);//170 -> + 20 //
		dsTextLineOut(WinX + 658, WinY + 165, "Boot", 5);//170 -> + 20 //
		dsTextLineOut(WinX + 658, WinY + 189, "Shield/Orb", 11);//170 -> + 20 //
		dsTextLineOut(WinX + 658, WinY + 213, "Ring", 5);//170 -> + 20 //
		dsTextLineOut(WinX + 658, WinY + 237, "Amulet", 7);//170 -> + 20 //
	}
	else
	{

		if (MouseAction(WinX + 630, WinY + 40, 110, 26))
			DrawImage(cImages[3], (WinX + 630), (WinY + 40), 110, 26);
		else
			DrawImage(cImages[2], (WinX + 630), (WinY + 40), 110, 26);

	}


	if (bTexture == 0)
		dsTextLineOut(WinX + 658, WinY + 45, "Earring", 8); // 170 e 292 . 292 = 287 + 5 , 40 +5 = 45
	else if (bTexture == 1)
		dsTextLineOut(WinX + 638, WinY + 45, "Sheltom", 13); // 162 e 292
	else if (bTexture == 2)
		dsTextLineOut(WinX + 658, WinY + 45, "Bracelet", 9); // 170 e 292
	else if (bTexture == 3)
		dsTextLineOut(WinX + 658, WinY + 45, "Gauntlet", 9); // 162 e 292
	else if (bTexture == 4)
		dsTextLineOut(WinX + 658, WinY + 45, "Boot", 5); // 162 e 292
	else if (bTexture == 5)
		dsTextLineOut(WinX + 653, WinY + 45, "Shield/Orb", 11); // 162 e 292
	else if (bTexture == 6)
		dsTextLineOut(WinX + 658, WinY + 45, "Ring", 5); // 162 e 292
	else if (bTexture == 7)
		dsTextLineOut(WinX + 658, WinY + 45, "Amulet", 7); // 162 e 292
}


void cMixGuide::Weapons()
{
	wsprintf(szBuff, "Mix Ordo");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

	wsprintf(szBuff, "4 X         8 X                  ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
	DrawImage(cImages[19], (WinX + 223), (WinY + 85), 16, 16);
	DrawImage(cImages[18], (WinX + 267), (WinY + 85), 16, 16);

	wsprintf(szBuff, "100 TAXA, 5-5 ATK");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));

	///////////////////////////////////////////////////////////////
	wsprintf(szBuff, "Mix Purus");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 120, szBuff, strlen(szBuff));

	wsprintf(szBuff, "4 X         8 X                  ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 120, szBuff, strlen(szBuff));
	DrawImage(cImages[21], (WinX + 223), (WinY + 120), 16, 16);
	DrawImage(cImages[20], (WinX + 267), (WinY + 120), 16, 16);

	wsprintf(szBuff, "200 TAXA, 5-5 ATK");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 120, szBuff, strlen(szBuff));
}

void cMixGuide::ArmorsRobe()
{
	wsprintf(szBuff, "Mix Bellum ");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

wsprintf(szBuff, "8 X         4 X                  ");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
DrawImage(cImages[18], (WinX + 223), (WinY + 85), 16, 16);
DrawImage(cImages[17], (WinX + 267), (WinY + 85), 16, 16);


wsprintf(szBuff, "60 TAXA, 2-2 ATK ");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));

///////////////////////////////////////////////////////////////

wsprintf(szBuff, "Mix Ordo");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 23, WinY + 120, szBuff, strlen(szBuff));

wsprintf(szBuff, "4 X         8 X                  ");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 200, WinY + 120, szBuff, strlen(szBuff));
DrawImage(cImages[19], (WinX + 223), (WinY + 120), 16, 16);
DrawImage(cImages[18], (WinX + 267), (WinY + 120), 16, 16);

wsprintf(szBuff, "100 TAXA, 5-5 ATK");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 400, WinY + 120, szBuff, strlen(szBuff));

///////////////////////////////////////////////////////////////
wsprintf(szBuff, "Mix Purus");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 23, WinY + 155, szBuff, strlen(szBuff));

wsprintf(szBuff, "4 X         8 X                  ");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 200, WinY + 155, szBuff, strlen(szBuff));
DrawImage(cImages[21], (WinX + 223), (WinY + 155), 16, 16);
DrawImage(cImages[20], (WinX + 267), (WinY + 155), 16, 16);

wsprintf(szBuff, "200 TAXA, 6-6 ATK");
GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
dsTextLineOut(WinX + 400, WinY + 155, szBuff, strlen(szBuff));
}
	

void cMixGuide::Bracelet()
{
	
    wsprintf(szBuff, "Mix Bellum");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

	wsprintf(szBuff, "3 X         3 X         3X         3X");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
	DrawImage(cImages[15], (WinX + 223), (WinY + 85), 16, 16);
	DrawImage(cImages[16], (WinX + 267), (WinY + 85), 16, 16);
	DrawImage(cImages[17], (WinX + 307), (WinY + 85), 16, 16);
	DrawImage(cImages[18], (WinX + 347), (WinY + 85), 16, 16);

	wsprintf(szBuff, "190 Taxa, 140 DEF, 100 HP");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));
	
	///////////////////////////////////////////////////////////////
	wsprintf(szBuff, "Mix Ordo");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 120, szBuff, strlen(szBuff));

	wsprintf(szBuff, "12 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 120, szBuff, strlen(szBuff));
	DrawImage(cImages[19], (WinX + 223), (WinY + 120), 16, 16);


	wsprintf(szBuff, "+300 Taxa, +280 DEF, +140 HP, +1% Block");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 120, szBuff, strlen(szBuff));
	///////////////////////////////////////////////////////////////
	wsprintf(szBuff, "Mix Purus");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 155, szBuff, strlen(szBuff));

	wsprintf(szBuff, "4 X         8 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 155, szBuff, strlen(szBuff));
	DrawImage(cImages[21], (WinX + 223), (WinY + 155), 16, 16);
	DrawImage(cImages[20], (WinX + 267), (WinY + 155), 16, 16);


	wsprintf(szBuff, "+450 Taxa, +330 DEF, +180 HP, +1% Block");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 155, szBuff, strlen(szBuff));

}

void cMixGuide::Gauntlet()
{
	
    wsprintf(szBuff, "Mix Bellum");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

	wsprintf(szBuff, "3 X         3 X         3X         3X");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
	DrawImage(cImages[15], (WinX + 223), (WinY + 85), 16, 16);
	DrawImage(cImages[16], (WinX + 267), (WinY + 85), 16, 16);
	DrawImage(cImages[17], (WinX + 307), (WinY + 85), 16, 16);
	DrawImage(cImages[18], (WinX + 347), (WinY + 85), 16, 16);

	wsprintf(szBuff, "120 DEF, 5.0 ABS, 100 HP");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));
	///////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////
	wsprintf(szBuff, "Mix Ordo");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 120, szBuff, strlen(szBuff));

	wsprintf(szBuff, "12 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 120, szBuff, strlen(szBuff));
	DrawImage(cImages[19], (WinX + 223), (WinY + 120), 16, 16);


	wsprintf(szBuff, "+240 DEF, +10.0 ABS, +140 HP, +1% Block");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 120, szBuff, strlen(szBuff));
	///////////////////////////////////////////////////////////////

	wsprintf(szBuff, "Mix Purus");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 155, szBuff, strlen(szBuff));

	wsprintf(szBuff, "4 X         8 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 155, szBuff, strlen(szBuff));
	DrawImage(cImages[21], (WinX + 223), (WinY + 155), 16, 16);
	DrawImage(cImages[20], (WinX + 267), (WinY + 155), 16, 16);


	wsprintf(szBuff, "+380 DEF, 16.0 ABS, 170 HP ,+1% Block");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 155, szBuff, strlen(szBuff));

}



void cMixGuide::Boot()
{
	
	wsprintf(szBuff, "Mix Bellum");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

	wsprintf(szBuff, "3 X         3 X         3X         3X");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
	DrawImage(cImages[15], (WinX + 223), (WinY + 85), 16, 16);
	DrawImage(cImages[16], (WinX + 267), (WinY + 85), 16, 16);
	DrawImage(cImages[17], (WinX + 307), (WinY + 85), 16, 16);
	DrawImage(cImages[18], (WinX + 347), (WinY + 85), 16, 16);

	wsprintf(szBuff, "120 DEF, 5.0 ABS, 80 HP, 1.0 Velocidade");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));
	///////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////
	wsprintf(szBuff, "Mix Ordo");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 120, szBuff, strlen(szBuff));

	wsprintf(szBuff, "12 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 120, szBuff, strlen(szBuff));
	DrawImage(cImages[19], (WinX + 223), (WinY + 120), 16, 16);


	wsprintf(szBuff, "+240 DEF, +10.0 ABS, +120 HP, +1% Block");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 120, szBuff, strlen(szBuff));
	///////////////////////////////////////////////////////////////
	

	wsprintf(szBuff, "Mix Purus");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 155, szBuff, strlen(szBuff));

	wsprintf(szBuff, "4 X         8 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 155, szBuff, strlen(szBuff));
	DrawImage(cImages[21], (WinX + 223), (WinY + 155), 16, 16);
	DrawImage(cImages[20], (WinX + 267), (WinY + 155), 16, 16);


	wsprintf(szBuff, "+350 DEF, +16.0 ABS, +140 HP, +1% Block");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 155, szBuff, strlen(szBuff));

}



void cMixGuide::ShieldOrb()
{
	wsprintf(szBuff, "Mix Celesto");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

	wsprintf(szBuff, "5 X         3 X         2X         1X");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
	DrawImage(cImages[14], (WinX + 223), (WinY + 85), 16, 16);
	DrawImage(cImages[13], (WinX + 267), (WinY + 85), 16, 16);
	DrawImage(cImages[12], (WinX + 307), (WinY + 85), 16, 16);
	DrawImage(cImages[10], (WinX + 347), (WinY + 85), 16, 16);

	wsprintf(szBuff, "150 DEF, 5.0 ABS, 7% Block, 130 HP");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));
	
	///////////////////////////////////////////////////////////////
}


void cMixGuide::Ring()
{
	wsprintf(szBuff, "Mix Bellum");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

	wsprintf(szBuff, "5 X         4 X         3X         ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
	DrawImage(cImages[18], (WinX + 223), (WinY + 85), 16, 16);
	DrawImage(cImages[17], (WinX + 267), (WinY + 85), 16, 16);
	DrawImage(cImages[16], (WinX + 307), (WinY + 85), 16, 16);

	wsprintf(szBuff, "85 Taxa, 50 HP, 25 MP, 25 STM, 2 Critico ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));

	///////////////////////////////////////////////////////////////

	wsprintf(szBuff, "Mix Ordo");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 120, szBuff, strlen(szBuff));

	wsprintf(szBuff, "12 X                  ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 120, szBuff, strlen(szBuff));
	DrawImage(cImages[19], (WinX + 223), (WinY + 120), 16, 16);



	wsprintf(szBuff, "170 Taxa, 90 HP, 100 MP, 100 STM, 2 Critico,1-1 ATK ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 120, szBuff, strlen(szBuff));

	///////////////////////////////////////////////////////////////

	wsprintf(szBuff, "Mix Purus");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 155, szBuff, strlen(szBuff));

	wsprintf(szBuff, "4 X         8 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 155, szBuff, strlen(szBuff));
	DrawImage(cImages[21], (WinX + 223), (WinY + 155), 16, 16);
	DrawImage(cImages[20], (WinX + 267), (WinY + 155), 16, 16);


	wsprintf(szBuff, "210 Taxa, 120 HP, 100 MP, 100 STM, 2 Critico,2-2 ATK");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 155, szBuff, strlen(szBuff));
}
	///////////////////////////////////////////////////////////////
	


void cMixGuide::Amulet()
{
	wsprintf(szBuff, "Mix Bellum");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 85, szBuff, strlen(szBuff));

	wsprintf(szBuff, "5 X         4 X         3X         ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 85, szBuff, strlen(szBuff));
	DrawImage(cImages[18], (WinX + 223), (WinY + 85), 16, 16);
	DrawImage(cImages[17], (WinX + 267), (WinY + 85), 16, 16);
	DrawImage(cImages[16], (WinX + 307), (WinY + 85), 16, 16);


	wsprintf(szBuff, "30 Defesa, 50 HP, 25 MP, 25 STM, 2 Absorção ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 85, szBuff, strlen(szBuff));

	///////////////////////////////////////////////////////////////

	wsprintf(szBuff, "Mix Ordo");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 120, szBuff, strlen(szBuff));

	wsprintf(szBuff, "12 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 120, szBuff, strlen(szBuff));
	DrawImage(cImages[19], (WinX + 223), (WinY + 120), 16, 16);



	wsprintf(szBuff, "30 Defesa, 90 HP, 100 MP, 100 STM, 10 Absorção,1-1 ATK");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 120, szBuff, strlen(szBuff));

	///////////////////////////////////////////////////////////////

	wsprintf(szBuff, "Mix Purus");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 23, WinY + 155, szBuff, strlen(szBuff));

	wsprintf(szBuff, "4 X         8 X                           ");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 200, WinY + 155, szBuff, strlen(szBuff));
	DrawImage(cImages[21], (WinX + 223), (WinY + 155), 16, 16);
	DrawImage(cImages[20], (WinX + 267), (WinY + 155), 16, 16);


	wsprintf(szBuff, "170 Defesa, 120 HP, 100 MP, 100 STM, 15.0 Absorção,2-2 ATK");
	GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
	dsTextLineOut(WinX + 400, WinY + 155, szBuff, strlen(szBuff));
}
	