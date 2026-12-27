// =============================================================================
//  src/interaction/Poste.cpp
// =============================================================================
#include "interaction/Poste.h"

#include "NKFileSystem/NkFile.h"
#include "NKContainers/String/NkStringUtils.h"
#include "NKContainers/String/NkStringView.h"
#include "NKLogger/NkLog.h"

namespace interaction {

	namespace {

		// Taille d'un écran : un pavé plat de 40 cm sur 25 cm, 2 cm d'épaisseur.
		const float32 kEcranLargeur = 0.40f;
		const float32 kEcranHauteur = 0.25f;
		const float32 kEcranEpaisseur = 0.02f;

		void Pave(NkRender3D *r3d, NkMeshSystem *meshes, const math::NkVec3f &centre, const math::NkVec3f &taille,
				  const math::NkVec3f &teinte) {
			NkDrawCall3D dc;
			dc.mesh = meshes->GetCube();
			dc.transform = math::NkMat4f::Translate(centre) * math::NkMat4f::Scale(taille);
			dc.aabb = { { centre.x - taille.x * 0.5f, centre.y - taille.y * 0.5f, centre.z - taille.z * 0.5f },
						{ centre.x + taille.x * 0.5f, centre.y + taille.y * 0.5f, centre.z + taille.z * 0.5f } };
			dc.tint = teinte;
			dc.metallic = 0.f;
			dc.roughness = 0.5f;
			r3d->Submit(dc);
		}

		int32 Chercher(const NkVector<Poste> &postes, int32 numero) {
			for (usize i = 0; i < postes.Size(); ++i) {
				if (postes[i].numero == numero) return static_cast<int32>(i);
			}
			return -1;
		}

	} // namespace

	bool ChargerPostes(const char *chemin, NkVector<Poste> &postes) {
		postes.Clear();
		const NkString texte = NkFile::ReadAllText(chemin);
		if (texte.Size() == 0) {
			logger.Errorf("[Poste] impossible de lire %s\n", chemin);
			return false;
		}
		const NkStringView tout(texte.CStr(), texte.Size());
		usize debut = 0;
		int32 numeroLigne = 0;
		bool correct = true;
		while (debut < tout.Size()) {
			usize fin = tout.Find('\n', debut);
			if (fin == NkStringView::npos) fin = tout.Size();
			NkStringView ligne = tout.SubStr(debut, fin - debut);
			debut = fin + 1;
			++numeroLigne;
			const usize diese = ligne.Find('#');
			if (diese != NkStringView::npos) ligne = ligne.SubStr(0, diese);
			ligne = ligne.Trimmed();
			if (ligne.Size() == 0) continue;

			// Quatre valeurs séparées par des espaces : numero x y z.
			float32 v[4] = { 0.f, 0.f, 0.f, 0.f };
			int32 lues = 0;
			bool lisible = true;
			NkStringView reste = ligne;
			while (lues < 4 && lisible) {
				const usize espace = reste.Find(' ');
				const NkStringView mot = (espace == NkStringView::npos) ? reste : reste.SubStr(0, espace);
				lisible = string::NkParseFloat(mot, v[lues]);
				++lues;
				if (espace == NkStringView::npos) break;
				reste = reste.SubStr(espace + 1).Trimmed();
			}
			const int32 numero = static_cast<int32>(v[0]);
			if (!lisible || lues != 4 || numero <= 0 || static_cast<float32>(numero) != v[0]) {
				logger.Errorf("[Poste] ligne %d de %s illisible (attendu : numero x y z)\n", numeroLigne, chemin);
				correct = false;
				continue;
			}
			if (Chercher(postes, numero) >= 0) {
				logger.Errorf("[Poste] ligne %d de %s : le poste %d est déjà déclaré\n", numeroLigne, chemin, numero);
				correct = false;
				continue;
			}
			Poste p;
			p.numero = numero;
			p.centre = { v[1], v[2], v[3] };
			postes.PushBack(p);
		}
		if (postes.Size() == 0) {
			logger.Errorf("[Poste] aucun poste dans %s : relever les postes dans la salle avant de les afficher\n", chemin);
			return false;
		}
		if (!correct) return false;
		logger.Infof("[Poste] %u postes lus dans %s\n", uint32(postes.Size()), chemin);
		return true;
	}

	int32 AppliquerListe(NkVector<Poste> &postes, const NkVector<int32> &liste) {
		for (usize i = 0; i < postes.Size(); ++i) postes[i].etat = EtatPoste::REPARE;
		int32 inconnus = 0;
		for (usize i = 0; i < liste.Size(); ++i) {
			const int32 index = Chercher(postes, liste[i]);
			if (index < 0) {
				logger.Errorf("[Poste] la liste du jour cite le poste %d, absent de data/postes.txt\n", liste[i]);
				++inconnus;
				continue;
			}
			postes[static_cast<usize>(index)].etat = EtatPoste::EN_PANNE;
		}
		return inconnus;
	}

	bool Valider(NkVector<Poste> &postes, int32 numero) {
		const int32 index = Chercher(postes, numero);
		if (index < 0) return false;
		Poste &p = postes[static_cast<usize>(index)];
		if (p.etat != EtatPoste::EN_PANNE) return false;
		p.etat = EtatPoste::REPARE;
		logger.Infof("[Poste] poste %d validé : réparé\n", numero);
		return true;
	}

	int32 EnPanne(const NkVector<Poste> &postes) {
		int32 n = 0;
		for (usize i = 0; i < postes.Size(); ++i) {
			if (postes[i].etat == EtatPoste::EN_PANNE) ++n;
		}
		return n;
	}

	int32 PlusProche(const NkVector<Poste> &postes, const math::NkVec3f &point, float32 portee) {
		int32 meilleur = -1;
		float32 meilleureDistance2 = portee * portee;
		for (usize i = 0; i < postes.Size(); ++i) {
			const float32 dx = postes[i].centre.x - point.x;
			const float32 dy = postes[i].centre.y - point.y;
			const float32 dz = postes[i].centre.z - point.z;
			const float32 d2 = dx * dx + dy * dy + dz * dz;
			if (d2 <= meilleureDistance2) {
				meilleureDistance2 = d2;
				meilleur = static_cast<int32>(i);
			}
		}
		return meilleur;
	}

	void Soumettre(NkRender3D *r3d, NkMeshSystem *meshes, const NkVector<Poste> &postes) {
		for (usize i = 0; i < postes.Size(); ++i) {
			const Poste &p = postes[i];
			const bool enPanne = (p.etat == EtatPoste::EN_PANNE);
			// L'écran : noir en panne, vert clair une fois réparé.
			const math::NkVec3f teinte = enPanne ? math::NkVec3f{ 0.05f, 0.05f, 0.06f } : math::NkVec3f{ 0.45f, 0.85f, 0.55f };
			Pave(r3d, meshes, p.centre, { kEcranLargeur, kEcranHauteur, kEcranEpaisseur }, teinte);
			if (enPanne) {
				// Un témoin rouge dans le coin haut droit de l'écran.
				Pave(r3d, meshes, { p.centre.x + kEcranLargeur * 0.5f - 0.03f, p.centre.y + kEcranHauteur * 0.5f - 0.03f,
									p.centre.z + kEcranEpaisseur * 0.5f + 0.005f },
					 { 0.02f, 0.02f, 0.01f }, { 0.9f, 0.1f, 0.1f });
			}
		}
	}

} // namespace interaction
