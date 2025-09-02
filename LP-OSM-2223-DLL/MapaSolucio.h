#pragma once
#include "MapaBase.h"
#include "Util.h"
#include "GrafSolucio.h"
#include "BallTree.h"
#include <stack>

class MapaSolucio : public MapaBase
{
public:
	MapaSolucio() = default;
	void getPdis(std::vector<PuntDeInteresBase*>& pdis);
	void getCamins(std::vector<CamiBase*>& camins);
	void parsejaXmlElements(std::vector<XmlElement>& xmlElements);
	CamiBase* buscaCamiMesCurt(PuntDeInteresBase* desde, PuntDeInteresBase* a);

private:
	std::vector<std::pair<std::string, PuntDeInteresBase*>> m_pdis;
	std::vector<std::pair<std::string, PuntDeInteresBase*>> m_puntsF;
	std::vector<CamiBase*> m_camins;
	void afegeixPdis(XmlElement XmlElement);
	void afegeixCami(XmlElement XmlElement);

};
