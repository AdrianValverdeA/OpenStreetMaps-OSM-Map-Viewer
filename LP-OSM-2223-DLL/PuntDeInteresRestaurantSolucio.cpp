#include "pch.h"
#include "PuntDeInteresRestaurantSolucio.h"


PuntDeInteresRestaurantSolucio::PuntDeInteresRestaurantSolucio() {
	PuntDeInteresBase();
	this->m_cuina = "undefinit";
	this->m_wheelChair = "no";
}

PuntDeInteresRestaurantSolucio::PuntDeInteresRestaurantSolucio(Coordinate coord, std::string name, std::string amenity, std::string cuina, std::string wheelChair) :
	PuntDeInteresBase::PuntDeInteresBase(coord, name), m_cuina(cuina), m_wheelChair(wheelChair) {}

Coordinate PuntDeInteresRestaurantSolucio::getCoord() {
	return PuntDeInteresBase::getCoord();
}

std::string PuntDeInteresRestaurantSolucio::getName() {
	return PuntDeInteresBase::getName();
}

unsigned int PuntDeInteresRestaurantSolucio::getColor() {
	if (m_wheelChair == "yes")
	{
		if (m_cuina == "pizza")
		{
			return 0x03FCBA;
		}
		else
		{
			return 0x251351;
		}

	}
	if (m_cuina == "chinese")
	{
		return 0xA6D9F7;
	}
	else
	{
		return PuntDeInteresBase::getColor();
	}

}