#include "pch.h"
#include "MapaSolucio.h"
#include "PuntDeInteresBase.h"
#include "PuntDeInteresBotigaSolucio.h"
#include "PuntDeInteresRestaurantSolucio.h"
#include "CamiSolucio.h"
#include <iostream>


void MapaSolucio::getPdis(std::vector<PuntDeInteresBase*>& pdis)
{
	for (auto it = m_pdis.begin(); it != m_pdis.end(); it++)
		if ((*it).second->getName() != "")
			pdis.push_back((*it).second);

}
void MapaSolucio::getCamins(std::vector<CamiBase*>& camins)
{
	for (auto it = m_camins.begin(); it != m_camins.end(); it++)
		camins.push_back(*it);
}
void MapaSolucio::parsejaXmlElements(std::vector<XmlElement>& xmlElements)
{
	m_pdis.clear();
	m_camins.clear();
	for (auto it = xmlElements.begin(); it != xmlElements.end(); it++)
	{
		if (it->id_element == "node")
		{
			afegeixPdis(*it);
		}
		else if (it->id_element == "way")
		{
			afegeixCami(*it);
		}
	}
}

void MapaSolucio::afegeixPdis(XmlElement xmlElement)
{

	Coordinate cor;
	std::string id;
	for (int i = 0; i < xmlElement.atributs.size(); i++)
	{
		if (xmlElement.atributs[i].first == "id")
		{
			id = xmlElement.atributs[i].second;
		}
		if (xmlElement.atributs[i].first == "lat")
		{
			cor.lat = std::stod(xmlElement.atributs[i].second);
		}
		if (xmlElement.atributs[i].first == "lon")
		{
			cor.lon = std::stod(xmlElement.atributs[i].second);
		}

	}
	if (xmlElement.fills.size() > 0)
	{
		std::string name, shop, hora, wheelchair, cuina, amenity;
		name = "";
		shop = "";
		wheelchair = "no";
		cuina = "";
		amenity = "";

		for (int i = 0; i < xmlElement.fills.size(); i++)
		{
			if (xmlElement.fills[i].first == "tag")
			{
				std::pair<std::string, std::string> valorTag = Util::kvDeTag(xmlElement.fills[i].second);
				if (valorTag.first == "name") {
					name = valorTag.second;
				}
				if (valorTag.first == "opening_hours") {
					hora = valorTag.second;
				}
				if (valorTag.first == "wheelchair") {
					wheelchair = valorTag.second;
				}
				if (valorTag.first == "cuisine") {
					cuina = valorTag.second;
				}
				if (valorTag.first == "shop") {
					shop = valorTag.second;
				}
				if (valorTag.first == "amenity") {
					amenity = valorTag.second;
				}
			}
		}
		if (shop != "")
		{
			PuntDeInteresBotigaSolucio* pdiB = new PuntDeInteresBotigaSolucio(cor, name, shop, hora, wheelchair);
			m_pdis.push_back(std::make_pair(id, pdiB));
		}
		else if (amenity == "restaurant")
		{
			PuntDeInteresRestaurantSolucio* pdiR = new PuntDeInteresRestaurantSolucio(cor, name, amenity, cuina, wheelchair);
			m_pdis.push_back(std::make_pair(id, pdiR));
		}
		else if (amenity != "")
		{
			PuntDeInteresBase* pdi = new PuntDeInteresBase(cor, name);
			m_pdis.push_back(std::make_pair(id, pdi));
		}
		else
		{
			PuntDeInteresBase* pdi = new PuntDeInteresBase(cor, name);
			m_puntsF.push_back(std::make_pair(id, pdi));
		}
	}
	else
	{
		PuntDeInteresBase* pdi = new PuntDeInteresBase(cor, "");
		m_puntsF.push_back(std::make_pair(id, pdi));
	}

}
void MapaSolucio::afegeixCami(XmlElement xmlElement)
{
	std::vector<Coordinate> vCor;
	bool high = false;
	for (int i = 0; i < xmlElement.fills.size(); i++)
	{
		if (xmlElement.fills[i].first == "tag")
		{
			std::pair<std::string, std::string> valorTag = Util::kvDeTag(xmlElement.fills[i].second);
			if (valorTag.first == "highway")
			{
				high = true;
			}
		}
	}
	if (high)
	{
		for (int i = 0; i < xmlElement.fills.size(); i++)
		{
			if (xmlElement.fills[i].first == "nd")
			{
				for (auto atribut : xmlElement.fills[i].second)
				{
					if (atribut.first == "ref")
					{
						std::string id = atribut.second;
						for (auto it = m_puntsF.begin(); it != m_puntsF.end(); it++)
						{
							if ((*it).first == id)
							{
								vCor.push_back((*it).second->getCoord());
								break;
							}
						}

					}
				}
			}
		}
	}
	else
	{
		return;
	}

	CamiSolucio* cami = new CamiSolucio(vCor);
	m_camins.push_back(cami);
}

CamiBase* MapaSolucio::buscaCamiMesCurt(PuntDeInteresBase* desde, PuntDeInteresBase* a)
{
	if (!desde || !a)
	{
		return nullptr;
	}
	std::vector<CamiBase*> camins;
	getCamins(camins);

	GrafSolucio graf(camins);
	BallTree arbre;
	arbre.construirArbre(graf.getNodes());

	Coordinate puntIni, puntFi;
	arbre.nodeMesProper(desde->getCoord(), puntIni, &arbre);
	arbre.nodeMesProper(a->getCoord(), puntFi, &arbre);

	size_t indexInicial = graf.getIndex(puntIni);
	size_t indexFinal = graf.getIndex(puntFi);

	std::vector<double> dist;
	std::vector<size_t> anterior;
	graf.dijkstra(indexInicial, indexFinal, dist, anterior);

	std::stack<Coordinate> pilaCoordenades;
	for (size_t pos = indexFinal; pos != indexInicial; pos = anterior[pos]) {
		pilaCoordenades.push(graf.getNode(pos));
	}
	pilaCoordenades.push(graf.getNode(indexInicial));

	std::vector<Coordinate> coordenadesCami;
	while (!pilaCoordenades.empty())
	{
		coordenadesCami.push_back(pilaCoordenades.top());
		pilaCoordenades.pop();
	}
	CamiBase* camiFinal = new CamiSolucio(coordenadesCami);
	return camiFinal;
}


