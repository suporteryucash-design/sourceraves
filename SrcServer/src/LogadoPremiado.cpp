#include <windows.h>
#include <vector>
#include <iostream>
#include "LogadoPremiado.h"



int m_AwardCount;
int m_AwardHour;
int m_AwardMinute;
bool m_AwardFlag;
std::vector<AwardInfo> m_AwardItems;

void AwardSucceded()
{
	m_AwardFlag = false;
	m_AwardCount++;
}

long RandomNumber(long Min, long Max)
{
	// Obtêm a diferença e a torna positiva.
	unsigned num_diff = abs(Max - Min);
	unsigned long num_bins = (unsigned long)num_diff + 1;
	unsigned long num_rand = (unsigned long)RAND_MAX + 1;
	unsigned long bin_size = num_rand / num_bins;
	unsigned long defect = num_rand % num_bins;

	long rand_value;
	do
	{
		rand_value = rand();
	} while (num_rand - defect <= (unsigned long)rand_value);

	return Min + (rand_value / bin_size);
}

bool CheckAwards(int * ItemCode, int * Count)
{
	const int AwardHours[10][2] =
	{
		{1, 2}, {3, 5}, {6, 7}, {8, 10}, {11, 12}, {13, 15}, {16, 17}, {18, 19}, {20, 21}, {22, 23}
	};

	SYSTEMTIME LocalTime;
	
	// pega hora atual
	GetLocalTime(&LocalTime);


	// começa sempre em FALSE.
	if (!m_AwardFlag)
	{
		// total de premiações
		if (m_AwardCount >= 10)
			m_AwardCount = 0;

		// sempre começa em -1.
		if (m_AwardCount == -1)
		{
			// zera o contador de premiação
			m_AwardCount = 0;

			// itera no array das horas dos sorteios.
			for (int i = 0; i < _countof(AwardHours); i++)
			{
				// se a hora atual estiver dentro do limite do array
				if (LocalTime.wHour <= AwardHours[i][1])
				{
					// seta a posição do array de horas.
					m_AwardCount = i;
					break;
				}
			}
		}

		// Pega a hora minima pra ganhar.
		int Min = AwardHours[m_AwardCount][0];
		int Max = AwardHours[m_AwardCount][1];

		do
		{
			m_AwardHour = RandomNumber(Min, Max);
		} while (m_AwardHour < LocalTime.wHour);
		

		// procura um minuto que esteja no intervalo mas que não tenha ocorrido ainda.
		do
		{
			m_AwardMinute = RandomNumber(0, 59);
		} while (m_AwardMinute < LocalTime.wMinute);
		
		std::cout << "Logado Premiado > Proximo sorteio as " << m_AwardHour << ":" << m_AwardMinute << std::endl;

		// proximo premio em andamento.
		m_AwardFlag = true;
	}
	else
	{
		if (LocalTime.wHour == m_AwardHour)
		{
			if (LocalTime.wMinute == m_AwardMinute)
			{
				if (ItemCode && Count)
				{
					int Index = rand() % m_AwardItems.size();
					*ItemCode = m_AwardItems[Index].ItemCode;
					*Count = m_AwardItems[Index].ItemCount;

					std::cout << "Logado Premiado > Item Sorteado: " <<
						m_AwardItems[Index].ItemCode << "x" << m_AwardItems[Index].ItemCount << std::endl;
				}
			}
			else if (LocalTime.wMinute > m_AwardMinute)
			{
				m_AwardFlag = false;
				m_AwardCount++;
				return false;
			}
			else
			{
				return false;
			}

			return true;
		}
	}
	return false;
}