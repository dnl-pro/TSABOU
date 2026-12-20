// =============================================================================
//  src/interface/Son.h
//
//  Le son placé dans la salle : le ronronnement d'une unité centrale, joué en
//  boucle depuis un point de la salle (près du panneau de la liste du jour).
//  NKAudio le spatialise : plus fort quand on s'en approche, à gauche ou à
//  droite selon où l'on regarde. L'oreille est mise à jour à chaque trame avec
//  la pose de la tête, décalage de déplacement compris.
//
//  Sans périphérique audio, le programme continue sans son, et le dit.
// =============================================================================
#pragma once

#include "NKMath/NkVec.h"
#include "NKMath/NkQuat.h"

namespace interface {

	using namespace nkentseu;

	// Démarre le son placé en `position`. Rend false (et journalise) si l'audio
	// n'est pas disponible.
	bool DemarrerSon(const math::NkVec3f &position);

	// L'oreille suit la tête : position et orientation, chaque trame.
	void PlacerOreille(const math::NkVec3f &position, const math::NkQuatf &orientation);

	void ArreterSon();

} // namespace interface
