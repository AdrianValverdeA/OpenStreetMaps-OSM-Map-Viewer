#pragma once

#include <string>
#include "Common.h"
#include "PuntDeInteresBase.h"

const unsigned int SUPERMARKET = 0xA5BE00;
const unsigned int TOBACCO = 0xFFAD69;
const unsigned int BAKERY = 0xE85D75;
const unsigned int BAKERY_SPECIAL = 0x4CB944;
const unsigned int DEFAULT_SHOP = 0xEFD6AC;


class PuntDeInteresBotigaSolucio : public PuntDeInteresBase {
public:
	PuntDeInteresBotigaSolucio();
	PuntDeInteresBotigaSolucio(Coordinate coord, std::string name, std::string shop, std::string openingHours, std::string m_wheelChair);
	Coordinate getCoord();
	std::string getName() override;
	unsigned int getColor() override;

private:
	Coordinate m_coord;
	std::string m_name;
	std::string m_shop;
	std::string m_openingHours;
	std::string m_wheelChair;
};

