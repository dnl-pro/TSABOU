// =============================================================================
//  src/interface/Panneau.cpp
// =============================================================================
#include "interface/Panneau.h"

#include "NKFileSystem/NkFile.h"
#include "NKLogger/NkLog.h"

namespace interface {

	bool ChargerListe(const char *chemin, Panneau &p) {
		p.postes.Clear();
		p.lignes.Clear();
		const NkString texte = NkFile::ReadAllText(chemin);
		// Un numéro par ligne ; ce qui suit # est un commentaire.
		int32 nombre = 0;
		bool dansNombre = false, commentaire = false;
		for (usize i = 0; i <= texte.Size(); ++i) {
			const char c = (i < texte.Size()) ? texte.CStr()[i] : '\n';
			if (c == '#') commentaire = true;
			if (c == '\n') commentaire = false;
			if (!commentaire && c >= '0' && c <= '9') {
				nombre = nombre * 10 + (c - '0');
				dansNombre = true;
			} else if (dansNombre) {
				p.postes.PushBack(nombre);
				nombre = 0;
				dansNombre = false;
			}
		}
		if (p.postes.Size() == 0) {
			logger.Errorf("[Panneau] liste du jour vide ou illisible : %s\n", chemin);
			return false;
		}
		NkString liste;
		for (usize i = 0; i < p.postes.Size(); ++i) {
			liste.Append(NkString::Format(i == 0 ? "%d" : ", %d", p.postes[i]).CStr());
		}
		// Des phrases courtes, et ce que la personne doit FAIRE, pas ce que fait le programme.
		p.lignes.PushBack(NkString("LISTE DU JOUR"));
		p.lignes.PushBack(NkString::Format("%u postes en panne :", uint32(p.postes.Size())));
		p.lignes.PushBack(liste);
		// Des lignes de 22 caractères au plus : elles tiennent dans 80 cm de panneau.
		p.lignes.PushBack(NkString("Allez a chaque poste"));
		p.lignes.PushBack(NkString("et touchez son ecran"));
		p.lignes.PushBack(NkString("pour le valider."));
		p.lignes.PushBack(NkString("Ordre libre."));
		p.lignes.PushBack(NkString("Attention aux cables !"));
		logger.Infof("[Panneau] liste du jour : %s\n", liste.CStr());
		return true;
	}

	void Soumettre(NkRender3D *r3d, NkMeshSystem *meshes, const Panneau &p) {
		// Un cadre sombre, puis la face claire 1 cm devant : le texte sombre s'y lit.
		NkDrawCall3D cadre;
		cadre.mesh = meshes->GetCube();
		const math::NkVec3f c = p.centre;
		cadre.transform = math::NkMat4f::Translate({ c.x, c.y, c.z - 0.01f }) *
						  math::NkMat4f::Scale({ p.largeur + 0.04f, p.hauteur + 0.04f, 0.02f });
		cadre.aabb = { { c.x - p.largeur, c.y - p.hauteur, c.z - 0.05f }, { c.x + p.largeur, c.y + p.hauteur, c.z + 0.05f } };
		cadre.tint = { 0.15f, 0.17f, 0.20f };
		cadre.metallic = 0.f;
		cadre.roughness = 0.8f;
		r3d->Submit(cadre);
		NkDrawCall3D face = cadre;
		face.transform = math::NkMat4f::Translate({ c.x, c.y, c.z }) * math::NkMat4f::Scale({ p.largeur, p.hauteur, 0.01f });
		face.tint = { 0.96f, 0.95f, 0.90f };
		r3d->Submit(face);
	}

	void Ecrire(NkTextRenderer *texte, NkFontHandle police, const Panneau &p, const xr::NkXrView &vue,
				const math::NkVec3f &decalage, float32 x0, float32 l, float32 h) {
		if (texte == nullptr) return;
		const math::NkVec3f oeil = vue.position + decalage;
		const math::NkQuatf versOeil = vue.orientation.Conjugate();
		const float32 tl = math::NkTan(vue.fov.angleLeft), tr = math::NkTan(vue.fov.angleRight);
		const float32 tb = math::NkTan(vue.fov.angleDown), tu = math::NkTan(vue.fov.angleUp);
		const float32 hauteurLigne = 0.085f; // mètres entre deux lignes
		const float32 hauteurLettre = 0.050f; // mètres : lisible à 3 m
		for (usize i = 0; i < p.lignes.Size(); ++i) {
			// Le coin haut gauche de la ligne, sur la face du panneau.
			const math::NkVec3f coin{ p.centre.x - p.largeur * 0.5f + 0.04f,
									  p.centre.y + p.hauteur * 0.5f - 0.05f - hauteurLigne * float32(i), p.centre.z + 0.006f };
			const math::NkVec3f e = versOeil * (coin - oeil); // dans le repère de l'oeil (regard vers -z)
			if (e.z > -0.10f) continue;					   // derrière l'oeil, ou trop près
			const float32 px = e.x / -e.z, py = e.y / -e.z;
			const float32 nx = (px - tl) / (tr - tl), ny = (py - tb) / (tu - tb); // 0..1 dans le champ
			if (nx < -0.2f || nx > 1.2f || ny < -0.2f || ny > 1.2f) continue;
			const float32 taillePx = hauteurLettre / -e.z / (tu - tb) * h * (i == 0 ? 1.4f : 1.f);
			if (taillePx < 4.f) continue; // illisible de toute façon
			texte->DrawText({ x0 + nx * l, (1.f - ny) * h }, p.lignes[i].CStr(), police, taillePx,
							i == 0 ? 0xC03020FFu : 0x202020FFu);
		}
	}

} // namespace interface
