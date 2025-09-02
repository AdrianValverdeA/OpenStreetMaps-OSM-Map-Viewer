# 🗺️ Projecte Laboratori de Programació 2024/25 - Map Viewer by OpenStreetMaps(OSM)

## 📌 Descripció del Projecte
El projecte treballa amb dades geogràfiques de **OpenStreetMap (OSM)** en format XML per:
- Representar **punts d’interès** i **camins** sobre un mapa.
- Permetre la cerca del **camí més curt** entre dos punts seleccionats.
- Utilitzar estructures de dades i algorismes avançats (grafs, arbres, cerques espacials).

Tot el sistema s’integra amb una interfície gràfica que mostra els resultats de manera interactiva.

---

## 🎯 Objectius del Projecte
- Llegir i interpretar fitxers **XML** de **OSM** que contenen punts d’interès i xarxes de carreteres.
- Representar de manera estructurada la informació obtinguda en classes i estructures pròpies.
- Implementar punts d’interès amb característiques específiques (restaurants, botigues, etc.), associant-los amb atributs com el nom i el color.   
- Definir i gestionar camins (carreteres) a través de vectors de coordenades.  
- Construir un **graf ponderat simètric** dels camins.  
- Implementar estructures avançades com el **BallTree** per trobar com a solució els nodes més propers a un punt d’interès.  
- Aplicar l’algorisme de **veí més proper (KNN)** per vincular punts d’interès amb nodes de camí.  
- Calcular el **camí més curt** entre dos punts d’interès utilitzant algoritmes de graf.  
- Mostrar el resultat final a la interfície gràfica.

---

## 📚 Objectius d’Aprenentatge
- Consolidar coneixements de **C++ orientat a objectes** i programació modular/orientada a objectes.  
- Aprendre a dissenyar i implementar **estructures de dades òptimes** (vectors, arbres, grafs). 
- Treballar amb dades **XML** i integrar-les en estructures internes.  
- Aplicar **algorismes de graf i cerques espacials** (BallTree, nearest neighbor).  
- Integrar una **DLL en C++** amb una interfície gràfica en **C#**.  
- Millorar habilitats de **debugging i optimització**.  

---

## ⚙️ Funcionament
1. Obrir la solució de Visual Studio Code i ejecutar el codi.
2. Premer fitxer adalt a l'esquerre i obrir un mapa `*.osm.xml`. Hi ha alguns de prova dins la carpeta `mapesOSM` 
3. Visualitzar punts d’interès.  
4. Seleccionar **origen** i **destí**.  
5. Executar la cerca del **camí més curt**.
6. Visualitzar camins. 
7. Veure el resultat representat sobre el mapa.  

---
