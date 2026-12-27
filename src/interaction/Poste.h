// =============================================================================
//  src/interaction/Poste.h
//
//  Les postes de la salle et leur écran : en panne, puis réparé.
//
//  Un poste a un numéro, une position (le centre de son écran, en mètres, dans le
//  repère de la salle de src/piece/Piece.h) et un état. Il change d'état quand la
//  personne servie touche son écran : c'est la validation décrite dans le README.
//
//  Les positions viennent de data/postes.txt, relevées au mètre ruban dans la
//  salle : jamais écrites dans le code, jamais inventées. Un fichier sans poste
//  est refusé, comme data/piece.txt est refusé s'il lui manque une cote.
// =============================================================================
#pragma once

#include "NKMath/NkVec.h"
#include "NKContainers/Sequential/NkVector.h"
#include "NKContainers/String/NkString.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"

namespace interaction {

	using namespace nkentseu;
	using namespace nkentseu::renderer;

	enum class EtatPoste {
		EN_PANNE, // l'écran est noir : le poste est dans la liste du jour
		REPARE	  // la personne l'a validé : l'écran est allumé
	};

	struct Poste {
		int32 numero = 0;					   // le numéro écrit sur le poste, relevé dans la salle
		math::NkVec3f centre{ 0.f, 0.f, 0.f }; // centre de l'écran, en mètres
		EtatPoste etat = EtatPoste::REPARE;
	};

	// Lit data/postes.txt : une ligne par poste, "numero x y z" (séparés par des
	// espaces, mètres), # = commentaire. Rend false (et journalise pourquoi) si le
	// fichier est illisible, s'il ne contient aucun poste, ou si une ligne est
	// fausse : numéro nul ou répété, valeur illisible.
	bool ChargerPostes(const char *chemin, NkVector<Poste> &postes);

	// Pose l'état du jour : les postes de la liste sont EN_PANNE, les autres REPARE.
	// Rend le nombre de numéros de la liste qui n'existent pas dans le fichier de
	// postes (ils sont journalisés, jamais créés).
	int32 AppliquerListe(NkVector<Poste> &postes, const NkVector<int32> &liste);

	// Valide un poste : EN_PANNE devient REPARE. Rend false si le numéro n'existe pas
	// ou si le poste n'était pas en panne (rien ne change).
	bool Valider(NkVector<Poste> &postes, int32 numero);

	// Combien de postes sont encore en panne.
	int32 EnPanne(const NkVector<Poste> &postes);

	// Le poste dont l'écran est le plus proche d'un point, s'il est à moins de
	// "portee" mètres (la main qui touche) ; rend -1 sinon, sinon son index.
	int32 PlusProche(const NkVector<Poste> &postes, const math::NkVec3f &point, float32 portee);

	// Les écrans de tous les postes : sombre avec un témoin rouge si EN_PANNE,
	// vert clair si REPARE.
	void Soumettre(NkRender3D *r3d, NkMeshSystem *meshes, const NkVector<Poste> &postes);

} // namespace interaction
