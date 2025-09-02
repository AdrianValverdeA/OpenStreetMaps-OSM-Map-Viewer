#include "pch.h"
#include "PuntDeInteresBotigaSolucio.h"


PuntDeInteresBotigaSolucio::PuntDeInteresBotigaSolucio() {
	PuntDeInteresBase();
	this->m_shop = "undefinit";
	this->m_openingHours = "undefinit";
	this->m_wheelChair = "undefinit";
}

PuntDeInteresBotigaSolucio::PuntDeInteresBotigaSolucio(Coordinate coord, std::string name, std::string shop, std::string openingHours, std::string wheelChair) :
	PuntDeInteresBase::PuntDeInteresBase(coord, name), m_shop(shop), m_openingHours(openingHours), m_wheelChair(wheelChair) {}

Coordinate PuntDeInteresBotigaSolucio::getCoord() {
	return PuntDeInteresBase::getCoord();
}

std::string PuntDeInteresBotigaSolucio::getName() {
	return PuntDeInteresBase::getName();
}

unsigned int PuntDeInteresBotigaSolucio::getColor() {
	if (m_shop == "supermarket")
	{
		return 0xA5BE00;
	}
	else if (m_shop == "tobacco")
	{
		return 0xFFAD69;
	}
	else if (m_shop == "bakery")
	{
		size_t pos = m_openingHours.find("06:00-22:00");
		if (pos != std::string::npos && m_wheelChair == "yes")
		{
			return 0x4CB944;
		}
		else
		{
			return 0xE85D75;
		}
	}
	else
	{
		return 0xEFD6AC;
	}
}