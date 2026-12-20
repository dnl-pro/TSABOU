// =============================================================================
//  src/interface/Panneau.h
//
//  Le panneau de la liste du jour : un tableau d'affichage accroché au mur du
//  fond, à droite du tableau, lisible depuis l'entrée. Il dit à la personne de
//  la maintenance quoi faire : quels postes sont en panne aujourd'hui, et
//  comment les valider.
//
//  La liste vient d'un fichier (data/liste_du_jour.txt) : on la change chaque
//  matin sans recompiler.
//
//  Le panneau a deux parties : le support, un pavé 3D posé dans la salle, et le
//  texte, écrit par le compositeur à l'endroit où chaque ligne se projette dans
//  chaque oeil. Le texte est donc ancré dans le monde : il reste sur le panneau
//  quand la tête bouge, et sa taille suit la distance.
// =============================================================================
#pragma once

#include "NKMath/NkVec.h"
#include "NKContainers/Sequential/NkVector.h"
#include "NKContainers/String/NkString.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Text/NkTextRenderer.h"
#include "NKXR/NKXR.h"

namespace interface {

	using namespace nkentseu;
	using namespace nkentseu::renderer;

	struct Panneau {
		math::NkVec3f centre{ 0.f, 0.f, 0.f }; // centre de la face lisible, en mètres
		float32 largeur = 0.80f;
		float32 hauteur = 0.80f;
		NkVector<int32> postes;					// la liste du jour
		NkVector<NkString> lignes;				// le texte affiché, ligne par ligne
	};

	// Lit la liste du jour (un numéro de poste par ligne, # = commentaire) et
	// prépare les lignes du panneau. Rend false si la liste est vide.
	bool ChargerListe(const char *chemin, Panneau &p);

	// Le support du panneau, plaqué sur le mur du fond (face vers +z).
	void Soumettre(NkRender3D *r3d, NkMeshSystem *meshes, const Panneau &p);

	// Le texte, pour un oeil : chaque ligne est projetée avec la pose et le champ
	// de CET oeil (décalage de déplacement compris), puis écrite dans sa moitié de
	// fenêtre. x0 = bord gauche de la moitié, l x h = taille de cette moitié.
	void Ecrire(NkTextRenderer *texte, NkFontHandle police, const Panneau &p, const xr::NkXrView &vue,
				const math::NkVec3f &decalage, float32 x0, float32 l, float32 h);

} // namespace interface
