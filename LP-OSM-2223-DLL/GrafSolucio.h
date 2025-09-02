#pragma once
#include <list>
#include "Util.h"
#include "MapaSolucio.h"
#include <stack>

class GrafSolucio
{
public:
	GrafSolucio() { m_numNodes = 0; m_numArestes = 0; }
	GrafSolucio(const std::vector<CamiBase*> camins);

	size_t getNumNodes() { return m_numNodes; }
	std::vector<Coordinate> getNodes() { return m_nodes; }
	Coordinate getNode(size_t index) const { return m_nodes[index]; }
	size_t getIndex(const Coordinate& coord);

	void afegirNode(const Coordinate& node);
	void afegirAresta(const size_t& posNode1, const size_t& posNode2, double pes);
	void dijkstra(size_t node, size_t node2, std::vector<double>& dist, std::vector<size_t>& anteriors);
	size_t minDistance(const std::vector<double>& distancies, const std::vector<bool>& visitats) const;

private:
	std::vector<std::list<std::pair<size_t, double>>> m_veins;
	std::vector<Coordinate> m_nodes;
	size_t m_numNodes;
	size_t m_numArestes;

};

