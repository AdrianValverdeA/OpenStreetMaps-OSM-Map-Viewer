#include "BallTree.h"

void BallTree::construirArbre(const std::vector<Coordinate>& coordenades) {
    // TODO: Utilitza aquest metode per construir el teu BallTree
    // TODO: amb les coordenades que se us passen per parametre

    if (coordenades.size() == 1)
    {
        m_coordenades = coordenades;
        return;
    }

    m_root = this;
    m_coordenades = coordenades;
    m_pivot = Util::calcularPuntCentral(m_coordenades);
    double distRespecteCentral;
    Coordinate puntA = m_coordenades[0];
    for (size_t i = 0; i < m_coordenades.size(); i++)
    {
        distRespecteCentral = Util::DistanciaHaversine(m_coordenades[i], m_pivot);
        if (m_radi < distRespecteCentral)
        {
            m_radi = distRespecteCentral;
            puntA = coordenades[i];
        }
    }

    double distRespecteA;
    double distAB = Util::DistanciaHaversine(m_coordenades[0], puntA);
    Coordinate puntB = m_coordenades[0];
    for (size_t i = 0; i < m_coordenades.size(); i++)
    {
        distRespecteA = Util::DistanciaHaversine(coordenades[i], puntA);
        if (distAB < distRespecteA)
        {
            distAB = distRespecteA;
            puntB = coordenades[i];
        }
    }
    //Construir cordenades per a m_left i m_right

    std::vector<Coordinate> coordenadesLeft;
    std::vector<Coordinate> coordenadesRight;

    for (size_t i = 0; i < m_coordenades.size(); i++)
    {
        if (Util::DistanciaHaversine(coordenades[i], puntA) < Util::DistanciaHaversine(coordenades[i], puntB))
        {
            coordenadesLeft.push_back(coordenades[i]);
        }
        else
        {
            coordenadesRight.push_back(coordenades[i]);
        }
    }
    //recursivitat
    if (!coordenadesLeft.empty()) {
        m_left = new BallTree();
        m_left->m_root = m_root;
        m_left->construirArbre(coordenadesLeft);
    }

    if (!coordenadesRight.empty()) {
        m_right = new BallTree();
        m_right->m_root = m_root;
        m_right->construirArbre(coordenadesRight);
    }
}

void BallTree::inOrdre(std::vector<std::list<Coordinate>>& out) {
    // TODO: TASCA 2
    if (m_left != nullptr)
    {
        m_left->inOrdre(out);
    }
    out.push_back(std::list<Coordinate>(m_coordenades.begin(), m_coordenades.end()));
    if (m_right != NULL)
    {
        m_right->inOrdre(out);
    }
}
void BallTree::preOrdre(std::vector<std::list<Coordinate>>& out) {
    // TODO: TASCA 2
    out.push_back(std::list<Coordinate>(m_coordenades.begin(), m_coordenades.end()));
    if (m_left != nullptr)
    {
        m_left->preOrdre(out);
    }
    if (m_right != NULL)
    {
        m_right->preOrdre(out);
    }
}

void BallTree::postOrdre(std::vector<std::list<Coordinate>>& out) {
    // TODO: TASCA 2
    if (m_left != nullptr)
    {
        m_left->postOrdre(out);
    }
    if (m_right != NULL)
    {
        m_right->postOrdre(out);
    }
    out.push_back(std::list<Coordinate>(m_coordenades.begin(), m_coordenades.end()));
}

Coordinate BallTree::nodeMesProper(Coordinate targetQuery, Coordinate& Q, BallTree* ball) {
    // TODO: TASCA 3

    Coordinate puntCentral = Util::calcularPuntCentral(ball->getCoordenades());
    double distTargetCentral = Util::DistanciaHaversine(targetQuery, puntCentral);
    double distQCentral = Util::DistanciaHaversine(Q, puntCentral);
    std::vector<Coordinate> coords;
    double distEsq = DBL_MAX;
    double distDreta = DBL_MAX;
    if (distTargetCentral - ball->m_radi < distQCentral)
    {
        if (Q.lat != targetQuery.lat && Q.lon != targetQuery.lon)
        {
            if (ball->m_right == nullptr && ball->m_left == nullptr)
            {
                for (auto it = m_coordenades.begin(); it != m_coordenades.end(); it++)
                {
                    if (Util::DistanciaHaversine(targetQuery, *it) < Util::DistanciaHaversine(targetQuery, Q))
                    {
                        Q.lat = (*it).lat;
                        Q.lon = (*it).lon;
                    }
                }
                return Q;
            }
            else
            {
                if (ball->m_left != nullptr)
                {
                    distEsq = Util::DistanciaHaversine(targetQuery, ball->m_left->m_pivot);
                }
                if (ball->m_right != nullptr)
                {
                    distDreta = Util::DistanciaHaversine(targetQuery, ball->m_right->m_pivot);
                }
                if (distEsq < distDreta)
                {
                    if (ball->m_left != nullptr)
                        nodeMesProper(targetQuery, Q, ball->m_left);
                    if (ball->m_right != nullptr)
                        nodeMesProper(targetQuery, Q, ball->m_right);
                }
                else
                {
                    if (ball->m_right != nullptr)
                        nodeMesProper(targetQuery, Q, ball->m_right);
                    if (ball->m_left != nullptr)
                        nodeMesProper(targetQuery, Q, ball->m_left);
                }
            }
        }
    }
    return Q;
}



