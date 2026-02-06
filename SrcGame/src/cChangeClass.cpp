#include "cChangeClass.h"

int ClassSendServer;
int PriceChangeClass = 15000;
cChangeClass::~cChangeClass()
{
	if (pWindow1)
		delete pWindow1;
}

void cChangeClass::Init()
{
	ClearLoadedImages();
	if (pWindow1)
	{
		delete pWindow1;
		pWindow1 = 0;
	}

	BuildImages();
}

void cChangeClass::Draw()
{
	if (!pWindow1 || !pWindow1->isVisible())
		return;

	if (pWindow1->isVisible())
	{

		auto Fighter = pWindow1->GetElement<UICheckbox>(CHECKBOXID_FS);
		auto Mechanician = pWindow1->GetElement<UICheckbox>(CHECKBOXID_MS);
		auto Archer = pWindow1->GetElement<UICheckbox>(CHECKBOXID_AS);
		auto Pikeman = pWindow1->GetElement<UICheckbox>(CHECKBOXID_PS);
		auto Assassina = pWindow1->GetElement<UICheckbox>(CHECKBOXID_ASS);
		auto Martial = pWindow1->GetElement<UICheckbox>(CHECKBOXID_GUE);

		auto Atalanta = pWindow1->GetElement<UICheckbox>(CHECKBOXID_ATA);
		auto Knight = pWindow1->GetElement<UICheckbox>(CHECKBOXID_KS);
		auto Magician = pWindow1->GetElement<UICheckbox>(CHECKBOXID_MGS);
		auto Pris = pWindow1->GetElement<UICheckbox>(CHECKBOXID_PRS);
		auto Shaman = pWindow1->GetElement<UICheckbox>(CHECKBOXID_SHM);

		auto Class = lpCurPlayer->smCharInfo.JOB_CODE;
		switch (Class)
		{
		case CHECKBOXID_FS:
			Fighter->setSelected(false);
			break;
		case CHECKBOXID_MS:
			Mechanician->setSelected(false);
			break;
		case CHECKBOXID_AS:
			Archer->setSelected(false);
			break;
		case CHECKBOXID_PS:
			Pikeman->setSelected(false);
			break;
		case CHECKBOXID_ATA:
			Atalanta->setSelected(false);
			break;
		case CHECKBOXID_KS:
			Knight->setSelected(false);
			break;
		case CHECKBOXID_MGS:
			Magician->setSelected(false);
			break;
		case CHECKBOXID_PRS:
			Pris->setSelected(false);
			break;
		case CHECKBOXID_ASS:
			Assassina->setSelected(false);
			break;
		case CHECKBOXID_SHM:
			Shaman->setSelected(false);
			break;
		case CHECKBOXID_GUE:
			Martial->setSelected(false);
			break;
		}

		if (Fighter->getSelected())
		{
			Mechanician->setSelected(false);
			Archer->setSelected(false);
			Pikeman->setSelected(false);
			Assassina->setSelected(false);
			Martial->setSelected(false);
			Atalanta->setSelected(false);
			Knight->setSelected(false);
			Magician->setSelected(false);
			Pris->setSelected(false);
			Shaman->setSelected(false);

			ClassSendServer = CHECKBOXID_FS;
		}
		else
			if (Mechanician->getSelected())
			{
				Fighter->setSelected(false);
				Archer->setSelected(false);
				Pikeman->setSelected(false);
				Assassina->setSelected(false);
				Martial->setSelected(false);
				Atalanta->setSelected(false);
				Knight->setSelected(false);
				Magician->setSelected(false);
				Pris->setSelected(false);
				Shaman->setSelected(false);

				ClassSendServer = CHECKBOXID_MS;
			}
			else
				if (Archer->getSelected())
				{
					Fighter->setSelected(false);
					Mechanician->setSelected(false);
					Pikeman->setSelected(false);
					Assassina->setSelected(false);
					Martial->setSelected(false);
					Atalanta->setSelected(false);
					Knight->setSelected(false);
					Magician->setSelected(false);
					Pris->setSelected(false);
					Shaman->setSelected(false);

					ClassSendServer = CHECKBOXID_AS;
				}
				else
					if (Pikeman->getSelected())
					{
						Fighter->setSelected(false);
						Mechanician->setSelected(false);
						Archer->setSelected(false);
						Assassina->setSelected(false);
						Martial->setSelected(false);
						Atalanta->setSelected(false);
						Knight->setSelected(false);
						Magician->setSelected(false);
						Pris->setSelected(false);
						Shaman->setSelected(false);

						ClassSendServer = CHECKBOXID_PS;
					}
					else
						if (Assassina->getSelected())
						{
							Fighter->setSelected(false);
							Mechanician->setSelected(false);
							Archer->setSelected(false);
							Pikeman->setSelected(false);
							Martial->setSelected(false);
							Atalanta->setSelected(false);
							Knight->setSelected(false);
							Magician->setSelected(false);
							Pris->setSelected(false);
							Shaman->setSelected(false);

							ClassSendServer = CHECKBOXID_ASS;
						}
						else
							if (Martial->getSelected())
							{
								Fighter->setSelected(false);
								Mechanician->setSelected(false);
								Archer->setSelected(false);
								Pikeman->setSelected(false);
								Assassina->setSelected(false);
								Atalanta->setSelected(false);
								Knight->setSelected(false);
								Magician->setSelected(false);
								Pris->setSelected(false);
								Shaman->setSelected(false);

								ClassSendServer = CHECKBOXID_GUE;
							}
							else
								if (Atalanta->getSelected())
								{
									Fighter->setSelected(false);
									Mechanician->setSelected(false);
									Archer->setSelected(false);
									Pikeman->setSelected(false);
									Assassina->setSelected(false);
									Martial->setSelected(false);
									Knight->setSelected(false);
									Magician->setSelected(false);
									Pris->setSelected(false);
									Shaman->setSelected(false);

									ClassSendServer = CHECKBOXID_ATA;
								}
								else
									if (Knight->getSelected())
									{
										Fighter->setSelected(false);
										Mechanician->setSelected(false);
										Archer->setSelected(false);
										Pikeman->setSelected(false);
										Assassina->setSelected(false);
										Martial->setSelected(false);
										Atalanta->setSelected(false);
										Magician->setSelected(false);
										Pris->setSelected(false);
										Shaman->setSelected(false);

										ClassSendServer = CHECKBOXID_KS;
									}
									else
										if (Magician->getSelected())
										{
											Fighter->setSelected(false);
											Mechanician->setSelected(false);
											Archer->setSelected(false);
											Pikeman->setSelected(false);
											Assassina->setSelected(false);
											Martial->setSelected(false);
											Atalanta->setSelected(false);
											Knight->setSelected(false);
											Pris->setSelected(false);
											Shaman->setSelected(false);

											ClassSendServer = CHECKBOXID_MGS;
										}
										else
if (Pris->getSelected())
{
	Fighter->setSelected(false);
	Mechanician->setSelected(false);
	Archer->setSelected(false);
	Pikeman->setSelected(false);
	Assassina->setSelected(false);
	Martial->setSelected(false);
	Atalanta->setSelected(false);
	Knight->setSelected(false);
	Magician->setSelected(false);
	Shaman->setSelected(false);

	ClassSendServer = CHECKBOXID_PRS;
}
else
if (Shaman->getSelected())
{
	Fighter->setSelected(false);
	Mechanician->setSelected(false);
	Archer->setSelected(false);
	Pikeman->setSelected(false);
	Assassina->setSelected(false);
	Martial->setSelected(false);
	Atalanta->setSelected(false);
	Knight->setSelected(false);
	Magician->setSelected(false);
	Pris->setSelected(false);

	ClassSendServer = CHECKBOXID_SHM;
}


auto Price = pWindow1->GetElement<UIText>(PriceCoins);
Price->setText((char*)FormatString("%d", PriceChangeClass));
	}
	BaseX = (WinSizeX - 404) / 2;
	BaseY = (WinSizeY - 414) / 2;

	pWindow1->Render(BaseX, BaseY, WinSizeX, WinSizeY, 0, 0);
}

