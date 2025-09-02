#pragma once

#include "CamiBase.h"

class CamiSolucio : public CamiBase {
public:
	CamiSolucio();
	CamiSolucio(std::vector<Coordinate> cor);
	std::vector<Coordinate> getCamiCoords() override;

private:
	std::vector<Coordinate> m_coordenades;
};
