#include "GrafSolucio.h"

GrafSolucio::GrafSolucio(const std::vector<CamiBase*> camins)
{
	m_numNodes = 0;
	m_numArestes = 0;
	for (const auto& cami : camins)
	{
		if (cami != nullptr)
		{
			for (const auto& coord : cami->getCamiCoords())
			{
				if (find(m_nodes.begin(), m_nodes.end(), coord) == m_nodes.end())
				{
					m_nodes.push_back(coord);
				}
			}
		}
	}

	m_numNodes = m_nodes.size();
	m_veins.resize(m_numNodes);

	for (const auto& cami : camins)
	{
		const auto& coords = cami->getCamiCoords();
		for (size_t i = 0; i + 1 < coords.size(); ++i)
		{
			size_t actualIndex = getIndex(coords[i]);
			size_t seguentIndex = getIndex(coords[i + 1]);
			if (actualIndex != -1 && seguentIndex != -1)
			{
				double pes = Util::DistanciaHaversine(m_nodes[actualIndex], m_nodes[seguentIndex]);
				m_veins[actualIndex].emplace_back(seguentIndex, pes);
				m_veins[seguentIndex].emplace_back(actualIndex, pes);
				m_numArestes++;
			}
		}
	}
}

void GrafSolucio::afegirNode(const Coordinate& node)
{
	m_nodes.push_back(node);
	m_numNodes++;
	m_veins.resize(m_numNodes);
}

void GrafSolucio::afegirAresta(const size_t& posNode1, const size_t& posNode2, double dist)
{
	if ((posNode1 < m_numNodes) && (posNode2 < m_numNodes) && (posNode1 >= 0) && (posNode2 >= 0))
	{
		m_veins[posNode1].emplace_back(posNode2, dist);
		m_veins[posNode2].emplace_back(posNode1, dist);
		m_numArestes++;
	}
}

void GrafSolucio::dijkstra(size_t node, size_t node2, std::vector<double>& dist, std::vector<size_t>& anteriors)
{
	std::vector<bool> visitats(m_numNodes, false);
	dist.assign(m_numNodes, DBL_MAX);
	anteriors.resize(m_numNodes, -1);
	dist[node] = 0;
	anteriors[node] = node;

	size_t nodeActual = node;

	while (nodeActual != node2 && nodeActual != -1)
	{
		visitats[nodeActual] = true;
		for (const auto& adjacents : m_veins[nodeActual])
		{
			size_t vei = adjacents.first;
			double pes = adjacents.second;
			if (dist[nodeActual] + pes < dist[vei])
			{
				dist[vei] = dist[nodeActual] + pes;
				anteriors[vei] = nodeActual;
			}
		}
		nodeActual = minDistance(dist, visitats);
	}
}

size_t GrafSolucio::minDistance(const std::vector<double>& distancies, const std::vector<bool>& visitats) const
{
	double minimaDistancia = DBL_MAX;
	size_t indexMinim = -1;

	for (size_t i = 0; i < m_numNodes; i++)
	{
		if (!visitats[i] && distancies[i] < minimaDistancia)
		{
			minimaDistancia = distancies[i];
			indexMinim = i;
		}
	}

	return indexMinim;
}

size_t GrafSolucio::getIndex(const Coordinate& coord)
{
	for (size_t i = 0; i < m_nodes.size(); i++)
	{
		if (m_nodes[i] == coord)
		{
			return i;
		}
	}
	return -1;
}