void cChangeClass::BuildImages()
{
	DWORD dwColor = RGB(224, 224, 224);
	DWORD dwColor2 = RGB(224, 0, 0);
	DWORD dwColor3 = RGB(27, 159, 21);
	DWORD dwColor4 = RGB(255, 252, 0);

	pWindow1 = new UIWindow(WindowMain, "game\\images\\ChangeClass\\window.png", 0, 0);

	pWindow1->AddElement(new UIButton(ChangeClass, "game\\images\\ChangeClass\\Trocar.png", "game\\images\\ChangeClass\\Trocar_.png", 134, 356, true, false, std::bind(&cChangeClass::Change, this)));
	pWindow1->AddElement(new UIButton(CLOSE, "game\\images\\ChangeClass\\close.png", "game\\images\\ChangeClass\\close_.png", 370, 19, true, false, std::bind(&cChangeClass::Close, this)));

	int iY = 230;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_MS, 58, iY, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Mecânico", true, false, true));
	iY += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_FS, 58, iY, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Lutador", true, false, true));
	iY += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_AS, 58, iY, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Arqueira", true, false, true));
	iY += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_PS, 58, iY, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Pike", true, false, true));
	iY += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_ASS, 58, iY, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Assassina", true, false, true));
	iY += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_GUE, 58, iY, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Guerreira", true, false, true));

	int iY2 = 230;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_ATA, 228, iY2, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Atalanta", true, false, true));
	iY2 += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_KS, 228, iY2, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Cavaleiro", true, false, true));
	iY2 += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_PRS, 228, iY2, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Sacerdotisa", true, false, true));
	iY2 += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_MGS, 228, iY2, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Mago", true, false, true));
	iY2 += 20;
	pWindow1->AddElement(new UICheckbox(CHECKBOXID_SHM, 228, iY2, "game\\images\\ChangeClass\\checkbox.png", "game\\images\\ChangeClass\\checkbox_.png", "Xamã", true, false, true));



	/*pWindow1->AddElement(new UIText(Text, "Olá! Aqui você poderá trocar a classe do seu personagem.", 30, 50, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "Para faze-lo é muito fácil, basta escolher a classe desejada", 30, 65, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "e clicar no botão TROCAR CLASSE.", 30, 80, true, dwColor));*/
	pWindow1->AddElement(new UIText(Text, "ATENÇÃO! Retire as Armas/Armadura/Roupão/Trajes ", 60, 50, true, dwColor2));
	pWindow1->AddElement(new UIText(Text, "equipadas no personagem.", 60, 65, true, dwColor2));
	pWindow1->AddElement(new UIText(Text, "Após efetuar a troca de classe você será desconectado", 60, 80, true, dwColor2));
	pWindow1->AddElement(new UIText(Text, "para que a troca de classe seja efetuada.", 60, 95, true, dwColor2));
	pWindow1->AddElement(new UIText(Text, "A troca de classe não inclui troca de itens!", 90, 125, true, dwColor));
	pWindow1->AddElement(new UIText(Text, "Preço:           coins.", 140, 150, true, dwColor));
	pWindow1->AddElement(new UIText(PriceCoins, (char*)FormatString("%d", PriceChangeClass), 181, 150, true, dwColor3));


	pWindow1->hide();
}


