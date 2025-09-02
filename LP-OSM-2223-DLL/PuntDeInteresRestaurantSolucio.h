#pragma once

#include <string>
#include "Common.h"
#include "PuntDeInteresBase.h"

const unsigned int PIZZA_WHEEL = 0x03FCBA;
const unsigned int BINGCHILING = 0xA6D9F7;
const unsigned int ALL_WHEELCHAIR = 0x251351;


class PuntDeInteresRestaurantSolucio : public PuntDeInteresBase {
public:
	PuntDeInteresRestaurantSolucio();
	PuntDeInteresRestaurantSolucio(Coordinate coord, std::string name, std::string amenity, std::string cuina, std::string wheelChair);
	Coordinate getCoord();
	std::string getName() override;
	unsigned int getColor() override;

private:
	Coordinate m_coord;
	std::string m_name;
	std::string m_amenity;
	std::string m_cuina;
	std::string m_wheelChair;
};
