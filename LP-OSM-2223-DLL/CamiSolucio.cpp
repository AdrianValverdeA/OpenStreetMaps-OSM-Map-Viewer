#include "pch.h"
#include "CamiSolucio.h"


CamiSolucio::CamiSolucio(std::vector<Coordinate> cor)
{
	m_coordenades = cor;
}

std::vector<Coordinate> CamiSolucio::getCamiCoords()
{
	return m_coordenades;
}