void cChangeClass::Change()
{


	if ((cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWA1 || 
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWC1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWH1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWM1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWP1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWS1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWS2 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinWT1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinDA1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinDA2 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinCA1 ||
		(cInvenTory.InvenItem[sInven[0].ItemIndex - 1].CODE&sinITEM_MASK2) == sinCA2)
	{
		AddChatBuff("Leia o Texto Fazendo Favor!.");
		return;
    }

	if (ClassSendServer == 0)
	{
		AddChatBuff("Selecione uma Classe!");
		return;
	}

	ChangeClassPlayer sPacket;
	sPacket.code = OpCode::OPCODE_CHANGE_CLASS;
	sPacket.size = sizeof(sPacket);
	sPacket.Class = ClassSendServer;
	cSkill.SkillShortKeyInit();
	sinSkill.pLeftSkill = 0;
	sinSkill.pRightSkill = 0;
	SaveGameData();
	if (smWsockDataServer)
		smWsockDataServer->Send((char*)&sPacket, sPacket.size, TRUE);

	Close();

}

bool cChangeClass::OnMouseClick(bool flag)
{
	if (!pWindow1 || !pWindow1->isVisible())
		return false;

	bool bRet = false;

	if (pWindow1->OnMouseClick(flag ? Down : Up, BaseX, BaseY, WinSizeX, WinSizeY, 0, 0))
		bRet = true;

	return bRet;
}



